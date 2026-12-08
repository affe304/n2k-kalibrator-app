package se.gbgbatel.kalibrator;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.graphics.Color;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.util.Base64;
import android.webkit.JavascriptInterface;
import android.webkit.ValueCallback;
import android.webkit.WebChromeClient;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.File;
import java.io.FileInputStream;
import java.util.Arrays;

/**
 * Kölvatten (affe304.github.io/kolvatten) i appen. Körs i en egen process som inte är låst till
 * kalibratorns WiFi, så sidan, inloggning och molnet går via mobildata. Turerna som appen loggat
 * lämnas till sidan via KolvNative.
 */
public class KolvActivity extends Activity {
    static final String URL = "https://affe304.github.io/kolvatten/";
    private WebView web;
    private ValueCallback<Uri[]> fileCb;
    private ConnectivityManager cm;
    private ConnectivityManager.NetworkCallback inetCb, cellCb;
    private volatile Network bound;
    private boolean loaded;
    private String startUrl;

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        if (Build.VERSION.SDK_INT >= 28) {
            try { WebView.setDataDirectorySuffix("kolv"); } catch (Exception ignored) { }
        }
        web = new WebView(this);
        web.setBackgroundColor(Color.rgb(11, 22, 34));
        setContentView(MainActivity.insetFrame(this, web));
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        s.setDatabaseEnabled(true);
        web.addJavascriptInterface(new Native(), "KolvNative");
        web.setWebViewClient(new WebViewClient() {
            @Override
            public boolean shouldOverrideUrlLoading(WebView v, android.webkit.WebResourceRequest r) {
                String h = r.getUrl().getHost();
                if (h != null && (h.endsWith("github.io") || h.endsWith("supabase.co"))) return false;
                try { startActivity(new Intent(Intent.ACTION_VIEW, r.getUrl())); } catch (Exception ignored) { }
                return true;
            }
        });
        web.setWebChromeClient(new WebChromeClient() {
            @Override
            public boolean onShowFileChooser(WebView v, ValueCallback<Uri[]> cb, FileChooserParams p) {
                if (fileCb != null) fileCb.onReceiveValue(null);
                fileCb = cb;
                Intent i = new Intent(Intent.ACTION_GET_CONTENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*")
                        .putExtra(Intent.EXTRA_ALLOW_MULTIPLE, true);
                try { startActivityForResult(i, 7); } catch (Exception e) { fileCb = null; return false; }
                return true;
            }
        });
        String open = getIntent().getStringExtra("open");
        startUrl = open != null ? URL + "?app=" + Uri.encode(open) : URL;
        web.loadData("<body style='background:#0b1622;color:#e0e6ed;font-family:sans-serif;padding:24px'>Söker internet…</body>",
                "text/html; charset=utf-8", "utf-8");
        useInternet();
        web.postDelayed(() -> { if (!loaded) noInternet(); }, 6000);
    }

