package com.diy.bridge;
import android.app.Activity;
import android.os.Bundle;
import android.content.Intent;
import android.widget.Toast;

public class MainActivity extends Activity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        
        // Start Service manually on tap
        startForegroundService(new Intent(this, BridgeService.class));
        
        Toast.makeText(this, "Bridge Initialized", Toast.LENGTH_SHORT).show();
        
        // Close UI immediately
        finish();
    }
}