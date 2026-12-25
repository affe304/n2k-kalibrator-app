package se.gbgbatel.kalibrator;

import android.Manifest;
import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageInstaller;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.net.Uri;
import android.net.nsd.NsdManager;
import android.net.nsd.NsdServiceInfo;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;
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
import android.widget.Toast;

import com.google.mlkit.vision.barcode.common.Barcode;
import com.google.mlkit.vision.codescanner.GmsBarcodeScannerOptions;
import com.google.mlkit.vision.codescanner.GmsBarcodeScanning;

import org.json.JSONObject;

import java.io.ByteArrayInputStream;
import java.io.File;
import java.net.InetAddress;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Locale;
import java.util.Map;

public class MainActivity extends Activity {

    /** Android 15 ritar appen under status- och navigeringsfältet. Lägg WebView innanför dem (och ovanför tangentbordet). */
    static android.view.View insetFrame(Activity a, WebView w) {
        android.widget.FrameLayout f = new android.widget.FrameLayout(a);
        f.setBackgroundColor(android.graphics.Color.rgb(7, 18, 29));
        f.addView(w, new android.widget.FrameLayout.LayoutParams(-1, -1));
        f.setOnApplyWindowInsetsListener((v, ins) -> {
            if (android.os.Build.VERSION.SDK_INT >= 30) {
                android.graphics.Insets s = ins.getInsets(android.view.WindowInsets.Type.systemBars() | android.view.WindowInsets.Type.displayCutout());
                android.graphics.Insets k = ins.getInsets(android.view.WindowInsets.Type.ime());
                v.setPadding(s.left, s.top, s.right, Math.max(s.bottom, k.bottom));
            } else {
                v.setPadding(ins.getSystemWindowInsetLeft(), ins.getSystemWindowInsetTop(), ins.getSystemWindowInsetRight(), ins.getSystemWindowInsetBottom());
            }
            return ins;
        });
        return f;
    }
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
    private Uri camUri;   // där kameran ska spara bilden när webbsidan ber om en bild
    private static final int REQ_FILE = 42, REQ_INSTALL = 43;
    private volatile AppUpdate.Info newApp;    // nyare appversion på GitHub (från kollen vid start)
    private AppUpdate.Info pendingApp;         // väntar på att Android ska tillåta installation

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
        setContentView(insetFrame(this, web));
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
                fileCb = cb; camUri = null;
                boolean img = false;
                for (String t : p.getAcceptTypes()) if (t != null && t.startsWith("image")) img = true;
                Intent i = new Intent(Intent.ACTION_GET_CONTENT).addCategory(Intent.CATEGORY_OPENABLE).setType(img ? "image/*" : "*/*");
                Intent ch = Intent.createChooser(i, img ? "Fota eller välj bild" : "Välj fil");
                if (img && Build.VERSION.SDK_INT >= 29) {   // kameran sparar bilden i Bilder/Kalibrator
                    try {
                        android.content.ContentValues cv = new android.content.ContentValues();
                        cv.put(android.provider.MediaStore.Images.Media.DISPLAY_NAME, "bana_" + System.currentTimeMillis() + ".jpg");
                        cv.put(android.provider.MediaStore.Images.Media.MIME_TYPE, "image/jpeg");
                        cv.put(android.provider.MediaStore.Images.Media.RELATIVE_PATH, "Pictures/Kalibrator");
                        camUri = getContentResolver().insert(android.provider.MediaStore.Images.Media.EXTERNAL_CONTENT_URI, cv);
                        if (camUri != null) {
                            Intent cam = new Intent(android.provider.MediaStore.ACTION_IMAGE_CAPTURE).putExtra(android.provider.MediaStore.EXTRA_OUTPUT, camUri)
                                    .addFlags(Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
                            ch.putExtra(Intent.EXTRA_INITIAL_INTENTS, new Intent[]{cam});
                        }
                    } catch (Exception ignored) { camUri = null; }
                }
                try { startActivityForResult(ch, REQ_FILE); }
                catch (Exception e) { fileCb = null; return false; }
                return true;
            }
        });
        web.setWebViewClient(new Client());

        if (Build.VERSION.SDK_INT >= 33 && checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
            requestPermissions(new String[]{Manifest.permission.POST_NOTIFICATIONS}, 1);

        startNsd();
        search();
        handleInstall(getIntent());
        ui.postDelayed(this::quietAppCheck, 8000);   // när mobildatan hunnit komma upp
    }

    @Override
    protected void onNewIntent(Intent i) {
        super.onNewIntent(i);
        handleInstall(i);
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
            Uri[] r = WebChromeClient.FileChooserParams.parseResult(res, data);
            boolean camUsed = res == RESULT_OK && (r == null || r.length == 0) && camUri != null;
            if (camUsed) r = new Uri[]{camUri};
            else if (camUri != null) { try { getContentResolver().delete(camUri, null, null); } catch (Exception ignored) { } }
            fileCb.onReceiveValue(r);
            fileCb = null; camUri = null;
        }
        if (req == REQ_INSTALL && pendingApp != null) {
            AppUpdate.Info p = pendingApp;
            pendingApp = null;
            if (getPackageManager().canRequestPackageInstalls()) downloadApp(p);
            else info("Appen fick inte tillstånd att installera uppdateringar. Slå på \"Tillåt från den här källan\" för Kalibrator och försök igen.");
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
        status("Söker kalibratorn…<br><br>Anslut surfplattan till WiFi-nätet <b>N2K-Calibrator</b> (hette N2K-Kalibrator före v1.0.64), eller till båtens WiFi om kalibratorn är ansluten dit.");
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
                if (round == 3) ui.post(() -> status("Hittar inte kalibratorn ännu.<br><br>Kontrollera att surfplattan är ansluten till <b>N2K-Calibrator</b> och att kalibratorn har ström. Fortsätter söka…"));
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
                    String sn = i.getServiceName() == null ? "" : i.getServiceName().toLowerCase(Locale.ROOT);
                    if (!sn.contains("calibrator") && !sn.contains("kalibrator")) return;   // calibrator från v1.0.64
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
            if (h.equals("fonts.googleapis.com") || h.equals("fonts.gstatic.com")) {
                // typsnitten hämtas via mobildata och sparas, så de finns kvar till sjöss utan internet
                byte[] d = net.tile(u.toString());
                if (d == null) return new WebResourceResponse("text/plain", "utf-8", 404, "Not Found", cors, new ByteArrayInputStream(new byte[0]));
                String p = u.getPath() == null ? "" : u.getPath();
                String mime = h.startsWith("fonts.googleapis") ? "text/css" : p.endsWith(".woff2") ? "font/woff2" : p.endsWith(".ttf") ? "font/ttf" : "application/octet-stream";
                return new WebResourceResponse(mime, null, 200, "OK", cors, new ByteArrayInputStream(d));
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
        public void menu() { ui.post(() -> showAppMenu("", "")); }

        /** Appens meny i samma stil som sidan. view "upd" öppnar uppdateringarna direkt, theme = sidans tema (day/red). */
        @JavascriptInterface
        public void openMenu(String view, String theme) { ui.post(() -> showAppMenu(view, theme)); }

        @JavascriptInterface
        public String recState() { return Recorder.get(MainActivity.this).state().toString(); }

        @JavascriptInterface
        public String recSet(String json) {
            try { Recorder.get(MainActivity.this).set(new JSONObject(json)); } catch (Exception ignored) { }
            ui.post(MainActivity.this::startAlarm);
            return recState();
        }

        /** Hämtar en logg från kalibratorns SD-kort till surfplattan och öppnar den i Kölvatten. */
        @JavascriptInterface
        public void sdOpen(String name) {
            final String n = new java.io.File(name).getName();
            if (base == null || !n.matches("[A-Za-z0-9._-]{5,20}")) return;
            new Thread(() -> {
                java.io.File dst = new java.io.File(Recorder.dir(MainActivity.this), "SD_" + n);
                boolean ok = false;
                try {
                    java.net.URL u = new java.net.URL(base + "/api/sdfile?n=" + java.net.URLEncoder.encode(n, "UTF-8"));
                    java.net.HttpURLConnection c = (java.net.HttpURLConnection) (net.wifi != null ? net.wifi.openConnection(u) : u.openConnection());
                    c.setConnectTimeout(5000); c.setReadTimeout(30000);
                    if (c.getResponseCode() == 200) {
                        try (java.io.InputStream in = c.getInputStream(); java.io.FileOutputStream out = new java.io.FileOutputStream(dst)) {
                            byte[] b = new byte[16384]; int k; while ((k = in.read(b)) > 0) out.write(b, 0, k);
                        }
                        ok = true;
                    }
                    c.disconnect();
                } catch (Exception ignored) { }
                final boolean fok = ok;
                ui.post(() -> {
                    if (!fok) { android.widget.Toast.makeText(MainActivity.this, "Kunde inte hämta " + n, android.widget.Toast.LENGTH_LONG).show(); return; }
                    startActivity(new Intent(MainActivity.this, KolvActivity.class).putExtra("open", dst.getName()));
                });
            }).start();
        }

        @JavascriptInterface
        public void kolv() { ui.post(() -> startActivity(new Intent(MainActivity.this, KolvActivity.class))); }

        @JavascriptInterface
        public void demo() { ui.post(MainActivity.this::startDemo); }

        /** Skanna en WiFi-QR-kod (t.ex. båtrouterns). Svar till window.__wifiQR({ssid, pass, raw} eller {err}). */
        @JavascriptInterface
        public void scanWifi() { ui.post(MainActivity.this::scanWifi); }
    }

    // ---------------- Skanna WiFi-QR-kod med Googles kodskanner ----------------
    private void scanWifi() {
        GmsBarcodeScannerOptions o = new GmsBarcodeScannerOptions.Builder()
                .setBarcodeFormats(Barcode.FORMAT_QR_CODE).enableAutoZoom().build();
        try {
            GmsBarcodeScanning.getClient(this, o).startScan()
                    .addOnSuccessListener(b -> {
                        JSONObject r = new JSONObject();
                        try {
                            r.put("raw", b.getRawValue() == null ? "" : b.getRawValue());
                            Barcode.WiFi w = b.getWifi();
                            if (w != null) {
                                r.put("ssid", w.getSsid() == null ? "" : w.getSsid());
                                r.put("pass", w.getPassword() == null ? "" : w.getPassword());
                            }
                        } catch (Exception ignored) { }
                        wifiResult(r);
                    })
                    .addOnFailureListener(e -> wifiError("Skannern kunde inte starta: " + e.getMessage()));
        } catch (Exception e) {
            wifiError("Skannern finns inte på den här enheten (kräver Google Play-tjänster).");
        }
    }

    private void wifiError(String msg) {
        JSONObject r = new JSONObject();
        try { r.put("err", msg); } catch (Exception ignored) { }
        wifiResult(r);
    }

    private void wifiResult(JSONObject r) {
        web.evaluateJavascript("window.__wifiQR&&window.__wifiQR(" + r + ")", null);
    }

    private void info(String msg) { new AlertDialog.Builder(this).setMessage(msg).setPositiveButton("OK", null).show(); }

    // ---------------- Uppdatera appen själv från GitHub ----------------
    /** Kollar tyst en gång vid start. Finns en nyare version visas en kort notis och menyraden säger det. */
    private void quietAppCheck() {
        new Thread(() -> {
            AppUpdate.Info i = AppUpdate.latest(net);
            if (i.err == null && i.code > AppUpdate.installedCode(this)) {
                newApp = i;
                ui.post(() -> Toast.makeText(this, "Ny version av appen finns (" + i.name + "). Se Meny → Uppdateringar.", Toast.LENGTH_LONG).show());
            }
        }).start();
    }

    private void startAppUpdate(AppUpdate.Info i) {
        if (!getPackageManager().canRequestPackageInstalls()) {
            pendingApp = i;
            new AlertDialog.Builder(this).setTitle("Tillstånd behövs en gång")
                    .setMessage("Android måste tillåta att Kalibrator installerar sina egna uppdateringar. Slå på \"Tillåt från den här källan\" och gå sedan tillbaka.")
                    .setPositiveButton("Öppna inställningen", (d, w) -> {
                        try {
                            startActivityForResult(new Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES, Uri.parse("package:" + getPackageName())), REQ_INSTALL);
                        } catch (Exception e) { pendingApp = null; info("Kunde inte öppna inställningen: " + e.getMessage()); }
                    })
                    .setNegativeButton("Avbryt", (d, w) -> pendingApp = null).show();
            return;
        }
        downloadApp(i);
    }

    private void downloadApp(AppUpdate.Info i) {
        final boolean inMenu = menuWeb != null;
        final AlertDialog dlg = inMenu ? null : new AlertDialog.Builder(this).setTitle("Uppdaterar appen").setMessage("Laddar ner " + i.name + "…").setCancelable(false).show();
        new Thread(() -> {
            File f = new File(getCacheDir(), "update.apk");
            String e = AppUpdate.download(net, i.url, f, pc -> {
                if (inMenu) menuJs("__prog", "'app'," + pc + "," + JSONObject.quote("Laddar ner " + i.name + ": " + pc + " %"));
                else ui.post(() -> dlg.setMessage("Laddar ner " + i.name + ": " + pc + " %"));
            });
            if (e == null) {
                if (inMenu) menuJs("__prog", "'app',100," + JSONObject.quote("Lämnar över till Android…"));
                else ui.post(() -> dlg.setMessage("Lämnar över till Android…"));
                e = AppUpdate.install(this, f);
            }
            f.delete();
            final String err = e;
            ui.post(() -> {
                if (dlg != null) dlg.dismiss();
                if (inMenu) menuJs("__appDone", JSONObject.quote(err == null ? "Bekräfta installationen i Androids ruta." : "Uppdateringen misslyckades: " + err));
                else if (err != null) info("Uppdateringen misslyckades.\n\n" + err);
            });
        }).start();
    }

    /** Svar från Androids paketinstallerare (se AppUpdate.install). */
    private void handleInstall(Intent i) {
        if (i == null || !AppUpdate.ACTION.equals(i.getAction())) return;
        int st = i.getIntExtra(PackageInstaller.EXTRA_STATUS, PackageInstaller.STATUS_FAILURE);
        if (st == PackageInstaller.STATUS_PENDING_USER_ACTION) {
            Intent confirm;
            if (Build.VERSION.SDK_INT >= 33) confirm = i.getParcelableExtra(Intent.EXTRA_INTENT, Intent.class);
            else confirm = i.getParcelableExtra(Intent.EXTRA_INTENT);
            if (confirm != null) {
                try { startActivity(confirm); } catch (Exception e) { info("Kunde inte visa installationen: " + e.getMessage()); }
            }
        } else if (st == PackageInstaller.STATUS_FAILURE_ABORTED) {
            Toast.makeText(this, "Uppdateringen avbröts.", Toast.LENGTH_SHORT).show();
        } else if (st != PackageInstaller.STATUS_SUCCESS) {
            String m = i.getStringExtra(PackageInstaller.EXTRA_STATUS_MESSAGE);
            info("Installationen misslyckades." + (m != null ? "\n\n" + m : ""));
        }
    }

    // ---------------- Demoläge: appen körs med simulerad båt utan kalibrator ----------------
    private void startDemo() {
        searching = false;
        base = null;
        stopService(new Intent(this, AlarmService.class));
        web.clearHistory();
        web.loadUrl("file:///android_asset/app.html?demo=1");
    }

    // ---------------- Appens meny: egen sida (assets/meny.html) i ett lager ovanpå kalibratorns sida ----------------
    private android.app.Dialog menuDlg;
    private WebView menuWeb;

    private void showAppMenu(String view, String theme) {
        if (menuDlg != null && menuDlg.isShowing()) return;
        menuDlg = new android.app.Dialog(this, android.R.style.Theme_Translucent_NoTitleBar);
        menuWeb = new WebView(this);
        menuWeb.setBackgroundColor(Color.TRANSPARENT);
        menuWeb.getSettings().setJavaScriptEnabled(true);
        menuWeb.addJavascriptInterface(new MenuBridge(), "AppMenu");
        String t = theme == null ? "" : theme.replaceAll("[^a-z ]", "");
        menuWeb.loadUrl("file:///android_asset/meny.html?v=" + ("upd".equals(view) ? "upd" : "") + "&t=" + Uri.encode(t));
        menuDlg.setContentView(menuWeb);
        android.view.Window w = menuDlg.getWindow();
        if (w != null) {
            w.setLayout(WindowManager.LayoutParams.MATCH_PARENT, WindowManager.LayoutParams.MATCH_PARENT);
            w.setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_RESIZE);
        }
        menuDlg.setOnDismissListener(d -> { if (menuWeb != null) menuWeb.destroy(); menuWeb = null; menuDlg = null; });
        menuDlg.show();
    }

    private void closeMenu() { if (menuDlg != null) menuDlg.dismiss(); }

    /** Kör ett anrop i menysidan, t.ex. js("__prog", "'cal',40,'Laddar upp'"). */
    private void menuJs(String fn, String args) {
        ui.post(() -> { if (menuWeb != null) menuWeb.evaluateJavascript("window." + fn + "&&window." + fn + "(" + args + ")", null); });
    }

    public class MenuBridge {
        @JavascriptInterface
        public String state() {
            JSONObject o = new JSONObject();
            try {
                o.put("base", base == null ? "" : base);
                o.put("manual", prefs.getString("manual", ""));
                o.put("wifi", net.wifi != null);
                o.put("inet", net.inetKind());
                o.put("alarm", prefs.getBoolean("alarm", true));
                o.put("tiles", net.tileCount());
                o.put("tilesMB", String.format(Locale.ROOT, "%.1f", net.tileBytes() / 1048576.0));
                o.put("app", AppUpdate.installedName(MainActivity.this));
                o.put("fw", Updater.bundledVersion(MainActivity.this));
                if (newApp != null) o.put("newApp", new JSONObject().put("name", newApp.name).put("size", newApp.size).put("newer", true));
            } catch (Exception ignored) { }
            return o.toString();
        }

        /** Läser kalibratorns /api/live och skickar till window.__live. */
        @JavascriptInterface
        public void live() {
            final String b = base;
            if (b == null) return;
            new Thread(() -> {
                Net.Resp r = Net.http(net.wifi, "GET", b + "/api/live", null, null, 3000);
                String j = "null";
                if (r.code == 200) { try { j = new JSONObject(r.text()).toString(); } catch (Exception ignored) { } }
                menuJs("__live", j);
            }).start();
        }

        @JavascriptInterface
        public void checkApp() {
            new Thread(() -> {
                AppUpdate.Info i = AppUpdate.latest(net);
                JSONObject o = new JSONObject();
                try {
                    if (i.err != null) o.put("err", i.err);
                    else {
                        boolean newer = i.code > AppUpdate.installedCode(MainActivity.this);
                        if (newer) newApp = i;
                        o.put("name", i.name).put("size", i.size).put("newer", newer);
                    }
                } catch (Exception ignored) { }
                menuJs("__app", o.toString());
            }).start();
        }

        @JavascriptInterface
        public void updateApp() { ui.post(() -> { if (newApp != null) startAppUpdate(newApp); }); }

        @JavascriptInterface
        public void updateCal() { new Thread(MainActivity.this::updateCalibrator).start(); }

        @JavascriptInterface
        public void search() { ui.post(() -> { searching = false; MainActivity.this.search(); }); }

        @JavascriptInterface
        public void setManual(String v) {
            String a = v == null ? "" : v.trim().replaceAll("/+$", "");
            if (!a.isEmpty() && !a.startsWith("http")) a = "http://" + a;
            prefs.edit().putString("manual", a).apply();
            ui.post(() -> { searching = false; MainActivity.this.search(); });
        }

        @JavascriptInterface
        public void clearTiles() { net.clearTiles(); }

        @JavascriptInterface
        public void setAlarm(boolean on) { prefs.edit().putBoolean("alarm", on).apply(); ui.post(MainActivity.this::startAlarm); }

        @JavascriptInterface
        public void demo() { ui.post(() -> { closeMenu(); startDemo(); }); }

        @JavascriptInterface
        public void kolv() { ui.post(() -> { closeMenu(); startActivity(new Intent(MainActivity.this, KolvActivity.class)); }); }

        @JavascriptInterface
        public void qr() {
            ui.post(() -> {
                if (base == null) { Toast.makeText(MainActivity.this, "Kalibratorn är inte hittad ännu.", Toast.LENGTH_SHORT).show(); return; }
                closeMenu(); web.loadUrl(base + "/installningar?qr=1");
            });
        }

        @JavascriptInterface
        public void ota() {
            ui.post(() -> {
                if (base == null) { Toast.makeText(MainActivity.this, "Kalibratorn är inte hittad ännu.", Toast.LENGTH_SHORT).show(); return; }
                closeMenu(); web.loadUrl(base + "/ota");
            });
        }

        @JavascriptInterface
        public void close() { ui.post(MainActivity.this::closeMenu); }

        @JavascriptInterface
        public void copy(String t) {
            android.content.ClipboardManager cb = (android.content.ClipboardManager) getSystemService(CLIPBOARD_SERVICE);
            if (cb != null) cb.setPrimaryClip(android.content.ClipData.newPlainText("Kalibratorn", t));
        }
    }

    // ---------------- Uppdatera kalibratorn (ESP TX/RX eller skärmkortet, och ESP RX) med firmware som följer med appen ----------------
    private void updateCalibrator() {
        final String b = base;
        if (b == null) { menuJs("__calDone", JSONObject.quote("Kalibratorn är inte hittad.")); return; }
        Net.Resp r = Net.http(net.wifi, "GET", b + "/api/live", null, null, 3000);
        String bIp = "", hw = "", bVer = ""; boolean link = false;
        try { JSONObject o = new JSONObject(r.text()); hw = o.optString("hw", ""); bIp = o.optString("bIp", ""); link = o.optBoolean("link", false); bVer = o.optString("bVer", ""); } catch (Exception ignored) { }
        // bVer är byggnumret (t.ex. "54" = v1.0.54). Från v1.0.64 heter WiFi N2K-Calibrator. En äldre ESP RX hittar bara N2K-Kalibrator, så den måste uppdateras före ESP TX/RX.
        int rv = -1; try { java.util.regex.Matcher m = java.util.regex.Pattern.compile("(\\d+)\\s*$").matcher(bVer); if (m.find()) rv = Integer.parseInt(m.group(1)); } catch (Exception ignored) { }
        final boolean rxOld = link && rv >= 0 && rv < 64;
        boolean rxDone = false;
        final boolean skarm = hw.equals("s3disp");
        // ESP RX sitter bara på kalibratorns eget nät (192.168.4.x). Är telefonen på båtens WiFi når den inte ESP RX.
        final boolean away = bIp.startsWith("192.168.4.") && !b.startsWith("http://192.168.4.");
        StringBuilder res = new StringBuilder();
        if (link && !bIp.isEmpty() && !away) {
            byte[] fb = Updater.bundled(this, "givare.bin");
            String e = fb == null ? "filen saknas i appen" : Updater.upload(net, "http://" + bIp, fb, "givare.bin",
                    pc -> menuJs("__prog", "'cal'," + pc + "," + JSONObject.quote("ESP RX: " + pc + " %")));
            res.append("ESP RX: ").append(e == null ? "klar ✓" : "misslyckades – " + e).append("\n");
            rxDone = e == null;
        } else if (link && away) res.append("ESP RX: hoppades över – anslut telefonen till N2K-Calibrator för att uppdatera den.\n");
        final String fn = skarm ? "skarm.bin" : "devkit.bin", nm = skarm ? "Skärmkalibratorn" : "ESP TX/RX";
        if (rxOld && !rxDone && !skarm) {
            res.append(nm).append(": väntar – ESP RX måste uppdateras först, eftersom kalibratorns WiFi byter namn till N2K-Calibrator. Anslut telefonen till kalibratorns WiFi och tryck Uppdatera igen.");
            menuJs("__calDone", JSONObject.quote(res.toString()));
            return;
        }
        byte[] fa = Updater.bundled(this, fn);
        String e = fa == null ? "filen saknas i appen" : Updater.upload(net, b, fa, fn,
                pc -> menuJs("__prog", "'cal'," + pc + "," + JSONObject.quote(nm + ": " + pc + " %")));
        res.append(nm).append(": ").append(e == null ? "klar ✓ – startar om" : "misslyckades – " + e + ". Den gamla versionen körs som vanligt.");
        menuJs("__calDone", JSONObject.quote(res.toString()));
        ui.postDelayed(() -> { searching = false; search(); }, 5000);
    }
}
