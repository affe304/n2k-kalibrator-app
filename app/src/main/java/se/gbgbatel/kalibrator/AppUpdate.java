package se.gbgbatel.kalibrator;

import android.app.Activity;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageInstaller;
import android.net.Network;
import android.os.Build;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.HashMap;
import java.util.Map;

/**
 * Appen uppdaterar sig själv: senaste releasen på GitHub hämtas över internet (mobildata eller WiFi med
 * internet, inte kalibratorns WiFi) och APK:n lämnas till Androids paketinstallerare. Android frågar en gång
 * om appen får installera appar, och sedan bekräftar man varje uppdatering i Androids egen ruta.
 */
public class AppUpdate {
    static final String API = "https://api.github.com/repos/affe304/n2k-kalibrator-app/releases/latest";
    static final String APK = "app-release.apk";
    static final String ACTION = "se.gbgbatel.kalibrator.INSTALL_STATUS";

    public static class Info {
        public int code;              // byggnummer, t.ex. 17 för v1.0.17
        public String name = "";      // t.ex. 1.0.17
        public String url = "";
        public long size;
        public String err;
    }

    public static int installedCode(Context c) {
        try {
            PackageInfo p = c.getPackageManager().getPackageInfo(c.getPackageName(), 0);
            return Build.VERSION.SDK_INT >= 28 ? (int) p.getLongVersionCode() : p.versionCode;
        } catch (Exception e) { return 0; }
    }

    public static String installedName(Context c) {
        try { return c.getPackageManager().getPackageInfo(c.getPackageName(), 0).versionName; }
        catch (Exception e) { return "?"; }
    }

    /** Senaste releasen på GitHub. Körs i en bakgrundstråd. */
    public static Info latest(Net net) {
        Info i = new Info();
        Network n = net.inet();
        if (n == null) { i.err = "Inget internet. Slå på mobildata eller anslut till ett WiFi med internet."; return i; }
        Map<String, String> h = new HashMap<>();
        h.put("Accept", "application/vnd.github+json");
        Net.Resp r = Net.http(n, "GET", API, h, null, 8000);
        if (r.code != 200) { i.err = r.code > 0 ? "GitHub svarade " + r.code : r.err; return i; }
        try {
            JSONObject o = new JSONObject(r.text());
            String tag = o.optString("tag_name", "");                 // v1.0.17
            i.name = tag.startsWith("v") ? tag.substring(1) : tag;
            i.code = Integer.parseInt(i.name.substring(i.name.lastIndexOf('.') + 1));
            JSONArray a = o.optJSONArray("assets");
            for (int k = 0; a != null && k < a.length(); k++) {
                JSONObject x = a.getJSONObject(k);
                if (APK.equals(x.optString("name"))) { i.url = x.optString("browser_download_url", ""); i.size = x.optLong("size", 0); }
            }
            if (i.url.isEmpty()) i.err = "Releasen " + tag + " saknar APK.";
        } catch (Exception e) {
            i.err = "Kunde inte läsa svaret från GitHub.";
        }
        return i;
    }

    /** Laddar ner till fil. Returnerar null om det gick bra, annars felmeddelande. */
    public static String download(Net net, String url, File f, Updater.Progress p) {
        Network n = net.inet();
        if (n == null) return "Inget internet.";
        HttpURLConnection c = null;
        try {
            c = (HttpURLConnection) n.openConnection(new URL(url));
            c.setConnectTimeout(10000);
            c.setReadTimeout(30000);
            c.setInstanceFollowRedirects(true);              // GitHub skickar vidare till sin fillagring
            c.setRequestProperty("User-Agent", Net.UA);
            int code = c.getResponseCode();
            if (code != 200) return "Nedladdningen svarade " + code + ".";
            long len = c.getContentLengthLong();
            long got = 0;
            try (InputStream is = c.getInputStream(); OutputStream os = new FileOutputStream(f)) {
                byte[] b = new byte[32768];
                int k, last = -1;
                while ((k = is.read(b)) > 0) {
                    os.write(b, 0, k);
                    got += k;
                    if (len > 0 && p != null) { int pc = (int) (got * 100 / len); if (pc != last) { p.on(pc); last = pc; } }
                }
            }
            if (len > 0 && got != len) return "Nedladdningen avbröts.";
            return null;
        } catch (Exception e) {
            return e.getClass().getSimpleName() + ": " + e.getMessage();
        } finally {
            if (c != null) c.disconnect();
        }
    }

    /**
     * Lämnar APK:n till Androids paketinstallerare. Svaret kommer tillbaka till MainActivity (onNewIntent)
     * med ACTION, och där visas Androids bekräftelseruta.
     */
    public static String install(Activity a, File apk) {
        try {
            PackageInstaller pi = a.getPackageManager().getPackageInstaller();
            PackageInstaller.SessionParams sp = new PackageInstaller.SessionParams(PackageInstaller.SessionParams.MODE_FULL_INSTALL);
            sp.setAppPackageName(a.getPackageName());
            sp.setSize(apk.length());
            // Från Android 12 kan senare uppdateringar gå utan bekräftelse när appen själv installerade förra versionen
            if (Build.VERSION.SDK_INT >= 31) sp.setRequireUserAction(PackageInstaller.SessionParams.USER_ACTION_NOT_REQUIRED);
            int id = pi.createSession(sp);
            try (PackageInstaller.Session s = pi.openSession(id)) {
                try (InputStream in = new FileInputStream(apk); OutputStream out = s.openWrite("app.apk", 0, apk.length())) {
                    byte[] b = new byte[65536];
                    int k;
                    while ((k = in.read(b)) > 0) out.write(b, 0, k);
                    s.fsync(out);
                }
                Intent i = new Intent(a, MainActivity.class).setAction(ACTION);
                int fl = PendingIntent.FLAG_UPDATE_CURRENT | (Build.VERSION.SDK_INT >= 31 ? PendingIntent.FLAG_MUTABLE : 0);
                s.commit(PendingIntent.getActivity(a, id, i, fl).getIntentSender());
            }
            return null;
        } catch (Exception e) {
            return e.getClass().getSimpleName() + ": " + e.getMessage();
        }
    }
}
