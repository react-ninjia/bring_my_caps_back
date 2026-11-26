#!/usr/bin/env bash
set -e

PKG_NAME="bring_my_caps_back"
PKG_VER="1.0.0"
SRC_DIR="/usr/src/${PKG_NAME}-${PKG_VER}"

if [[ $EUID -ne 0 ]]; then
   echo "Veuillez exécuter ce script avec sudo : sudo ./install.sh"
   exit 1
fi

echo "Installation de ${PKG_NAME} v${PKG_VER} via DKMS..."
mkdir -p "${SRC_DIR}"
cp bring_my_caps_back.c Makefile dkms.conf "${SRC_DIR}/"

dkms add -m "${PKG_NAME}" -v "${PKG_VER}" || true
dkms build -m "${PKG_NAME}" -v "${PKG_VER}"
dkms install -m "${PKG_NAME}" -v "${PKG_VER}"

echo "${PKG_NAME}" > "/etc/modules-load.d/${PKG_NAME}.conf"
modprobe "${PKG_NAME}"

echo "Installation terminée avec succès !"

