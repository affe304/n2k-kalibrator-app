package se.gbgbatel.kalibrator;

import android.content.Context;
import android.content.SharedPreferences;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.File;
import java.io.FileOutputStream;
import java.text.SimpleDateFormat;
import java.util.Calendar;
import java.util.Date;
import java.util.Locale;

/**
 * Loggar kalibratorns värden till filer i YDVR-04-format (samma som Yacht Devices voyage recorder),
 * så att Kölvatten kan läsa dem direkt. Rå värden skrivs med givarens källadress och kalibrerade
 * med kalibratorns adress, som presenterar sig som "Spruce Hill Calibrator" (PGN 126996).
 */
public class Recorder {
    private static final long GAP_NEW_FILE = 10 * 60 * 1000L;   // ny fil efter 10 min utan kontakt
    private static Recorder inst;

    private final Context ctx;
    private final SharedPreferences p;
    private FileOutputStream out;
    private File file;
    private long fileStart, lastData, bytes;
    private final boolean[] infoSent = new boolean[256];
    private int sid;

    public static synchronized Recorder get(Context c) {
        if (inst == null) inst = new Recorder(c.getApplicationContext());
        return inst;
    }

    private Recorder(Context c) { ctx = c; p = c.getSharedPreferences("app", Context.MODE_PRIVATE); }

    public static File dir(Context c) { File d = new File(c.getFilesDir(), "turer"); d.mkdirs(); return d; }

    // ---------------- När ska vi logga? ----------------
    /** Loggning påslagen nu (knapp eller schema)? */
    public boolean wanted(long now) {
        if (p.getBoolean("recOn", false)) {
            long until = p.getLong("recUntil", 0);
            if (until == 0 || now < until) return true;
            p.edit().putBoolean("recOn", false).putLong("recUntil", 0).apply();
        }
        if (p.getBoolean("recSched", false)) {
            Calendar c = Calendar.getInstance(); c.setTimeInMillis(now);
            int m = c.get(Calendar.HOUR_OF_DAY) * 60 + c.get(Calendar.MINUTE);
            int a = p.getInt("recFrom", 9 * 60), b = p.getInt("recTo", 18 * 60);
            return a <= b ? (m >= a && m < b) : (m >= a || m < b);
        }
        return false;
    }

    /** Behöver bakgrundstjänsten köra för loggningens skull (nu eller senare enligt schema)? */
    public boolean needsService() { return p.getBoolean("recOn", false) || p.getBoolean("recSched", false); }

    public synchronized JSONObject state() {
        JSONObject o = new JSONObject();
        try {
            long now = System.currentTimeMillis();
            o.put("on", p.getBoolean("recOn", false));
            o.put("until", p.getLong("recUntil", 0));
            o.put("sched", p.getBoolean("recSched", false));
            o.put("from", p.getInt("recFrom", 9 * 60));
            o.put("to", p.getInt("recTo", 18 * 60));
            o.put("active", out != null && now - lastData < 5000);
            o.put("file", file != null ? file.getName() : "");
            o.put("bytes", bytes);
            o.put("since", fileStart);
            long tot = 0; File[] fs = dir(ctx).listFiles(); int n = 0;
            if (fs != null) for (File f : fs) { tot += f.length(); n++; }
            o.put("files", n); o.put("total", tot);
        } catch (Exception ignored) { }
        return o;
    }

    public synchronized void set(JSONObject o) {
        SharedPreferences.Editor e = p.edit();
        if (o.has("on")) e.putBoolean("recOn", o.optBoolean("on"));
        if (o.has("until")) e.putLong("recUntil", o.optLong("until"));
        if (o.has("sched")) e.putBoolean("recSched", o.optBoolean("sched"));
        if (o.has("from")) e.putInt("recFrom", o.optInt("from"));
        if (o.has("to")) e.putInt("recTo", o.optInt("to"));
        e.apply();
        if (o.has("on") && !o.optBoolean("on")) close();
    }

    public synchronized String currentName() { return out != null ? file.getName() : ""; }

    public synchronized void close() {
        try { if (out != null) out.close(); } catch (Exception ignored) { }
        out = null;
    }

