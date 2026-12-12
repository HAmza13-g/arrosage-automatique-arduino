# 🌱 Système d'arrosage automatique avec Arduino

Système d'arrosage automatique basé sur une carte **Arduino Uno**. Il mesure l'humidité du sol, déclenche une pompe via un relais quand le sol est sec, et limite chaque cycle pour protéger la pompe et la plante. Les mesures sont affichées sur un écran LCD et sur le moniteur série.

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-Arduino-blue)
![License](https://img.shields.io/badge/license-MIT-green)

## 📋 Sommaire

- [Fonctionnalités](#-fonctionnalités)
- [Matériel](#-matériel)
- [Schéma de câblage](#-schéma-de-câblage)
- [Fonctionnement](#-fonctionnement)
- [Installation](#-installation)
- [Étalonnage du capteur](#-étalonnage-du-capteur)
- [Exemple de sortie série](#-exemple-de-sortie-série)
- [Structure du dépôt](#-structure-du-dépôt)
- [Améliorations possibles](#-améliorations-possibles)
- [Licence](#-licence)

## ✨ Fonctionnalités

- Lecture du capteur d'humidité du sol avec `analogRead()` et conversion en pourcentage (0 à 100 %).
- Machine à états : **pompe arrêtée / en marche / en pause**.
- Seuils avec hystérésis : démarrage sous **35 %**, arrêt à **55 %**.
- Cycle d'arrosage limité à **10 s**, puis redémarrage bloqué pendant **20 s**.
- Code non bloquant : utilisation de `millis()` au lieu de `delay()` dans la boucle principale.
- Affichage sur écran LCD 16×2 (I2C) : température, humidité de l'air, humidité du sol, état.
- Moniteur série : humidité (%), pompe (ON/OFF), état du système.
- Voyants : rouge = arrosage en cours, vert = au repos.
- Détection d'erreur du capteur DHT11.

## 🔧 Matériel

| Composant | Quantité | Remarque |
|---|---|---|
| Arduino Uno | 1 | |
| Capteur d'humidité du sol capacitif (SEN0193 / v1.2) | 1 | Sortie analogique |
| Capteur DHT11 | 1 | Température et humidité de l'air |
| Écran LCD 16×2 avec module I2C | 1 | Adresse `0x27` |
| Module relais 1 canal 5 V | 1 | Actif à l'état haut |
| Mini pompe à eau | 1 | Alimentation externe 5 V |
| LED rouge + LED verte | 2 | |
| Résistances 200 Ω | 2 | Une par LED |
| Fils, breadboard | — | |

### Brochage

| Élément | Broche Arduino |
|---|---|
| DHT11 (data) | D2 |
| Capteur d'humidité du sol | A0 |
| Relais (IN) | D8 |
| LED rouge | D7 |
| LED verte | D6 |
| LCD I2C (SDA / SCL) | A4 / A5 |

## 🔌 Schéma de câblage

![Schéma du circuit](docs/images/circuit-1.png)

D'autres vues du montage sont disponibles dans [`docs/images`](docs/images).

## ⚙️ Fonctionnement

```mermaid
stateDiagram-v2
    [*] --> ARRET
    ARRET --> MARCHE: humidité < 35 %
    MARCHE --> ARRET: humidité ≥ 55 %
    MARCHE --> PAUSE: 10 s écoulées
    PAUSE --> ARRET: 20 s écoulées
```

| État | Pompe | Description |
|---|---|---|
| `ARRET` | OFF | Attend que le sol devienne sec |
| `MARCHE` | ON | Arrose jusqu'à 55 % d'humidité, 10 s maximum |
| `PAUSE` | OFF | Redémarrage interdit pendant 20 s |

## 🚀 Installation

1. Clonez le dépôt :
   ```bash
   git clone https://github.com/VOTRE-PSEUDO/arrosage-automatique-arduino.git
   ```
2. Installez les bibliothèques depuis le *Gestionnaire de bibliothèques* de l'IDE Arduino :
   - `LiquidCrystal I2C`
   - `DHT sensor library` (Adafruit)
   - `Adafruit Unified Sensor`
3. Réalisez le câblage selon le schéma ci-dessus.
4. Ouvrez `src/arrosage_system/arrosage_system.ino`.
5. Sélectionnez la carte **Arduino Uno** et le bon port, puis cliquez sur **Téléverser**.
6. Ouvrez le moniteur série à **9600 bauds**.

## 🎯 Étalonnage du capteur

Les valeurs par défaut sont indicatives. Mesurez les vôtres :

1. Capteur **dans l'air** (sec) : relevez la valeur brute et reportez-la dans `DRY_RAW`.
2. Capteur **dans l'eau** (jusqu'à la ligne limite) : reportez la valeur dans `WET_RAW`.

```cpp
constexpr int DRY_RAW = 520;
constexpr int WET_RAW = 260;
```

## 🖥️ Exemple de sortie série

```
Humidite : 28 % | Pompe : ON | Etat : MARCHE
Humidite : 31 % | Pompe : ON | Etat : MARCHE
Humidite : 33 % | Pompe : OFF | Etat : PAUSE
Humidite : 34 % | Pompe : OFF | Etat : ARRET
```

*(Exemple illustratif du format d'affichage.)*

## 📁 Structure du dépôt

```
arrosage-automatique-arduino/
├── src/
│   └── arrosage_system/
│       └── arrosage_system.ino
├── docs/
│   └── images/          # Captures du circuit et du code
├── README.md
├── LICENSE
└── .gitignore
```

## 💡 Améliorations possibles

- Ajouter une alerte de réservoir d'eau vide.
- Enregistrer les mesures sur carte SD ou les envoyer en Wi-Fi (ESP32).
- Rendre les seuils réglables avec un potentiomètre ou des boutons.
- Utiliser la température du DHT11 pour adapter l'arrosage.

## 📄 Licence

Distribué sous licence MIT. Voir le fichier [LICENSE](LICENSE).

## 👤 Auteur

**VOTRE NOM** — [HAmza13-g](https://github.com/VOTRE-PSEUDO)
