package se.gbgbatel.kalibrator;

import android.content.Context;

import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;

/** Firmware som följer med appen (byggs av GitHub tillsammans med appen) och uppladdning till ESP TX/RX och ESP RX. */
public class Updater {
    public interface Progress { void on(int percent); }

    public static String bundledVersion(Context c) {
        try (InputStream is = c.getAssets().open("fw/fw.json")) {
            return new JSONObject(new String(readAll(is), StandardCharsets.UTF_8)).optString("ver", "");
        } catch (Exception e) { return ""; }
    }

    public static byte[] bundled(Context c, String name) {
        try (InputStream is = c.getAssets().open("fw/" + name)) { return readAll(is); } catch (Exception e) { return null; }
    }

    private static byte[] readAll(InputStream is) throws Exception {
        ByteArrayOutputStream bo = new ByteArrayOutputStream();
        byte[] b = new byte[16384]; int k;
        while ((k = is.read(b)) > 0) bo.write(b, 0, k);
        return bo.toByteArray();
    }

    /** Laddar upp en firmwarefil till http://host/ota som multipart. Returnerar null vid lyckat, annars felmeddelande. */
    public static String upload(Net net, String baseUrl, byte[] fw, String fileName, Progress p) {
        String boundary = "----kalibrator" + System.currentTimeMillis();
        byte[] head = ("--" + boundary + "\r\nContent-Disposition: form-data; name=\"fw\"; filename=\"" + fileName
                + "\"\r\nContent-Type: application/octet-stream\r\n\r\n").getBytes(StandardCharsets.UTF_8);
        byte[] tail = ("\r\n--" + boundary + "--\r\n").getBytes(StandardCharsets.UTF_8);
        HttpURLConnection c = null;
        try {
            URL u = new URL(baseUrl + "/ota");
            c = (HttpURLConnection) (net.wifi != null ? net.wifi.openConnection(u) : u.openConnection());
            c.setConnectTimeout(5000);
            c.setReadTimeout(90000);
            c.setRequestMethod("POST");
            c.setDoOutput(true);
            c.setRequestProperty("Content-Type", "multipart/form-data; boundary=" + boundary);
            c.setFixedLengthStreamingMode(head.length + fw.length + tail.length);
            try (OutputStream os = c.getOutputStream()) {
                os.write(head);
                int step = 8192, last = -1;
                for (int i = 0; i < fw.length; i += step) {
                    os.write(fw, i, Math.min(step, fw.length - i));
                    int pc = (int) ((long) (i + step) * 100 / fw.length);
                    if (pc != last && p != null) { p.on(Math.min(pc, 100)); last = pc; }
                }
                os.write(tail);
            }
            int code = c.getResponseCode();
            if (code == 200) return null;
            InputStream es = c.getErrorStream();
            return "Fel " + code + (es != null ? ": " + new String(readAll(es), StandardCharsets.UTF_8) : "");
        } catch (Exception e) {
            return e.getClass().getSimpleName() + ": " + e.getMessage();
        } finally {
            if (c != null) c.disconnect();
        }
    }
}