    /** Ingen kontakt: stäng filen om tystnaden blivit lång, annars skriv bara tid så filen hålls sammanhängande. */
    public synchronized void tick(long now) {
        if (out == null) return;
        if (now - lastData > GAP_NEW_FILE) { close(); return; }
        try { sysTime(now); out.flush(); } catch (Exception e) { close(); }
    }

    // ---------------- Skriv en sekund ----------------
    public synchronized void add(JSONObject L, long now) {
        try {
            if (out == null) open(now);
            lastData = now;
            sid = (sid + 1) & 0xFF;
            int cal = 200;
            try { cal = Integer.parseInt(L.optString("addr", "200")) & 0xFF; } catch (Exception ignored) { }
            if (cal == 0 || cal >= 252) cal = 200;
            if (!infoSent[cal]) { productInfo(now, cal, "Spruce Hill Calibrator"); infoSent[cal] = true; }

            sysTime(now);
            JSONArray pos = L.optJSONArray("pos");
            JSONObject sog = L.optJSONObject("sog"), cog = L.optJSONObject("cog");
            int gps = src(sog, 1);
            if (pos != null && pos.length() == 2) {
                byte[] d = new byte[8];
                i32(d, 0, Math.round(pos.getDouble(0) * 1e7)); i32(d, 4, Math.round(pos.getDouble(1) * 1e7));
                rec(now, 129025, 2, gps, d);
            }
            if (has(sog)) {
                byte[] d = ff(8); d[0] = (byte) sid; d[1] = (byte) 0xFC;
                if (has(cog)) u16(d, 2, Math.round(Math.toRadians(norm360(cog.getDouble("c"))) * 1e4));
                u16(d, 4, Math.round(sog.getDouble("c") / 1.943844 * 100));
                rec(now, 129026, 2, gps, d);
            }
            if (L.has("var")) {
                byte[] d = ff(8); d[0] = (byte) sid; d[1] = (byte) 0xF0;
                i16(d, 4, Math.round(Math.toRadians(L.getDouble("var")) * 1e4));
                rec(now, 127258, 7, gps, d);
            }
            JSONObject hdg = L.optJSONObject("hdg");
            if (has(hdg)) {
                heading(now, src(hdg, 2), hdg.getDouble("r"));
                heading(now, cal, hdg.getDouble("c"));
            }
            JSONObject stw = L.optJSONObject("stw");
            if (has(stw)) {
                speed(now, src(stw, 3), stw.getDouble("r"));
                speed(now, cal, stw.getDouble("c"));
            }
            JSONObject heel = L.optJSONObject("heel");
            if (has(heel)) {
                byte[] d = ff(8); d[0] = (byte) sid;
                i16(d, 5, Math.round(Math.toRadians(heel.getDouble("c")) * 1e4));
                rec(now, 127257, 3, src(heel, 3), d);
            }
            JSONObject dep = L.optJSONObject("dep");
            if (has(dep)) {
                depth(now, src(dep, 4), dep.getDouble("r"));
                depth(now, cal, dep.getDouble("c"));
            }
            JSONObject awa = L.optJSONObject("awa"), aws = L.optJSONObject("aws");
            if (has(awa) && has(aws)) {
                wind(now, src(awa, 5), aws.getDouble("r"), awa.getDouble("r"), 2);
                wind(now, cal, aws.getDouble("c"), awa.getDouble("c"), 2);
            }
            JSONObject tw = L.optJSONObject("tw");
            if (tw != null && tw.has("d") && tw.has("s")) wind(now, cal, tw.getDouble("s"), tw.getDouble("d"), 0);
            out.flush();
        } catch (Exception e) {
            close();
        }
    }

    private static boolean has(JSONObject v) { return v != null && v.has("c") && v.has("r") && !v.isNull("c"); }
    private static int src(JSONObject v, int def) {
        int s = v != null ? v.optInt("s", 255) : 255;
        return s >= 0 && s < 252 ? s : def;
    }
    private static double norm360(double a) { return ((a % 360) + 360) % 360; }

