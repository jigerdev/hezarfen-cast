#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Hezarfen Cast - Clean Uninstaller

set -euo pipefail

echo "[hezarfen-cast] Stopping and disabling user services..."
for svc in hezarfen-deepin-dock.service hezarfen-tray.service hezarfen-daemon.service; do
  systemctl --user disable --now "$svc" 2>/dev/null || true
  rm -f "${HOME}/.config/systemd/user/${svc}"
done
systemctl --user daemon-reload 2>/dev/null || true

echo "[hezarfen-cast] Removing installed files..."
rm -rf "${HOME}/.local/share/hezarfen-cast"
rm -f "${HOME}/.local/bin/hezarfen-cast"
rm -f "${HOME}/.local/share/applications/hezarfen-cast.desktop"
rm -f "${HOME}/.local/share/dbus-1/services/org.hezarfen.Cast1.service"
rm -f "${HOME}/.local/share/icons/hicolor/scalable/apps/hezarfen-cast.svg"
rm -f "${HOME}/.local/share/icons/hicolor/scalable/apps/hezarfen-cast-tray.svg"
rm -f "${HOME}/.local/share/icons/hicolor/scalable/apps/hezarfen-cast-tray-active.svg"

gtk-update-icon-cache -f -t "${HOME}/.local/share/icons/hicolor" 2>/dev/null || true
update-desktop-database "${HOME}/.local/share/applications" 2>/dev/null || true

echo "[hezarfen-cast] Uninstalled cleanly. (TV pairing keys in ~/.config/hezarfen-cast were preserved; delete manually if desired.)"
