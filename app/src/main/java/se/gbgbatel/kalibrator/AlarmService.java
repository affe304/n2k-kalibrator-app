package se.gbgbatel.kalibrator;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ServiceInfo;
import android.media.AudioAttributes;
import android.media.RingtoneManager;
import android.net.wifi.WifiManager;
import android.os.Build;
import android.os.IBinder;
import android.os.PowerManager;

import org.json.JSONObject;

/**
 * Bevakar kalibratorns larm (grunt, hård vind) även när skärmen är släckt eller appen ligger i bakgrunden.
 * Larmar med alarmljud när appen inte syns; när appen syns piper sidan själv.
 */
public class AlarmService extends Service {
    private static final String CH_RUN = "run", CH_ALARM = "alarm2";
    private static final int ID_RUN = 1, ID_ALARM = 2, ID_LOST = 3;

    private volatile boolean running = false;
    private volatile String base;
    private PowerManager.WakeLock wl;
    private WifiManager.WifiLock wfl;

    @Override public IBinder onBind(Intent i) { return null; }

    @Override
    public void onCreate() {
        super.onCreate();
        NotificationManager nm = getSystemService(NotificationManager.class);
        nm.createNotificationChannel(new NotificationChannel(CH_RUN, "Bevakning", NotificationManager.IMPORTANCE_LOW));
        NotificationChannel a = new NotificationChannel(CH_ALARM, "Larm", NotificationManager.IMPORTANCE_HIGH);
        a.setSound(RingtoneManager.getDefaultUri(RingtoneManager.TYPE_ALARM),
                new AudioAttributes.Builder().setUsage(AudioAttributes.USAGE_ALARM)
                        .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build());
        a.enableVibration(true);
        a.setVibrationPattern(new long[]{0, 600, 300, 600, 300, 600});
        nm.createNotificationChannel(a);
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent != null && intent.getStringExtra("base") != null) base = intent.getStringExtra("base");
        if (base == null) base = getSharedPreferences("app", MODE_PRIVATE).getString("base", null);
        Notification n = note(CH_RUN, "Bevakar larm", "Grunt- och vindlarm från kalibratorn", false);
        if (Build.VERSION.SDK_INT >= 34) startForeground(ID_RUN, n, ServiceInfo.FOREGROUND_SERVICE_TYPE_SPECIAL_USE);
        else startForeground(ID_RUN, n);
        if (!running) {
            running = true;
            PowerManager pm = (PowerManager) getSystemService(Context.POWER_SERVICE);
            wl = pm.newWakeLock(PowerManager.PARTIAL_WAKE_LOCK, "kalibrator:larm");
            wl.acquire();
            WifiManager wm = (WifiManager) getApplicationContext().getSystemService(Context.WIFI_SERVICE);
            wfl = wm.createWifiLock(Build.VERSION.SDK_INT >= 29 ? WifiManager.WIFI_MODE_FULL_LOW_LATENCY : WifiManager.WIFI_MODE_FULL_HIGH_PERF, "kalibrator:wifi");
            wfl.acquire();
            new Thread(this::loop).start();
        }
        return START_STICKY;
    }

    @Override
    public void onDestroy() {
        running = false;
        try { if (wl != null && wl.isHeld()) wl.release(); } catch (Exception ignored) { }
        try { if (wfl != null && wfl.isHeld()) wfl.release(); } catch (Exception ignored) { }
        getSystemService(NotificationManager.class).cancel(ID_ALARM);
        Recorder.get(this).close();
        super.onDestroy();
    }

    private void loop() {
        Net net = Net.get(this);
        long lastOk = System.currentTimeMillis(), lastAlarm = 0;
        boolean lostShown = false;
        NotificationManager nm = getSystemService(NotificationManager.class);
        while (running) {
            String b = base;
            if (b != null) {
                Net.Resp r = Net.http(net.wifi, "GET", b + "/api/live", null, null, 2000);
                if (r.code == 200) {
                    lastOk = System.currentTimeMillis();
                    if (lostShown) { nm.cancel(ID_LOST); lostShown = false; }
                    try {
                        JSONObject o = new JSONObject(r.text());
                        long tnow = System.currentTimeMillis();
                        Recorder rec = Recorder.get(this);
                        if (rec.wanted(tnow) && !o.optString("fw").equals("demo")) rec.add(o, tnow); else rec.close();
                        JSONObject al = alarmOn() ? o.optJSONObject("alarm") : null;
                        StringBuilder msg = new StringBuilder();
                        if (al != null && al.optBoolean("depOn")) {
                            JSONObject d = o.optJSONObject("dep");
                            msg.append("GRUNT ").append(d != null ? String.format(java.util.Locale.ROOT, "%.1f m", d.optDouble("c")) : "");
                        }
                        if (al != null && al.optBoolean("twsOn")) {
                            JSONObject t = o.optJSONObject("tw");
                            if (msg.length() > 0) msg.append(" · ");
                            msg.append("HÅRD VIND ").append(t != null ? String.format(java.util.Locale.ROOT, "%.1f kn", t.optDouble("sS")) : "");
                        }
                        long now = System.currentTimeMillis();
                        if (msg.length() > 0) {
                            if (!MainActivity.visible && now - lastAlarm > 20000) {
                                nm.notify(ID_ALARM, note(CH_ALARM, msg.toString(), "Kalibratorn larmar", true));
                                lastAlarm = now;
                            }
                        } else if (lastAlarm != 0) {
                            nm.cancel(ID_ALARM);
                            lastAlarm = 0;
                        }
                    } catch (Exception ignored) { }
                } else {
                    Recorder.get(this).tick(System.currentTimeMillis());
                }
                if (r.code != 200 && alarmOn() && !lostShown && System.currentTimeMillis() - lastOk > 60000 && !MainActivity.visible) {
                    nm.notify(ID_LOST, note(CH_RUN, "Ingen kontakt med kalibratorn", "Larmen bevakas inte just nu", false));
                    lostShown = true;
                }
            }
            updateNote();
            if (!alarmOn() && !Recorder.get(this).needsService()) { Recorder.get(this).close(); stopSelf(); running = false; break; }
            try { Thread.sleep(1000); } catch (InterruptedException ignored) { }
        }
    }

    private boolean alarmOn() { return getSharedPreferences("app", MODE_PRIVATE).getBoolean("alarm", true); }

    private String lastNote = "";
    private void updateNote() {
        boolean recActive = !Recorder.get(this).currentName().isEmpty();
        String t = recActive ? "Loggar turen" : alarmOn() ? "Bevakar larm" : "Väntar på loggning";
        String x = (alarmOn() ? "Grunt- och vindlarm" : "Larm avstängda") + (recActive ? " · " + Recorder.get(this).currentName() : "");
        if (!(t + x).equals(lastNote)) { lastNote = t + x; getSystemService(NotificationManager.class).notify(ID_RUN, note(CH_RUN, t, x, false)); }
    }

    private Notification note(String ch, String title, String text, boolean alarm) {
        Intent open = new Intent(this, MainActivity.class).addFlags(Intent.FLAG_ACTIVITY_SINGLE_TOP);
        PendingIntent pi = PendingIntent.getActivity(this, 0, open, PendingIntent.FLAG_IMMUTABLE | PendingIntent.FLAG_UPDATE_CURRENT);
        Notification.Builder b = new Notification.Builder(this, ch)
                .setSmallIcon(R.drawable.ic_launcher)
                .setContentTitle(title)
                .setContentText(text)
                .setContentIntent(pi)
                .setOngoing(!alarm);
        if (alarm) b.setCategory(Notification.CATEGORY_ALARM).setAutoCancel(true);
        return b.build();
    }
}
