#!/usr/bin/env bash
set -e

PKG_NAME="bring_my_caps_back"
PKG_VER="1.0.0"

if [[ $EUID -ne 0 ]]; then
   echo "Veuillez exécuter ce script avec sudo : sudo ./uninstall.sh"
   exit 1
fi

echo "Désinstallation de ${PKG_NAME}..."
modprobe -r "${PKG_NAME}" || true
rm -f "/etc/modules-load.d/${PKG_NAME}.conf"
dkms remove -m "${PKG_NAME}" -v "${PKG_VER}" --all || true
rm -rf "/usr/src/${PKG_NAME}-${PKG_VER}"

echo "Désinstallation terminée."

