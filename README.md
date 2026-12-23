<div align="center">

# ◢ FF AIM ULTRA ◣
### `v10.0 // FULL POWER — ESP + SNAP AIM ENGINE`

![Android](https://img.shields.io/badge/Android-8.0%2B-00FF88?style=for-the-badge&logo=android&logoColor=black)
![Build](https://img.shields.io/badge/Build-GitHub%20Actions-00E5FF?style=for-the-badge&logo=github&logoColor=black)
![Status](https://img.shields.io/badge/Status-ACTIVE-00FF88?style=for-the-badge)
![License](https://img.shields.io/badge/License-Private-FF3366?style=for-the-badge)

**Hacker-style floating ESP + screen-based head detector + snap aim assist for Free Fire.**
**No root. No memory read. Touch-through overlay. Auto-built APK via GitHub Actions.**

</div>

---

## ⚡ Features

| Module | Description |
|--------|-------------|
| 🎯 **Multi-Pass Head Detector** | Skin + bright helmet + dark silhouette + contrast pass — high enemy catch rate |
| ⚡ **Snap Aim Mode** | Fast camera rotate toward nearest head (45px/tick, 40ms loop) |
| 🎚 **Smooth Aim Mode** | Slower, human-like tracking curve |
| 🔥 **Auto Fire on Lock** | Taps fire button when crosshair locks a head (optional) |
| 📡 **Mini Radar** | Bottom-right radar with live enemy dots |
| 🎯 **Target Lock Bracket** | Red corner bracket on nearest detected head |
| 💚 **Laser Snaplines** | Cyan laser from bottom-center to every detected head |
| 📦 **Head Box + HS Label** | Bounding box, corner ticks, `HS` tag, distance in meters |
| 🔴 **FOV Ring** | Toggleable scan range circle + crosshair |
| 🖥 **Live HUD** | FPS counter, target count, range, sensitivity, mode |
| 🌊 **Animated Scanline** | Matrix-style sweep effect |
| 🕹 **Draggable Pill Panel** | `▣ AIM ● LIVE` — tap to pause / resume |
| 🖤 **Hacker Theme** | Monospace neon UI, terminal boot log, animated title |
| 🎨 **Custom App Icon** | Adaptive neon crosshair vector |
| 🚀 **Auto Release** | Every push → GitHub Release + APK artifact |

---

## 📦 Download

APK goes to **Releases** on every push:

1. Open repo → **Releases** tab
2. Pick latest `FF Aim Ultra v6.0.x — FULL POWER`
3. Download `FF-Aim-Ultra-v6-FULL-POWER.apk`

Or from Actions: **Actions → Build and Release APK → Artifacts → ff-aim-ultra-v6**

---

## 🛠 Installation (Android)

### Step 1 — Install APK
- Enable **Install from unknown sources**
- Open `FF-Aim-Ultra-v6-FULL-POWER.apk` → Install

### Step 2 — Enable Aim Engine
- Open app → tap **▶ ENABLE AIM ENGINE**
- Settings → Accessibility → Installed apps → **FF Aim Ultra** → **ON**

### Step 3 — Grant Screen Capture
- Return to app → tap **▶ GRANT SCREEN ACCESS**
- System popup → **Start now**

### Step 4 — Configure
| Slider | Default | Meaning |
|--------|---------|---------|
| `Detection Range` | 140 | How far from center the detector scans |
| `Smooth` | 3 | Aim drag smoothing (1 = fastest, 10 = slowest) |
| `Sensitivity` | 55 | Detection sensitivity + aim strength |

**Toggles:**
- `ESP OVERLAY` — master switch for overlay
- `AUTO AIM ASSIST` — drag camera toward head
- `SNAP AIM (FAST)` — aggressive fast rotate
- `AUTO FIRE ON LOCK` — tap fire button when locked
- `FOV RING` — show scan circle

### Step 5 — Deploy
- Tap **▶ DEPLOY FULL POWER**
- Launch Free Fire → enter match
- Overlay starts automatically

---

## 🎮 In-Game Controls

| Element | Action |
|---------|--------|
| `▣ AIM ● LIVE` pill | Drag anywhere, tap to pause/resume |
| FOV ring | Shows active scan zone |
| Red box + `HS` | Detected enemy head |
| Red lock bracket | Nearest target — aim will snap here |
| Cyan laser | Line from bottom-center to target |
| Radar (bottom-right) | Enemy positions around center |

---

## ⚙️ How It Works
