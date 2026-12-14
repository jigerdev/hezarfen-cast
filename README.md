<p align="center">
  <img src="assets/hezarfen-cast.svg" alt="Hezarfen Cast Logo" width="88" height="88" />
</p>

<h1 align="center">Hezarfen Cast</h1>

<p align="center">
  <strong>Ultra-low-latency Linux screen mirroring to Smart TVs &amp; browsers via GPU WebRTC (H.264 VA-API + Opus audio)</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/License-GPLv3-blue.svg" alt="GPLv3 License" />
  <img src="https://img.shields.io/badge/Platform-Linux%20(X11)-orange.svg" alt="Linux Platform" />
  <img src="https://img.shields.io/badge/Transport-WebRTC%20GPU%20H.264%20%2B%20Opus-2ecc71.svg" alt="WebRTC GPU H.264" />
  <img src="https://img.shields.io/badge/Resolution-1080p60-0081ff.svg" alt="1080p60" />
</p>

<p align="center">
  <em>Named after <strong>Hezarfen Ahmed Çelebi</strong>, the 17th-century Ottoman polymath famed for his flight across the Bosphorus — letting your Linux desktop soar wirelessly to any screen in the room.</em>
</p>

---

## Live Preview

<p align="center">
  <img src="docs/screenshots/hero-control-demo.webp" alt="Hezarfen Cast Interactive Control Window, Smart TV WebRTC Casting & Live System Tray Demo" width="880" />
</p>

### Selectable System Tray Icons (`16×16` Native Alignment)

Choose between **4 built-in `16×16` tray icon presets** (saved to `~/.config/hezarfen-cast/settings.json` and shared across both the Universal Linux Tray and the Deepin 25 Dock plugin):

<p align="center">
  <img src="docs/screenshots/tray-icons-demo.webp" alt="Hezarfen Cast Selectable System Tray Icons Animated Showcase" width="880" />
</p>

| Style ID | Preview Name | Description |
| :--- | :--- | :--- |
| `hezarfen` *(Default)* | **Hezarfen Badge** | Signature Ottoman sapphire-blue gradient badge (turns emerald green while casting) |
| `minimal` | **Minimal Monochrome** | Clean monochrome outline screen + cast arcs (turns blue while casting) |
| `wing` | **Hezarfen Wing** | Stylized aerodynamic wing / wireless broadcast arcs |
| `classic` | **Classic Monitor** | Minimalist desktop display silhouette |

Switch styles anytime via:
- **Control Window:** `Tray Icon` dropdown (live preview)
- **System Tray:** Right-click tray icon → **Tray Icon Style**
- **Deepin 25 Dock:** Right-click tray icon → **Switch Tray Icon**
- **CLI / Autostart:** `hezarfen-cast --icon-style <hezarfen|minimal|wing|classic>`

---

## Why Hezarfen Cast?

Linux has long lacked a fast, reliable, AirPlay-class screen mirroring experience across mixed Smart TVs. Most tools either rely on high-latency HTTP buffering (2–6 seconds lag), blurry CPU MJPEG frames, or only work on one desktop environment.

**Hezarfen Cast** solves this with a modern real-time streaming stack:

- **Real-Time WebRTC (`~40–60 ms` latency):** Hardware-encoded H.264 video (`vah264enc` on AMD/Intel VA-API, `nvh264enc` on NVIDIA, or zero-latency `x264enc` fallback) + synchronized **48 kHz stereo Opus audio** over UDP/SRTP.
- **Built-in Packet Loss Recovery:** Enables WebRTC **NACK retransmission**, tight CPB bitrate pacing (eliminating Wi-Fi microbursts), and instant **PLI keyframe recovery** — tested live at **1080p @ 60 FPS** on Android TV / Xiaomi Mi Box hardware decoders with zero freezes.
- **3-Tier Automatic Receiver Cascade:** Seamlessly falls back from **WebRTC GPU H.264** → **MSE fMP4 over WebSocket** → **Aspect-Ratio-Safe JPEG** for older TV browsers.
- **True Aspect-Ratio Preservation:** Correctly letterboxes/pillarboxes `16:10` laptop displays (`1920×1200`), ultrawide monitors, vertical/portrait displays (`1440×2560`), and individual application windows without stretching.
- **Live Display, Quality & Audio Switching:** Switch monitors, pick an application window, toggle audio, or change `1080p60` / `1080p30` / `720p60` live while casting (~1 second seamless reconnect).
- **Works on Every Linux Desktop:** Includes a lightweight universal GTK3 System Tray + `.desktop` launcher you can pin anywhere, plus an optional native **Deepin 25 Dock & Quick Panel** C++ plugin.

