package se.gbgbatel.kalibrator;

import android.Manifest;
import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.net.Uri;
import android.net.nsd.NsdManager;
import android.net.nsd.NsdServiceInfo;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.WindowManager;
import android.webkit.JavascriptInterface;
import android.webkit.ValueCallback;
import android.webkit.WebChromeClient;
import android.webkit.WebResourceError;
import android.webkit.WebResourceRequest;
import android.webkit.WebResourceResponse;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.widget.EditText;

import org.json.JSONObject;

import java.io.ByteArrayInputStream;
import java.net.InetAddress;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Locale;
import java.util.Map;

public class MainActivity extends Activity {
    static volatile boolean visible = false;

    private WebView web;
    private Net net;
    private SharedPreferences prefs;
    private final Handler ui = new Handler(Looper.getMainLooper());
    private volatile String base;          // t.ex. http://192.168.4.1
    private volatile String nsdBase;
    private volatile boolean searching = false;
    private NsdManager nsd;
    private NsdManager.DiscoveryListener disc;
    private ValueCallback<Uri[]> fileCb;
    private static final int REQ_FILE = 42;

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        getWindow().setStatusBarColor(Color.parseColor("#0B1622"));
        getWindow().setNavigationBarColor(Color.parseColor("#0B1622"));
        prefs = getSharedPreferences("app", MODE_PRIVATE);
        net = Net.get(this);
        net.keepCellular(true);