    private void heading(long now, int s, double deg) throws Exception {
        byte[] d = ff(8); d[0] = (byte) sid;
        u16(d, 1, Math.round(Math.toRadians(norm360(deg)) * 1e4));
        d[7] = (byte) 0xFD;   // referens: magnetisk (som kalibratorn skickar)
        rec(now, 127250, 2, s, d);
    }
    private void speed(long now, int s, double kn) throws Exception {
        byte[] d = ff(8); d[0] = (byte) sid;
        u16(d, 1, Math.round(kn / 1.943844 * 100));
        rec(now, 128259, 2, s, d);
    }
    private void depth(long now, int s, double m) throws Exception {
        byte[] d = ff(8); d[0] = (byte) sid;
        i32(d, 1, Math.round(m * 100)); i16(d, 5, 0);
        rec(now, 128267, 3, s, d);
    }
    private void wind(long now, int s, double kn, double deg, int ref) throws Exception {
        byte[] d = ff(8); d[0] = (byte) sid;
        u16(d, 1, Math.round(kn / 1.943844 * 100));
        u16(d, 3, Math.round(Math.toRadians(norm360(deg)) * 1e4));
        d[5] = (byte) (0xF8 | ref);
        rec(now, 130306, 2, s, d);
    }
    private void sysTime(long now) throws Exception {
        byte[] d = ff(8); d[0] = (byte) sid; d[1] = (byte) 0xF0;
        u16(d, 2, (int) (now / 86400000L));
        i32(d, 4, (now % 86400000L) * 10);
        rec(now, 126992, 3, 0, d);
    }
    private void productInfo(long now, int s, String model) throws Exception {
        byte[] d = new byte[134];
        java.util.Arrays.fill(d, (byte) 0x20);
        u16(d, 0, 2100); u16(d, 2, 1);
        put(d, 4, model); put(d, 36, "kalibrator-app"); put(d, 68, "1"); put(d, 100, "VAGA");
        d[132] = 1; d[133] = 1;
        fast(now, 126996, 6, s, d);
    }
    private static void put(byte[] d, int o, String s) { byte[] b = s.getBytes(); System.arraycopy(b, 0, d, o, Math.min(32, b.length)); }

    // ---------------- YDVR-04 ----------------
    private void open(long now) throws Exception {
        String n = new SimpleDateFormat("yyyy-MM-dd_HHmm", Locale.ROOT).format(new Date(now)) + ".DAT";
        file = new File(dir(ctx), n);
        out = new FileOutputStream(file, true);
        fileStart = now; bytes = 0;
        java.util.Arrays.fill(infoSent, false);
        byte[] h = new byte[14];
        u16(h, 0, (int) (now % 60000)); i32(h, 2, 0xFFFFFFFFL);
        System.arraycopy("YDVR v04".getBytes(), 0, h, 6, 8);
        out.write(h); bytes += h.length;
    }

    private void rec(long now, int pgn, int prio, int sa, byte[] data) throws Exception {
        byte[] h = new byte[6];
        u16(h, 0, (int) (now % 60000));
        long pid = ((long) (prio & 7) << 26) | ((long) ((pgn >> 16) & 1) << 24) | ((long) ((pgn >> 8) & 0xFF) << 16) | ((long) (pgn & 0xFF) << 8) | (sa & 0xFF);
        i32(h, 2, pid);
        out.write(h); out.write(data); bytes += 6 + data.length;
    }

    private void fast(long now, int pgn, int prio, int sa, byte[] payload) throws Exception {
        byte[] d = new byte[payload.length + 2];
        d[0] = 0; d[1] = (byte) payload.length;
        System.arraycopy(payload, 0, d, 2, payload.length);
        rec(now, pgn, prio, sa, d);
    }

    private static byte[] ff(int n) { byte[] b = new byte[n]; java.util.Arrays.fill(b, (byte) 0xFF); return b; }
    private static void u16(byte[] b, int o, long v) { b[o] = (byte) v; b[o + 1] = (byte) (v >> 8); }
    private static void i16(byte[] b, int o, long v) { u16(b, o, v & 0xFFFF); }
    private static void i32(byte[] b, int o, long v) { b[o] = (byte) v; b[o + 1] = (byte) (v >> 8); b[o + 2] = (byte) (v >> 16); b[o + 3] = (byte) (v >> 24); }
}
