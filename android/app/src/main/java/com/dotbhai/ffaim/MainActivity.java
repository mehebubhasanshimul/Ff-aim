package com.dotbhai.ffaim;

import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.widget.Button;
import android.widget.SeekBar;
import android.widget.Switch;
import android.widget.TextView;
import android.widget.Toast;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        Switch swOverlay = findViewById(R.id.switchOverlay);
        Switch swHeadshot = findViewById(R.id.switchHeadshot);
        SeekBar seekFov = findViewById(R.id.seekFov);
        SeekBar seekSmooth = findViewById(R.id.seekSmooth);
        TextView tvFov = findViewById(R.id.tvFov);
        TextView tvSmooth = findViewById(R.id.tvSmooth);
        Button btnSave = findViewById(R.id.btnSave);

        seekFov.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar sb, int p, boolean fromUser) {
                tvFov.setText("FOV Radius (" + p + ")");
            }
            public void onStartTrackingTouch(SeekBar sb) {}
            public void onStopTrackingTouch(SeekBar sb) {}
        });

        seekSmooth.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar sb, int p, boolean fromUser) {
                tvSmooth.setText("Aim Smooth (" + (p == 0 ? 1 : p) + ")");
            }
            public void onStartTrackingTouch(SeekBar sb) {}
            public void onStopTrackingTouch(SeekBar sb) {}
        });

        btnSave.setOnClickListener(v -> {
            if (swOverlay.isChecked()) {
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M && !Settings.canDrawOverlays(this)) {
                    Intent intent = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                            Uri.parse("package:" + getPackageName()));
                    startActivity(intent);
                    Toast.makeText(this, "Grant overlay permission and come back", Toast.LENGTH_LONG).show();
                } else {
                    Intent svc = new Intent(this, OverlayService.class);
                    svc.putExtra("fov", seekFov.getProgress());
                    svc.putExtra("smooth", Math.max(1, seekSmooth.getProgress()));
                    svc.putExtra("headshot", swHeadshot.isChecked());
                    startService(svc);
                    finish();
                }
            } else {
                stopService(new Intent(this, OverlayService.class));
                Toast.makeText(this, "Panel stopped", Toast.LENGTH_SHORT).show();
            }
        });
    }
}