        web = new WebView(this);
        web.setBackgroundColor(Color.parseColor("#0B1622"));
        setContentView(web);
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        s.setMediaPlaybackRequiresUserGesture(false);
        s.setUserAgentString(s.getUserAgentString() + " N2KApp/1");
        web.addJavascriptInterface(new Bridge(), "NativeNet");
        web.setWebChromeClient(new WebChromeClient() {
            @Override
            public boolean onShowFileChooser(WebView v, ValueCallback<Uri[]> cb, FileChooserParams p) {
                if (fileCb != null) fileCb.onReceiveValue(null);
                fileCb = cb;
                Intent i = new Intent(Intent.ACTION_GET_CONTENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*");
                try { startActivityForResult(Intent.createChooser(i, "Välj firmware.bin"), REQ_FILE); }
                catch (Exception e) { fileCb = null; return false; }
                return true;
            }
        });
        web.setWebViewClient(new Client());

        if (Build.VERSION.SDK_INT >= 33 && checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
            requestPermissions(new String[]{Manifest.permission.POST_NOTIFICATIONS}, 1);

        startNsd();
        search();
    }

    @Override protected void onStart() { super.onStart(); visible = true; net.keepCellular(true); }
    @Override protected void onStop() { super.onStop(); visible = false; }

    @Override
    protected void onDestroy() {
        stopNsd();
        if (isFinishing()) stopService(new Intent(this, AlarmService.class));
        super.onDestroy();
    }

    @Override
    protected void onActivityResult(int req, int res, Intent data) {
        super.onActivityResult(req, res, data);
        if (req == REQ_FILE && fileCb != null) {
            fileCb.onReceiveValue(WebChromeClient.FileChooserParams.parseResult(res, data));
            fileCb = null;
        }
    }

    @Override
    public void onBackPressed() {
        if (web.canGoBack()) web.goBack(); else moveTaskToBack(true);
    }

    // ---------------- Hitta kalibratorn ----------------
    private void status(String msg) {
        String html = "<html><head><meta name=viewport content='width=device-width'></head>"
                + "<body style='background:#0b1622;color:#e8eef4;font-family:sans-serif;display:flex;flex-direction:column;"
                + "align-items:center;justify-content:center;height:90vh;text-align:center;margin:0'>"
                + "<div style='font-size:28px;margin-bottom:14px'>Kalibrator</div>"
                + "<div style='font-size:18px;color:#8aa0b6;max-width:520px;padding:0 20px'>" + msg + "</div>"
                + "<div><button onclick='NativeNet.menu()' style='margin:26px 6px 0;font-size:17px;padding:12px 20px;border:0;border-radius:10px;background:#1b3149;color:#e8eef4'>Meny</button>"
                + "<button onclick='NativeNet.demo()' style='margin:26px 6px 0;font-size:17px;padding:12px 20px;border:0;border-radius:10px;background:#1b3149;color:#e8eef4'>Prova demoläge</button></div>"
                + "</body></html>";
        web.loadDataWithBaseURL("about:blank", html, "text/html", "utf-8", null);
    }

    private void search() {
        if (searching) return;
        searching = true;
        base = null;
        status("Söker kalibratorn…<br><br>Anslut surfplattan till WiFi-nätet <b>N2K-Kalibrator</b>, eller till båtens WiFi om kalibratorn är ansluten dit.");
        new Thread(() -> {
            int round = 0;
            while (searching) {
                List<String> cand = new ArrayList<>();
                String saved = prefs.getString("base", null);
                String manual = prefs.getString("manual", null);
                if (manual != null && !manual.isEmpty()) cand.add(manual);
                if (saved != null) cand.add(saved);
                if (nsdBase != null) cand.add(nsdBase);
                cand.add("http://192.168.4.1");
                for (String c : cand) {
                    Net.Resp r = Net.http(net.wifi, "GET", c + "/api/live", null, null, 1500);
                    if (r.code == 200 && r.text().contains("addr")) {
                        found(c);
                        return;
                    }
                }
                round++;
                if (round == 3) ui.post(() -> status("Hittar inte kalibratorn ännu.<br><br>Kontrollera att surfplattan är ansluten till <b>N2K-Kalibrator</b> och att kalibratorn har ström. Fortsätter söka…"));
                try { Thread.sleep(2500); } catch (InterruptedException ignored) { }
            }
        }).start();
    }

    private void found(String b) {
        searching = false;
        base = b;
        prefs.edit().putString("base", b).apply();
        ui.post(() -> {
            web.clearHistory();
            web.loadUrl(b + "/");
            if (prefs.getBoolean("alarm", true) || Recorder.get(this).needsService()) startAlarm();
        });
    }

    private void startNsd() {
        try {
            nsd = (NsdManager) getSystemService(Context.NSD_SERVICE);
            disc = new NsdManager.DiscoveryListener() {
                @Override public void onStartDiscoveryFailed(String t, int e) { }
                @Override public void onStopDiscoveryFailed(String t, int e) { }
                @Override public void onDiscoveryStarted(String t) { }
                @Override public void onDiscoveryStopped(String t) { }
                @Override public void onServiceLost(NsdServiceInfo i) { }
                @Override
                public void onServiceFound(NsdServiceInfo i) {
                    if (i.getServiceName() == null || !i.getServiceName().toLowerCase(Locale.ROOT).contains("kalibrator")) return;
                    nsd.resolveService(i, new NsdManager.ResolveListener() {
                        @Override public void onResolveFailed(NsdServiceInfo s, int e) { }
                        @Override
                        public void onServiceResolved(NsdServiceInfo s) {
                            InetAddress a = s.getHost();
                            if (a != null) nsdBase = "http://" + a.getHostAddress() + (s.getPort() == 80 || s.getPort() == 0 ? "" : ":" + s.getPort());
                        }
                    });
                }
            };
            nsd.discoverServices("_http._tcp.", NsdManager.PROTOCOL_DNS_SD, disc);
        } catch (Exception ignored) { }
    }

    private void stopNsd() {
        try { if (nsd != null && disc != null) nsd.stopServiceDiscovery(disc); } catch (Exception ignored) { }
    }

    private void startAlarm() {
        if (base == null) return;
        Intent i = new Intent(this, AlarmService.class).putExtra("base", base);
        try {
            if (Build.VERSION.SDK_INT >= 26) startForegroundService(i); else startService(i);
        } catch (Exception ignored) { }
    }

    // ---------------- WebView: internettrafik via mobildata ----------------
    private static boolean isTileHost(String h) {
        return h.endsWith("tile.openstreetmap.org") || h.endsWith("tiles.openseamap.org");
    }

    private class Client extends WebViewClient {
        @Override
        public WebResourceResponse shouldInterceptRequest(WebView v, WebResourceRequest req) {
            Uri u = req.getUrl();
            String h = u.getHost();
            if (h == null || !"GET".equalsIgnoreCase(req.getMethod())) return null;
            Map<String, String> cors = new HashMap<>();
            cors.put("Access-Control-Allow-Origin", "*");
            cors.put("Cache-Control", "no-store");
            if (isTileHost(h)) {
                byte[] d = net.tile(u.toString());
                if (d == null) return new WebResourceResponse("text/plain", "utf-8", 404, "Not Found", cors, new ByteArrayInputStream(new byte[0]));
                return new WebResourceResponse("image/png", null, 200, "OK", cors, new ByteArrayInputStream(d));
            }
            if (h.equals("api.open-meteo.com")) {
                Net.Resp r = Net.http(net.inet(), "GET", u.toString(), null, null, 8000);
                int code = r.code > 0 ? r.code : 503;
                return new WebResourceResponse("application/json", "utf-8", code, code == 200 ? "OK" : "Error", cors,
                        new ByteArrayInputStream(r.data));
            }
            return null;
        }

        @Override
        public void onReceivedError(WebView v, WebResourceRequest req, WebResourceError err) {
            if (req.isForMainFrame() && base != null && req.getUrl().toString().startsWith(base)) ui.postDelayed(MainActivity.this::search, 1500);
        }
    }

    // ---------------- Brygga till sidan ----------------
    public class Bridge {
        /** POST/GET till internet via mobildata (t.ex. AI-frågor). Svar till window.__nn(id, json). */
        @JavascriptInterface
        public void request(String id, String method, String url, String headersJson, String body) {
            new Thread(() -> {
                Map<String, String> h = new HashMap<>();
                try {
                    JSONObject o = new JSONObject(headersJson);
                    Iterator<String> it = o.keys();
                    while (it.hasNext()) { String k = it.next(); h.put(k, o.getString(k)); }
                } catch (Exception ignored) { }
                Net.Resp r = Net.http(net.inet(), method, url, h,
                        body == null ? null : body.getBytes(StandardCharsets.UTF_8), 10000);
                JSONObject res = new JSONObject();
                try {
                    res.put("status", r.code);
                    res.put("body", r.code > 0 ? r.text() : (net.hasInet() ? r.err : "Inget internet: slå på mobildata eller anslut kalibratorn till båtens WiFi."));
                } catch (Exception ignored) { }
                String js = "window.__nn&&window.__nn(" + JSONObject.quote(id) + "," + JSONObject.quote(res.toString()) + ")";
                ui.post(() -> web.evaluateJavascript(js, null));
            }).start();
        }

        @JavascriptInterface
        public String info() {
            JSONObject o = new JSONObject();
            try {
                o.put("app", 1);
                o.put("wifi", net.wifi != null);
                o.put("inet", net.hasInet());
                o.put("tiles", net.tileCount());
                o.put("alarm", prefs.getBoolean("alarm", true));
            } catch (Exception ignored) { }
            return o.toString();
        }

        @JavascriptInterface
        public void menu() { ui.post(MainActivity.this::showMenu); }

        @JavascriptInterface
        public String recState() { return Recorder.get(MainActivity.this).state().toString(); }

        @JavascriptInterface
        public String recSet(String json) {
            try { Recorder.get(MainActivity.this).set(new JSONObject(json)); } catch (Exception ignored) { }
            ui.post(MainActivity.this::startAlarm);
            return recState();
        }

        @JavascriptInterface
        public void kolv() { ui.post(() -> startActivity(new Intent(MainActivity.this, KolvActivity.class))); }

        @JavascriptInterface
        public void demo() { ui.post(MainActivity.this::startDemo); }
    }

    // ---------------- Uppdatera ESP TX/RX och ESP RX med firmware som följer med appen ----------------
    private void checkFirmware() {
        final String ver = Updater.bundledVersion(this);
        if (ver.isEmpty()) { info("Ingen firmware finns i den här appversionen."); return; }
        if (base == null) { info("Kalibratorn är inte hittad ännu."); return; }
        new Thread(() -> {
            Net.Resp r = Net.http(net.wifi, "GET", base + "/api/live", null, null, 3000);
            String aVer = "?", bVer = "", bIp = "";
            boolean link = false;
            try {
                JSONObject o = new JSONObject(r.text());
                aVer = o.optString("fw", "?"); bVer = o.optString("bVer", ""); bIp = o.optString("bIp", ""); link = o.optBoolean("link", false);
            } catch (Exception ignored) { }
            final String fa = aVer, fb = bVer, fip = bIp; final boolean fl = link && !bIp.isEmpty();
            ui.post(() -> {
                StringBuilder m = new StringBuilder();
                m.append("I appen: version ").append(ver).append("\n\n");
                m.append("ESP TX/RX (plotterbussen): ").append(fa).append(fa.equals(ver) ? " ✓" : " → " + ver).append("\n");
                if (fl) m.append("ESP RX (givarbussen): ").append(fb.isEmpty() ? "?" : fb).append(fb.equals(ver) ? " ✓" : " → " + ver).append("\n");
                else m.append("ESP RX: inte ansluten eller saknar WiFi-adress – uppdateras inte.\n");
                m.append("\nKalibratorn startar om efter uppdateringen. Gör det inte mitt i en manöver.");
                new AlertDialog.Builder(this).setTitle("Uppdatera kalibratorn").setMessage(m.toString())
                        .setPositiveButton("Uppdatera", (d, w) -> runUpdate(ver, fl ? "http://" + fip : null))
                        .setNegativeButton("Avbryt", null).show();
            });
        }).start();
    }

    private void runUpdate(String ver, String bBase) {
        final AlertDialog dlg = new AlertDialog.Builder(this).setTitle("Uppdaterar").setMessage("Förbereder…").setCancelable(false).show();
        new Thread(() -> {
            StringBuilder res = new StringBuilder();
            if (bBase != null) {
                byte[] fb = Updater.bundled(this, "givare.bin");
                String e = fb == null ? "filen saknas i appen" : Updater.upload(net, bBase, fb, "givare.bin", pc -> ui.post(() -> dlg.setMessage("ESP RX (givarbussen): " + pc + " %")));
                res.append("ESP RX: ").append(e == null ? "klar ✓" : "misslyckades – " + e).append("\n");
            }
            byte[] fa = Updater.bundled(this, "devkit.bin");
            String e = fa == null ? "filen saknas i appen" : Updater.upload(net, base, fa, "devkit.bin", pc -> ui.post(() -> dlg.setMessage("ESP TX/RX (plotterbussen): " + pc + " %")));
            res.append("ESP TX/RX: ").append(e == null ? "klar ✓" : "misslyckades – " + e);
            ui.post(() -> {
                dlg.dismiss();
                new AlertDialog.Builder(this).setTitle("Uppdatering").setMessage(res + "\n\nVid fel startar den gamla versionen som vanligt.")
                        .setPositiveButton("OK", null).show();
                ui.postDelayed(this::search, 4000);
            });
        }).start();
    }

    private void info(String msg) { new AlertDialog.Builder(this).setMessage(msg).setPositiveButton("OK", null).show(); }

    // ---------------- Demoläge: appen körs med simulerad båt utan kalibrator ----------------
    private void startDemo() {
        searching = false;
        base = null;
        stopService(new Intent(this, AlarmService.class));
        web.clearHistory();
        web.loadUrl("file:///android_asset/app.html?demo=1");
    }

    private void showMenu() {
        boolean al = prefs.getBoolean("alarm", true);
        String mb = String.format(Locale.ROOT, "%.1f", net.tileBytes() / 1048576.0);
        String[] items = {
                (al ? "Stäng av" : "Slå på") + " larm i bakgrunden",
                "Sök kalibratorn igen",
                "Ange adress manuellt",
                "Rensa sparade sjökort (" + net.tileCount() + " bitar, " + mb + " MB)",
                "Status: WiFi " + (net.wifi != null ? "ja" : "nej") + ", internet " + (net.hasInet() ? "ja" : "nej"),
                "Uppdatera kalibratorn (firmware " + (Updater.bundledVersion(this).isEmpty() ? "saknas" : "v" + Updater.bundledVersion(this)) + " i appen)",
                "Demoläge (simulerad båt)",
                "Kölvatten – turer och analys"
        };
        new AlertDialog.Builder(this).setTitle("Kalibrator-appen").setItems(items, (d, w) -> {
            if (w == 0) {
                prefs.edit().putBoolean("alarm", !al).apply();
                startAlarm();
            } else if (w == 1) {
                search();
            } else if (w == 2) {
                EditText e = new EditText(this);
                e.setText(prefs.getString("manual", "http://192.168.4.1"));
                new AlertDialog.Builder(this).setTitle("Kalibratorns adress").setView(e)
                        .setPositiveButton("Spara", (d2, w2) -> {
                            String v = e.getText().toString().trim().replaceAll("/+$", "");
                            if (!v.isEmpty() && !v.startsWith("http")) v = "http://" + v;
                            prefs.edit().putString("manual", v).apply();
                            searching = false;
                            ui.postDelayed(this::search, 300);
                        }).setNegativeButton("Avbryt", null).show();
            } else if (w == 3) {
                net.clearTiles();
            } else if (w == 5) {
                checkFirmware();
            } else if (w == 6) {
                startDemo();
            } else if (w == 7) {
                startActivity(new Intent(this, KolvActivity.class));
            }
        }).show();
    }
}
