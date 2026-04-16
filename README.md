<div align="center">

<img src="https://i.imgur.com/8UWPTSP.gif" width="600">

<br/>

# 🤖 Robot Car — Évitement d'obstacles autonome

**TIC-RBT1 · Projet 1 · ETNA**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?style=flat-square&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B-blue?style=flat-square&logo=cplusplus)
![Status](https://img.shields.io/badge/Status-Fonctionnel-brightgreen?style=flat-square)
![Rendu](https://img.shields.io/badge/Rendu-19%20Avr%202026-orange?style=flat-square)

</div>

---

## 👥 Équipe

| Login      | Rôle                   |
| ---------- | ---------------------- |
| `corde_t`  | Câblage & assemblage   |
| `judea_d`  | Programmation Arduino  |
| `kingki_n` | Tests & réglages       |
| `brouar_l` | Documentation & schéma |

> **Module** : TIC-RBT1 — **Date de rendu** : 19 Avril 2026  
> **Co-Labs ETNA** · Groupe de 4

---

## 📋 Table des matières

1. [Présentation](#-présentation)
2. [Composants](#-composants)
3. [Assemblage](#-assemblage)
4. [Schéma de câblage](#-schéma-de-câblage)
5. [Architecture du code](#-architecture-du-code)
6. [Logique d'évitement](#-logique-dévitement)
7. [Fonctions principales](#-fonctions-principales)
8. [Installation & utilisation](#-installation--utilisation)
9. [Tests & réglages](#-tests--réglages)
10. [Constantes configurables](#-constantes-configurables)
11. [Bonus implémentés](#-bonus-implémentés)
12. [Difficultés rencontrées](#-difficultés-rencontrées)

---

## 🎯 Présentation

Ce projet consiste en la construction et la programmation d'un **véhicule autonome à évitement d'obstacles** à base d'Arduino Uno. Le robot applique en permanence le cycle fondamental de tout système embarqué :

```
Percevoir → Décider → Agir
```

Le capteur ultrasonique **HC-SR04** mesure en continu la distance aux obstacles. En fonction de cette mesure, l'Arduino prend une décision : avancer, ralentir, ou déclencher une manœuvre d'évitement (recul + rotation). Les moteurs sont pilotés via un driver **L298N** (pont en H) qui gère à la fois la direction et la vitesse par PWM.

---

## 🧩 Composants

| Composant                          | Quantité  | Rôle                                       |
| ---------------------------------- | --------- | ------------------------------------------ |
| Arduino Uno                        | 1         | Microcontrôleur — cerveau du système       |
| Driver moteur L298N                | 1         | Contrôle vitesse & direction des moteurs   |
| Capteur ultrason HC-SR04           | 1         | Détection d'obstacles (mesure de distance) |
| Moteurs DC avec réducteur          | 4         | Propulsion du châssis                      |
| Châssis SunFounder Smart Video Car | 1         | Structure mécanique                        |
| Roues                              | 4         | Déplacement                                |
| Batteries 18650                    | 2         | Alimentation (~7,4V en série)              |
| Porte-batteries 18650              | 1         | Support & câblage batteries                |
| Câbles Dupont (M/M, M/F)           | plusieurs | Connexions électriques                     |
| Vis, écrous, entretoises           | plusieurs | Fixation mécanique                         |

---

## 🔧 Assemblage

### Châssis

1. Fixer les **4 moteurs DC** dans leurs logements (2 par côté).
2. Monter les **entretoises** entre les deux plateaux.
3. Poser les **roues** sur les axes moteurs.
4. Fixer solidement le **porte-batteries** sur le plateau inférieur.
5. Réserver de l'espace sur le **plateau supérieur** pour l'Arduino et le L298N.
6. Monter le **HC-SR04 à l'avant**, centré, légèrement surélevé pour éviter de détecter le sol.

> ⚠️ **Important** : Ne pas connecter les batteries avant que tout le câblage soit vérifié. Une inversion de polarité peut endommager définitivement le L298N ou l'Arduino.

---

## 🔌 Schéma de câblage

|                        Schéma théorique                        |                               Rendu en direct                               |
| :------------------------------------------------------------: | :-------------------------------------------------------------------------: |
| <img src="Assets/Schema-Cablage.png" width="400" alt="Schéma"> | <img src="https://i.imgur.com/tUCYRUk.gif" width="441" alt="Démo du robot"> |

### Moteurs → L298N

| Moteurs                          | Borne L298N |
| -------------------------------- | ----------- |
| Moteurs gauche (avant + arrière) | OUT1 / OUT2 |
| Moteurs droit (avant + arrière)  | OUT3 / OUT4 |

### L298N → Arduino Uno

| Broche L298N | Broche Arduino | Rôle                     |
| ------------ | -------------- | ------------------------ |
| IN1          | D5             | Direction moteurs gauche |
| IN2          | D6             | Direction moteurs gauche |
| IN3          | D9             | Direction moteurs droit  |
| IN4          | D10            | Direction moteurs droit  |
| ENA          | D3 _(PWM)_     | Vitesse moteurs gauche   |
| ENB          | D11 _(PWM)_    | Vitesse moteurs droit    |
| GND          | GND            | Masse commune            |

### Alimentation L298N

| Borne L298N    | Source                                              |
| -------------- | --------------------------------------------------- |
| +12V           | Fil positif porte-batteries (18650 en série ≈ 7,4V) |
| GND            | Fil négatif porte-batteries                         |
| +5V _(sortie)_ | Optionnel — peut alimenter l'Arduino via VIN        |

### HC-SR04 → Arduino Uno

| Broche HC-SR04 | Broche Arduino |
| -------------- | -------------- |
| VCC            | 5V             |
| GND            | GND            |
| TRIG           | D7             |
| ECHO           | D8             |

---

## 🏗️ Architecture du code

```
robot_car.ino
├── Définition des broches (pins)
├── Constantes de comportement
├── setup()
│   ├── pinMode() — configuration des entrées/sorties
│   └── Serial.begin() — moniteur série (debug)
├── loop()
│   ├── measureDistance() — lecture HC-SR04
│   └── Logique de décision (if/else)
├── moveForward(speed)
├── moveBackward(speed)
├── turnRight(speed)
└── stopMotors()
```

---

## 🧠 Logique d'évitement

```
Boucle principale :
  distance ← measureDistance()

  si distance < STOP_THRESHOLD (15 cm) :
    stopMotors()
    moveBackward(FULL_SPEED) pendant 300ms
    turnRight(FULL_SPEED)    pendant 400ms

  sinon si distance < SLOW_THRESHOLD (30 cm) :
    moveForward(SLOW_SPEED)

  sinon :
    moveForward(FULL_SPEED)
```

---

## ⚙️ Fonctions principales

| Fonction              | Description                                                                             |
| --------------------- | --------------------------------------------------------------------------------------- |
| `measureDistance()`   | Émet une impulsion TRIG, mesure la durée de l'écho via ECHO, retourne la distance en cm |
| `moveForward(speed)`  | Active les 4 moteurs vers l'avant au PWM indiqué                                        |
| `moveBackward(speed)` | Active les 4 moteurs vers l'arrière au PWM indiqué                                      |
| `turnRight(speed)`    | Moteurs gauche en avant, moteurs droit en arrière — rotation sur place                  |
| `stopMotors()`        | Coupe le PWM sur ENA et ENB — arrêt immédiat                                            |

---

## 🚀 Installation & utilisation

### Prérequis

- [Arduino IDE](https://www.arduino.cc/en/software) (version 1.8.x ou 2.x)
- Câble USB-A vers USB-B (Arduino Uno)
- Aucune bibliothèque externe requise

### Déploiement

```bash
# 1. Cloner le dépôt
git clone https://rendu-git.etna-alternance.net/module-10145/activity-54475/group-1075084

# 2. Ouvrir le fichier dans l'Arduino IDE
# Fichier → Ouvrir → robot_car.ino

# 3. Sélectionner la carte
# Outils → Type de carte → Arduino Uno

# 4. Sélectionner le port série
# Outils → Port → COM* (Windows) ou /dev/ttyUSB* (Linux/Mac)

# 5. Téléverser
# Ctrl+U (ou bouton ➜)
```

> ⚠️ Déposer le robot sur une **surface surélevée** (roues dans le vide) lors des premiers tests pour éviter tout départ incontrôlé.

---

## 🧪 Tests & réglages

| Étape                              | Description                                              | Outils                       |
| ---------------------------------- | -------------------------------------------------------- | ---------------------------- |
| **1. Capteur seul**                | Afficher la distance toutes les 100ms, approcher la main | Moniteur série               |
| **2. Moteurs seuls**               | Avancer, reculer, tourner en dur dans le code            | Observation directe          |
| **3. Programme complet, en l'air** | Simuler un obstacle avec la main                         | Moniteur série + observation |
| **4. Test au sol**                 | Lâcher le robot face à un mur ou une boîte               | Observation terrain          |
| **5. Réglage fin**                 | Ajuster seuils et vitesses PWM                           | Itératif                     |

---

## 📐 Constantes configurables

```cpp
// Seuils de détection
#define STOP_THRESHOLD  15   // cm — obstacle trop proche, manœuvre d'évitement
#define SLOW_THRESHOLD  30   // cm — approche, réduction de vitesse

// Vitesses PWM (0–255)
#define FULL_SPEED     180   // vitesse de croisière
#define SLOW_SPEED     100   // vitesse d'approche

// Durées de manœuvre (ms)
#define BACKWARD_TIME  300   // durée du recul
#define TURN_TIME      400   // durée de la rotation

// Broches
#define TRIG_PIN  7
#define ECHO_PIN  8
#define IN1  5
#define IN2  6
#define IN3  9
#define IN4  10
#define ENA  3
#define ENB  11
```

---

## ✨ Bonus implémentés

- [ ] **Servo panoramique** — HC-SR04 sur servomoteur SG90, scan gauche/droite avant chaque manœuvre
- [ ] **Ralenti progressif** — vitesse PWM calculée linéairement en fonction de la distance

---

## ⚡ Difficultés rencontrées

- **Sens de rotation des moteurs** : deux moteurs de chaque côté devaient tourner en sens opposé pour avancer en ligne droite. Résolution par inversion physique des fils sur les sorties OUT du L298N.
- **Faux positifs du HC-SR04** : détection du sol en virage. Résolution en surélevant légèrement le capteur et en ajoutant un filtre logiciel (moyenne glissante sur 3 mesures).
- **Durées de manœuvre** : les délais de recul/rotation étaient dépendants de la vitesse PWM choisie et ont dû être recalibrés après chaque ajustement de `FULL_SPEED`.

---

<div align="center">

_Projet réalisé au Co-Labs ETNA · Module TIC-RBT1 · Avril 2026_

`corde_t` · `judea_d` · `kingki_n` · `brouar_l`

</div>
