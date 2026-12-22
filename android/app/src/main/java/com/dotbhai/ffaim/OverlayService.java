package com.dotbhai.ffaim;

import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.os.IBinder;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.TextView;

public class OverlayService extends Service {

    private WindowManager wm;
    private View overlayView;
    private int fov = 120;
    private int smooth = 4;
    private boolean headshot = true;

    @Override
    public void onCreate() {
        super.onCreate();
        wm = (WindowManager) getSystemService(WINDOW_SERVICE);
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent != null) {
            fov = intent.getIntExtra("fov", 120);
            smooth = intent.getIntExtra("smooth", 4);
            headshot = intent.getBooleanExtra("headshot", true);
        }
        if (overlayView == null) showOverlay();
        return START_STICKY;
    }

    private void showOverlay() {
        FrameLayout root = new FrameLayout(this);

        // FOV circle view
        View circle = new View(this) {
            @Override
            protected void onDraw(Canvas canvas) {
                super.onDraw(canvas);
                Paint p = new Paint();
                p.setColor(Color.GREEN);
                p.setStyle(Paint.Style.STROKE);
                p.setStrokeWidth(4f);
                canvas.drawCircle(canvas.getWidth() / 2f, canvas.getHeight() / 2f, fov, p);
                canvas.drawLine(canvas.getWidth()/2f - 30, canvas.getHeight()/2f,
                                canvas.getWidth()/2f + 30, canvas.getHeight()/2f, p);
                canvas.drawLine(canvas.getWidth()/2f, canvas.getHeight()/2f - 30,
                                canvas.getWidth()/2f, canvas.getHeight()/2f + 30, p);
            }
        };

        TextView panel = new TextView(this);
        panel.setText("FF Aim | FOV:" + fov + " SM:" + smooth + " HS:" + (headshot ? 1 : 0));
        panel.setTextColor(Color.GREEN);
        panel.setBackgroundColor(Color.argb(120, 0, 0, 0));
        panel.setPadding(20, 10, 20, 10);

        root.addView(circle, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT));

        FrameLayout.LayoutParams panelParams = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT);
        panelParams.gravity = Gravity.TOP | Gravity.START;
        panelParams.setMargins(40, 100, 0, 0);
        root.addView(panel, panelParams);

        int type = WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY;
        WindowManager.LayoutParams lp = new WindowManager.LayoutParams(
                WindowManager.LayoutParams.MATCH_PARENT,
                WindowManager.LayoutParams.MATCH_PARENT,
                type,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE |
                WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE |
                WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
                PixelFormat.TRANSLUCENT);

        wm.addView(root, lp);
        overlayView = root;

        // Drag panel support
        panel.setOnTouchListener(new View.OnTouchListener() {
            float dx, dy;
            @Override
            public boolean onTouch(View v, MotionEvent event) {
                switch (event.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        dx = event.getRawX() - panelParams.x;
                        dy = event.getRawY() - panelParams.y;
                        return true;
                    case MotionEvent.ACTION_MOVE:
                        panelParams.x = (int) (event.getRawX() - dx);
                        panelParams.y = (int) (event.getRawY() - dy);
                        wm.updateViewLayout(root, lp);
                        return true;
                }
                return false;
            }
        });
    }

    @Override
    public void onDestroy() {
        if (overlayView != null) {
            wm.removeView(overlayView);
            overlayView = null;
        }
        super.onDestroy();
    }

    @Override
    public IBinder onBind(Intent intent) { return null; }
}
