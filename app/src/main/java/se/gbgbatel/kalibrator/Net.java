package se.gbgbatel.kalibrator;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.Map;
import java.util.concurrent.CopyOnWriteArrayList;

/**
 * Håller reda på två nät samtidigt:
 *  wifi  – kalibratorns WiFi (eller båtens router). Hela appen binds dit så att sidan når ESP:n.
 *  inet  – ett nät med fungerande internet (mobildata eller WiFi med internet) för sjökort, prognos och AI.
 */
public class Net {
    public static final String UA = "N2K-Kalibrator-app/1.0 (Android; privat seglingsinstrument)";
    private static Net inst;

    private final ConnectivityManager cm;
    private final File tileDir;
    public volatile Network wifi;
    private final CopyOnWriteArrayList<Network> validated = new CopyOnWriteArrayList<>();
    private ConnectivityManager.NetworkCallback cellKeep;

    public static synchronized Net get(Context c) {
        if (inst == null) inst = new Net(c.getApplicationContext());
        return inst;
    }

    private Net(Context c) {
        cm = (ConnectivityManager) c.getSystemService(Context.CONNECTIVITY_SERVICE);
        tileDir = new File(c.getFilesDir(), "tiles");
        tileDir.mkdirs();

        cm.registerNetworkCallback(new NetworkRequest.Builder()
                .addTransportType(NetworkCapabilities.TRANSPORT_WIFI).build(),
                new ConnectivityManager.NetworkCallback() {
                    @Override public void onAvailable(Network n) { wifi = n; cm.bindProcessToNetwork(n); }
                    @Override public void onLost(Network n) {
                        if (n.equals(wifi)) { wifi = null; cm.bindProcessToNetwork(null); }
                    }
                });

        cm.registerNetworkCallback(new NetworkRequest.Builder()
                .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                .addCapability(NetworkCapabilities.NET_CAPABILITY_VALIDATED).build(),
                new ConnectivityManager.NetworkCallback() {
                    @Override public void onAvailable(Network n) { if (!validated.contains(n)) validated.add(n); }
                    @Override public void onLost(Network n) { validated.remove(n); }
                });
    }

    /** Håll mobildata uppe även när WiFi är anslutet (kalibratorns WiFi saknar internet). */
    public synchronized void keepCellular(boolean on) {
        if (on && cellKeep == null) {
            cellKeep = new ConnectivityManager.NetworkCallback() {
                @Override public void onAvailable(Network n) { if (!validated.contains(n)) validated.add(n); }
            };
            try {
                cm.requestNetwork(new NetworkRequest.Builder()
                        .addTransportType(NetworkCapabilities.TRANSPORT_CELLULAR)
                        .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET).build(), cellKeep);
            } catch (Exception e) { cellKeep = null; }
        } else if (!on && cellKeep != null) {
            try { cm.unregisterNetworkCallback(cellKeep); } catch (Exception ignored) { }
            cellKeep = null;
        }
    }

    /** Nät med internet. WiFi med internet först (t.ex. båtens router), annars mobildata. */
    public Network inet() {
        Network best = null;
        for (Network n : validated) {
            NetworkCapabilities nc = cm.getNetworkCapabilities(n);
            if (nc == null || !nc.hasCapability(NetworkCapabilities.NET_CAPABILITY_VALIDATED)) continue;
            if (nc.hasTransport(NetworkCapabilities.TRANSPORT_WIFI)) return n;
            if (best == null) best = n;
        }
        return best;
    }

    public boolean hasInet() { return inet() != null; }

    /** Var internet kommer ifrån: "wifi", "mobil", "annat" eller "" (inget). */
    public String inetKind() {
        Network n = inet();
        if (n == null) return "";
        NetworkCapabilities nc = cm.getNetworkCapabilities(n);
        if (nc == null) return "annat";
        if (nc.hasTransport(NetworkCapabilities.TRANSPORT_WIFI)) return "wifi";
        if (nc.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR)) return "mobil";
        return "annat";
    }

    public static class Resp {
        public int code = -1;
        public String type = "application/octet-stream";
        public byte[] data = new byte[0];
        public String err;
        public String text() { return new String(data, StandardCharsets.UTF_8); }
    }

    public static Resp http(Network n, String method, String url, Map<String, String> hdr,
                            byte[] body, int timeoutMs) {
        Resp r = new Resp();
        HttpURLConnection c = null;
        try {
            URL u = new URL(url);
            c = (HttpURLConnection) (n != null ? n.openConnection(u) : u.openConnection());
            c.setConnectTimeout(timeoutMs);
            c.setReadTimeout(timeoutMs * 4);
            c.setRequestMethod(method);
            c.setRequestProperty("User-Agent", UA);
            if (hdr != null) for (Map.Entry<String, String> e : hdr.entrySet()) c.setRequestProperty(e.getKey(), e.getValue());
            if (body != null && body.length > 0) {
                c.setDoOutput(true);
                try (OutputStream os = c.getOutputStream()) { os.write(body); }
            }
            r.code = c.getResponseCode();
            if (c.getContentType() != null) r.type = c.getContentType();
            InputStream is = r.code >= 400 ? c.getErrorStream() : c.getInputStream();
            if (is != null) {
                ByteArrayOutputStream bo = new ByteArrayOutputStream();
                byte[] buf = new byte[8192];
                int k;
                while ((k = is.read(buf)) > 0) bo.write(buf, 0, k);
                is.close();
                r.data = bo.toByteArray();
            }
        } catch (Exception e) {
            r.code = -1;
            r.err = e.getClass().getSimpleName() + ": " + e.getMessage();
        } finally {
            if (c != null) c.disconnect();
        }
        return r;
    }

    // ---- Sjökortsbitar: sparas när de visas, används utan täckning ----
    private static final long FRESH_MS = 7L * 24 * 3600 * 1000;

    private File tileFile(String url) {
        String name = url.replaceFirst("^https?://", "").replaceAll("[^A-Za-z0-9._-]", "_");
        return new File(tileDir, name);
    }

    /** Returnerar bild (cache eller nät) eller null. */
    public byte[] tile(String url) {
        File f = tileFile(url);
        boolean have = f.exists() && f.length() > 0;
        if (have && System.currentTimeMillis() - f.lastModified() < FRESH_MS) return read(f);
        Network n = inet();
        if (n != null) {
            Resp r = http(n, "GET", url, null, null, 6000);
            if (r.code == 200 && r.data.length > 0) {
                try (FileOutputStream fo = new FileOutputStream(f)) { fo.write(r.data); } catch (Exception ignored) { }
                return r.data;
            }
        }
        return have ? read(f) : null;
    }

    private static byte[] read(File f) {
        try { return Files.readAllBytes(f.toPath()); } catch (Exception e) { return null; }
    }

    public long tileBytes() {
        long s = 0;
        File[] fs = tileDir.listFiles();
        if (fs != null) for (File f : fs) s += f.length();
        return s;
    }

    public int tileCount() {
        File[] fs = tileDir.listFiles();
        return fs == null ? 0 : fs.length;
    }

    public void clearTiles() {
        File[] fs = tileDir.listFiles();
        if (fs != null) for (File f : fs) f.delete();
    }
}
