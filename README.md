# bring_my_caps_back

Pilote du noyau Linux (DKMS) permettant de restaurer la touche **Verr. Maj (Caps Lock)** et les **touches spéciales** (luminosité, volume, navigation) sur les Chromebooks exécutant Linux en natif.

## Fonctionnalités
- **Touche Recherche (`Search`)** $\rightarrow$ **Verr. Maj (`Caps Lock`)**
- **Rangée supérieure (`F1`–`F10`)** $\rightarrow$ Précédent, Suivant, Actualiser, Plein écran, Vue d'ensemble, Luminosité -/+, Muet, Volume -/+
- **`Alt` + `F1`–`F10`** $\rightarrow$ Conserve les touches de fonction standard `F1`–`F10`
- **`Alt` + `Retour arrière` (`Backspace`)** $\rightarrow$ `Suppr` (`Delete`)
- Ignore automatiquement les claviers USB ou Bluetooth externes.

## Prérequis
- `dkms`
- Les en-têtes du noyau (`linux-headers`) correspondant à votre version actuelle du noyau Linux

## Installation
```bash
git clone https://github.com<votre-nom-utilisateur>/bring_my_caps_back.git
cd bring_my_caps_back
chmod +x install.sh uninstall.sh
sudo ./install.sh
```

## Désinstallation
```bash
sudo ./uninstall.sh
```

## Licence
Ce projet est distribué sous licence **GPL-2.0**.
