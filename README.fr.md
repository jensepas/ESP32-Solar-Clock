# ESP32-Solar-Clock

<img width="800" height="450" alt="solar-clock" src="docs/SolarClock.png" />

Firmware pour **ESP32-C3 Super Mini** avec écran rond **GC9A01 1.28″** (240×240) et tactile capacitif **CST816**. Affiche un **cadran solaire horizontal** réaliste avec ombre dynamique, heure solaire vraie et heure légale locale.

## Fonctionnalités

- **Cadran solaire horizontal** : lignes horaires calculées selon la latitude (hémisphères Nord et Sud), repère Nord (`N`), ombre conique dynamique et arc diurne avec la position actuelle du Soleil.
- **Double affichage horaire** : heure légale locale (NTP + fuseau horaire POSIX avec gestion automatique été/hiver) et heure solaire vraie.
- **Mode nuit automatique** : baisse la luminosité du rétroéclairage (`GPIO 3` PWM) et passe sur une palette sombre lorsque le Soleil est sous l'horizon.
- **Vue Détails tactile** : un simple tap sur l'écran bascule entre la vue **Cadran** et la vue **Détails** (lieu, coordonnées, azimut, élévation, équation du temps, lever/coucher du Soleil, adresse IP).
- **Portail captif & configuration web intégrés** : aucune recompilation nécessaire — les identifiants Wi-Fi, le nom du lieu, la latitude, la longitude et le fuseau horaire POSIX sont enregistrés en mémoire flash NVS (`Preferences`).

## Brochage matériel (ESP32-C3)

| Signal | GPIO | Notes |
|--------|------|-------|
| **SCLK** | `6` | Horloge SPI |
| **MOSI** | `7` | Données SPI |
| **CS** | `10` | Chip Select écran |
| **DC** | `2` | Data / Command |
| **RST** | `1` | Reset |
| **BL** | `3` | Rétroéclairage (LEDC PWM canal 0) |
| **Touch SDA** | `4` | CST816 I2C (`0x15`) |
| **Touch SCL** | `5` | CST816 I2C |

## Wi-Fi & Portail de configuration

**Première configuration** (lorsqu'aucun SSID Wi-Fi n'est configuré) :

1. L'appareil démarre un point d'accès ouvert nommé **`Horloge-Setup`**.
2. Connectez-vous à **`Horloge-Setup`** — le portail captif s'ouvre automatiquement (sinon ouvrez **`http://192.168.4.1`**).
3. Renseignez votre **SSID Wi-Fi**, **mot de passe**, **lieu**, **latitude**, **longitude** et **fuseau horaire (POSIX)** (par défaut : `CET-1CEST,M3.5.0,M10.5.0/3` pour `Europe/Paris`), puis cliquez sur **Save & Reboot**.

**Reconfigurer à tout moment** :

- Ouvrez **`http://<ip-appareil>`** depuis n'importe quel navigateur sur votre réseau local (l'adresse IP est affichée dans la vue **Détails**).
- Si le Wi-Fi configuré est inaccessible pendant plus de 10 secondes, le point d'accès de secours **`Horloge-Setup`** démarre automatiquement.

## Dépendances

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (`^1.2.7`)
- [SolarCalculator](https://github.com/jpb10/SolarCalculator) (`^2.0.1`)
- Bibliothèques Arduino ESP32 intégrées : `WiFi`, `WebServer`, `DNSServer`, `Preferences`, `Wire`
