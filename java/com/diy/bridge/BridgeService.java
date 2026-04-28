package com.diy.bridge;
import android.app.Service;
import android.content.Intent;
import android.os.IBinder;

public class BridgeService extends Service {
    static { System.loadLibrary("bridge"); }
    public native void startBridge();

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        new Thread(() -> startBridge()).start();
        return START_STICKY;
    }

    @Override public IBinder onBind(Intent intent) { return null; }
}