---

## How It Compares

| Feature / Experience | Hezarfen Cast (Linux) | Closed-Ecosystem Desktop Cast | Proprietary PC Wireless Display | Legacy Linux Cast Tools |
| :--- | :--- | :--- | :--- | :--- |
| **Mixed-Brand Smart TV Support** | **LG webOS, Android TV / Google TV, Samsung Tizen, DLNA, Miracast & browsers** | Vendor-locked receiver hardware | Miracast-only receiver & compatible Wi-Fi chipset | Single-protocol only |
| **Zero-App Browser Receiver** *(Phones, Tablets, Any TV)* | **Built-in (`WebRTC → MSE fMP4 → JPEG`)** | Requires licensed receiver / app | No browser mode | High-lag MJPEG or none |
| **Real-Time Low-Latency Transport** | **GPU H.264 WebRTC (VA-API / NVENC / x264) + 48 kHz Opus (UDP/SRTP, NACK & PLI)** | Proprietary hardware stream (ecosystem-locked) | Wi-Fi Direct H.264 (driver & interference sensitive) | 2–6 s HTTP buffering or blurry CPU MJPEG |
| **Automatic Fallback Cascade** | **3-tier automatic (`WebRTC → MSE fMP4 → JPEG`)** | All-or-nothing | Fails if P2P handshake fails | Manual setup |
| **Non-16:9 Aspect Ratio & Window Mirroring** | **True letterbox/pillarbox (`16:10`, ultrawide, portrait, single window) + live switching** | Fixed to ecosystem scaling | Often stretches or resets display resolution | Frequent cropping / stretching |
| **Privacy, Telemetry & Security** | **Per-session token (`?k=...`), idle-locked capture, zero telemetry, auditable GPLv3 source** | Closed-source proprietary stack | Closed-source proprietary stack | Often unauthenticated LAN streams |
| **Packaging & Cost** | **Free & Open Source (GPLv3) — `.deb`, `.rpm`, `.tar.gz` & OCI container** | Proprietary hardware lock-in | Commercial OS license | Unmaintained scripts |

*Comparison evaluates architectural capabilities across common proprietary desktop casting ecosystems and open-source alternatives.*

---

## Supported TVs & Receivers

| Target Device / Platform | Primary Protocol | Transport & Audio | Notes |
| :--- | :--- | :--- | :--- |
| **LG webOS Smart TVs** | SSAP (`:3001` / `:3000`) + Borderless PWA (`tinybrowser`) | **WebRTC GPU H.264 + Opus** (~40 ms) | Auto-discovered via mDNS/SSDP; one-time on-TV pairing prompt. |
| **Android TV / Google TV / Mi Box / Chromecast** | Google Cast (`:8009`) + DashCast (`CastReceiverManager`) | **WebRTC GPU H.264 + Opus** (~50 ms) | Falls back cleanly to monotonic-DTS `LIVE` VA-API fMP4 if offline. |
| **Any Smart TV, Phone, Tablet, or PC** | Universal Web Receiver (`http://<LAN_IP>:8989`) | **WebRTC → MSE fMP4 → JPEG** | Zero client app required — just open the URL in any modern browser. |
| **Miracast TVs & Projectors** | Wi-Fi Direct P2P (`WfdIEs` verified) | NetworkManager P2P + NetworkDisplays | Automatically filters out Wi-Fi Direct printers (Epson/HP/Canon). |
| **Samsung Tizen Smart TVs** | SmartView WebSocket (`:8002` / `:8001`) + DLNA | WebRTC / MPEG-TS VA-API H.264 + AAC | Auto-discovered on LAN. |
| **Universal DLNA / UPnP TVs** | UPnP AVTransport SOAP | Live MPEG-TS (VA-API H.264 + AAC) | Works on Sony, Philips, TCL, Vestel, and legacy Smart TVs. |
| **AirPlay Receivers** | AirPlay (`:7000`) | Live VA-API HLS (`.m3u8`) | For AirPlay 1 / unencrypted HLS receivers. |

