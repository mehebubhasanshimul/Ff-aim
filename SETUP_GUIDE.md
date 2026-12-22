# FF Aim Panel — Setup Guide (বাংলা + English)

## ধাপ ১ — GitHub থেকে zip নামাও

1. Repo → **Actions** → latest `Build FF Aim Panel` run
2. নিচে **Artifacts** → `ff-aim-panel` → download
3. `ff-aim-panel.zip` extract করো `C:\FFAim\` এ

ফোল্ডারে: `ff_aim.exe`, `ff_aim.ini`, `README.md`, `SETUP_GUIDE.md`

## ধাপ ২ — Emulator সেটআপ

1. **BlueStacks 5** বা **LDPlayer 9** ইনস্টল করো
2. Graphics → Renderer = **DirectX**
3. Display → Resolution = **1920x1080**
4. Free Fire ইনস্টল + লগইন

## ধাপ ৩ — চালাও

1. Emulator চালু, Free Fire লঞ্চ
2. `ff_aim.exe` এ **Right Click → Run as administrator**
3. Startup এ অটো-স্ক্যানার offsets খুঁজবে
4. সফল হলে `ff_aim.ini` এ offsets সেভ হবে
5. ব্যর্থ হলে ম্যানুয়ালি বসাও (নিচে দেখো)

## ধাপ ৪ — Offsets ম্যানুয়ালি (শুধু auto-scan fail হলে)

Cheat Engine + ReClass দিয়ে dump করো:

1. CE → Open Process → emulator
2. Health value scan → entity struct → pointer chain module base পর্যন্ত
3. View matrix = 16 consecutive float, last row `0 0 0 1`
4. `ff_aim.ini` এ বসাও:
