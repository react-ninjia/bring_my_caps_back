# bring_my_caps_back

Pilote du noyau Linux (DKMS) créé par **react-ninjia** permettant de restaurer la touche **Verr. Maj (`Caps Lock`)** et les **touches spéciales** (luminosité, volume, navigation) sur les Chromebooks exécutant Linux en natif.

## Fonctionnalités
- **Touche Recherche (`Search`)** $\rightarrow$ **Verr. Maj (`Caps Lock`)**
- **Rangée supérieure (`F1`–`F10`)** $\rightarrow$ Précédent, Suivant, Actualiser, Plein écran, Vue d'ensemble, Luminosité -/+, Muet, Volume -/+
- **`Alt` + `F1`–`F10`** $\rightarrow$ Conserve les touches de fonction standard `F1`–`F10`
- **`Alt` + `Retour arrière` (`Backspace`)** $\rightarrow$ `Suppr` (`Delete`)
- **Zéro configuration** : fonctionne dès le démarrage, y compris dans les consoles TTY, sous X11 et sous Wayland.
- Ignore automatiquement les claviers USB ou Bluetooth externes.

> **Note sur les Chromebooks récents (clavier Vivaldi / post-2021) :**  
> Sur certains modèles récents, les touches de la rangée supérieure envoient déjà nativement les codes multimédias au noyau Linux au lieu de `F1`–`F10`. Ce pilote reste **100 % compatible** avec ces appareils : il laissera simplement les touches multimédias natives fonctionner normalement tout en transformant la touche **Recherche** en **Verr. Maj (`Caps Lock`)**.

## Prérequis
- `dkms`
- Les en-têtes du noyau (`linux-headers`) correspondant à votre version actuelle du noyau Linux

## Installation
```bash
git clone https://github.com/react-ninjia/bring_my_caps_back.git
cd bring_my_caps_back
chmod +x install.sh uninstall.sh
sudo ./install.sh
```

## Désinstallation
```bash
sudo ./uninstall.sh
```

## Auteur & Licence
- Créé par **react-ninjia**
- Distribué sous licence **GPL-2.0**