---

## Quick Installation (Any Linux Distro)

`install.sh` automatically detects your package manager (`apt`, `dnf`, `pacman`, `zypper`), installs GStreamer WebRTC & FFmpeg runtime dependencies, sets up the user systemd services, installs the scalable app/tray icons, and creates a standard desktop entry.

```bash
git clone https://github.com/jigerdev/hezarfen-cast.git
cd hezarfen-cast
./install.sh
```

### Pre-built Packages (Releases & GitHub Packages)

Download ready-to-install `.deb`, `.rpm`, and `.tar.gz` bundles from [**GitHub Releases**](https://github.com/jigerdev/hezarfen-cast/releases) or pull the container image from **GitHub Packages**:

```bash
# Debian / Ubuntu / Deepin (.deb)
sudo apt install ./hezarfen-cast_*_all.deb

# Fedora / RHEL / openSUSE (.rpm)
sudo dnf install ./hezarfen-cast-*.noarch.rpm

# Container image (GHCR)
docker pull ghcr.io/jigerdev/hezarfen-cast:latest
```

### Optional: Native Deepin 25 Dock & Quick Panel Plugin

If you run **Deepin 25 (DDE)** and want the native `16×16` Dock tray icon and Control Center quick tile in addition to the daemon:

```bash
./install.sh --deepin-dock
```

### Installer Flags

| Flag | Effect |
| :--- | :--- |
| `--skip-deps` | Skip system package installation (use if dependencies are already installed) |
| `--deepin-dock` | Build and enable the native Deepin 25 C++ Dock plugin |
| `--no-start` | Install files & units without starting systemd services immediately |

### Uninstall

```bash
./uninstall.sh
```

---

## Pinning the Icon Anywhere on Your Desktop

After `./install.sh`, Hezarfen Cast installs:
- **CLI Launcher:** `~/.local/bin/hezarfen-cast`
- **Desktop Entry:** `~/.local/share/applications/hezarfen-cast.desktop`
- **Scalable SVG Icons:** `~/.local/share/icons/hicolor/scalable/apps/hezarfen-cast*.svg`

You can place the icon wherever you prefer:

- **System Tray (Automatic):** Runs automatically on login via `hezarfen-tray.service` (`AyatanaAppIndicator3` → `AppIndicator3` → `Gtk.StatusIcon`).
  - *GNOME users:* Enable the **AppIndicator and KStatusNotifierItem Support** extension to show tray icons in the top bar, or simply pin **Hezarfen Cast** to the GNOME Dash!
- **GNOME Dash / Ubuntu Dock / KDE Plasma Panel / XFCE Panel / Cinnamon / Plank:** Open your application menu, search **Hezarfen Cast**, right-click → **Pin to Dash / Add to Panel / Add to Favorites**.
- **Keyboard Shortcut / Window Managers (i3, Sway, Hyprland, Polybar, Waybar):** Bind any hotkey or status-bar click module to:
  ```bash
  hezarfen-cast --window
  ```

---

## How to Use

1. **Click the Hezarfen Cast tray icon** (or launch **Hezarfen Cast** from your app menu / pinned dock icon).
2. **Select Display or Window:** Pick your primary display, external monitor, all monitors combined, or any open application window.
3. **Choose Quality & Engine:** Defaults to `1080p 60 FPS` and `Auto (Best Engine)` with **Stream System Audio to TV** enabled.
4. **Click any discovered TV or Receiver** — casting starts automatically.
   - To mirror to a phone, tablet, laptop, or unlisted Smart TV, open **`http://<YOUR_LAN_IP>:8989`** in its browser (URL shown under **Advanced Options** with a one-click **Copy** button).
5. **Click the active TV card (or Stop)** to end mirroring cleanly.

---

## Architecture

```mermaid
flowchart LR
  X11["Linux Desktop (X11 + PipeWire/PulseAudio)"] --> GST["GStreamer GPU Pipeline (vah264enc / nvh264enc / x264enc + Opus)"]
  X11 --> FF["FFmpeg VA-API Pipeline (H.264 + AAC)"]
  GST -->|"WebRTC UDP/SRTP + NACK (~40ms)"| WR["web_receiver.html (LG webOS / Android TV / Browsers)"]
  FF -->|"MSE fMP4 (/ws-fmp4) Fallback"| WR
  FF -->|"LIVE fMP4 / MPEG-TS / HLS"| TV["Chromecast Fallback / DLNA / AirPlay"]
  DBUS["D-Bus Service (org.hezarfen.Cast1)"] --- TRAY["Universal GTK3 Tray / Deepin Dock Plugin"]
```

### Hardware GPU Auto-Detection

Hezarfen Cast automatically selects the best H.264 encoder available on your machine:

1. **AMD Radeon / Intel Integrated & Arc GPUs:** GStreamer `vah264enc` (modern VA-API) + FFmpeg `h264_vaapi`
2. **NVIDIA GPUs:** GStreamer `nvh264enc` (if GStreamer NVCodec plugin is installed)
3. **Any Other Hardware / VMs:** Automatic `x264enc` (`ultrafast` + `zerolatency`) CPU fallback

---

## Requirements & Notes

- **Display Server:** Currently captures via **X11** (`ximagesrc` / `x11grab`). On GNOME/KDE Wayland sessions, run under an Xorg session or stay tuned for upcoming PipeWire XDG ScreenCast Portal support.
- **Audio:** Works seamlessly with **PipeWire** (`pipewire-pulse`) and **PulseAudio**.
- **Firewall:** Ensure your firewall allows incoming LAN connections on TCP port **`8989`** (HTTP/WebSocket signaling; customizable via `HEZARFEN_PORT`) and local ephemeral **UDP** ports for WebRTC LAN ICE media.
  ```bash
  # Example (UFW - restrict to your local subnet):
  sudo ufw allow from 192.168.0.0/16 to any port 8989 proto tcp
  ```
- **Security:** Streams and signaling endpoints are protected by a per-session cryptographic token (`?k=...`) generated on `StartCast` and invalidated immediately on `StopCast`. While idle, all capture endpoints return `410`/`403` and refuse connections.
- **TV Browser Audio Autoplay:** Some Smart TV browsers block unmuted video autoplay until a remote button is pressed. Hezarfen Cast starts video immediately and displays a **"Press OK / Click for Audio"** pill if needed.

---

## Troubleshooting

Check live daemon logs anytime:

```bash
journalctl --user -u hezarfen-daemon.service -f
```

- **TV not appearing in list:** Click **Scan**, verify both devices are on the same LAN/VLAN, and confirm Avahi (`avahi-daemon`) is running. You can also enter the TV's IP manually under **Advanced Options**.
- **High latency or stutter on weak 2.4 GHz Wi-Fi:** Switch Quality from `1080p 60 FPS` to **`1080p 30 FPS`** or **`720p 60 FPS`** directly in the control window.
- **Custom port:** Set `Environment=HEZARFEN_PORT=9090` in `~/.config/systemd/user/hezarfen-daemon.service` and restart the service.

---

## Contributing & License

Contributions, bug reports, and pull requests (especially Wayland `pipewiresrc` portal capture and additional Smart TV engines) are warmly welcome!

This project is free software licensed under the **GNU General Public License v3.0 (GPL-3.0)** — see [LICENSE](LICENSE) for details.