    /**
     * Kalibratorns WiFi saknar internet. Om surfplattan har godkänt det nätet "utan internet" blir det
     * ändå standardnät, och då når sidan inte ut. Därför: håll mobildata uppe och lås den här processen
     * till ett nät som faktiskt har internet (WiFi med internet först, t.ex. båtens router, annars mobildata).
     */
    private void useInternet() {
        cm = (ConnectivityManager) getSystemService(Context.CONNECTIVITY_SERVICE);
        cellCb = new ConnectivityManager.NetworkCallback() { };
        try {
            cm.requestNetwork(new NetworkRequest.Builder()
                    .addTransportType(NetworkCapabilities.TRANSPORT_CELLULAR)
                    .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET).build(), cellCb);
        } catch (Exception e) { cellCb = null; }
        inetCb = new ConnectivityManager.NetworkCallback() {
            @Override public void onAvailable(Network n) { runOnUiThread(KolvActivity.this::pickNetwork); }
            @Override public void onCapabilitiesChanged(Network n, NetworkCapabilities c) { runOnUiThread(KolvActivity.this::pickNetwork); }
            @Override public void onLost(Network n) { runOnUiThread(KolvActivity.this::pickNetwork); }
        };
        try {
            cm.registerNetworkCallback(new NetworkRequest.Builder()
                    .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                    .addCapability(NetworkCapabilities.NET_CAPABILITY_VALIDATED).build(), inetCb);
        } catch (Exception e) { inetCb = null; }
        pickNetwork();
    }

    private void pickNetwork() {
        if (cm == null) return;
        Network best = null;
        for (Network n : cm.getAllNetworks()) {
            NetworkCapabilities c = cm.getNetworkCapabilities(n);
            if (c == null || !c.hasCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                    || !c.hasCapability(NetworkCapabilities.NET_CAPABILITY_VALIDATED)) continue;
            if (c.hasTransport(NetworkCapabilities.TRANSPORT_WIFI)) { best = n; break; }
            if (best == null) best = n;
        }
        if (best == null || best.equals(bound)) return;
        bound = best;
        cm.bindProcessToNetwork(best);
        if (!loaded) { loaded = true; web.loadUrl(startUrl); }
    }

    private void noInternet() {
        web.loadData("<body style='background:#0b1622;color:#e0e6ed;font-family:sans-serif;padding:24px;line-height:1.5'>"
                + "<h2>Kölvatten behöver internet</h2>"
                + "<p>Surfplattan har ingen anslutning med internet just nu, bara kalibratorns WiFi.</p>"
                + "<p>Slå på mobildata, eller låt kalibratorn ansluta till båtens WiFi under Inställningar → Båtens WiFi.</p>"
                + "<p>Sidan laddas automatiskt när internet finns.</p></body>", "text/html; charset=utf-8", "utf-8");
    }

    @Override
    protected void onDestroy() {
        try { if (inetCb != null) cm.unregisterNetworkCallback(inetCb); } catch (Exception ignored) { }
        try { if (cellCb != null) cm.unregisterNetworkCallback(cellCb); } catch (Exception ignored) { }
        super.onDestroy();
    }

    @Override
    protected void onActivityResult(int req, int res, Intent data) {
        if (req == 7 && fileCb != null) {
            Uri[] r = null;
            if (res == RESULT_OK && data != null) {
                if (data.getClipData() != null) {
                    r = new Uri[data.getClipData().getItemCount()];
                    for (int i = 0; i < r.length; i++) r[i] = data.getClipData().getItemAt(i).getUri();
                } else if (data.getData() != null) r = new Uri[]{data.getData()};
            }
            fileCb.onReceiveValue(r);
            fileCb = null;
        }
    }

    @Override
    public void onBackPressed() {
        if (web.canGoBack()) web.goBack(); else finish();
    }

    public class Native {
        /** Loggade turer, nyast först: [{name,size,mtime,live}] */
        @JavascriptInterface
        public String list() {
            JSONArray a = new JSONArray();
            File[] fs = Recorder.dir(KolvActivity.this).listFiles();
            if (fs == null) return "[]";
            Arrays.sort(fs, (x, y) -> Long.compare(y.lastModified(), x.lastModified()));
            long now = System.currentTimeMillis();
            try {
                for (File f : fs) {
                    JSONObject o = new JSONObject();
                    o.put("name", f.getName()); o.put("size", f.length()); o.put("mtime", f.lastModified());
                    o.put("live", now - f.lastModified() < 15000);
                    a.put(o);
                }
            } catch (Exception ignored) { }
            return a.toString();
        }

        /** Filens innehåll som base64 (null om den saknas). */
        @JavascriptInterface
        public String read(String name) {
            File f = new File(Recorder.dir(KolvActivity.this), new File(name).getName());
            if (!f.isFile()) return null;
            try (FileInputStream in = new FileInputStream(f)) {
                byte[] b = new byte[(int) f.length()];
                int o = 0, k;
                while (o < b.length && (k = in.read(b, o, b.length - o)) > 0) o += k;
                return Base64.encodeToString(b, 0, o, Base64.NO_WRAP);
            } catch (Exception e) { return null; }
        }

        @JavascriptInterface
        public boolean remove(String name) {
            File f = new File(Recorder.dir(KolvActivity.this), new File(name).getName());
            return f.isFile() && System.currentTimeMillis() - f.lastModified() > 15000 && f.delete();
        }

        @JavascriptInterface
        public void close() { runOnUiThread(KolvActivity.this::finish); }
    }
}
