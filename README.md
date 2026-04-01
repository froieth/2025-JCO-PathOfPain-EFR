# 💀 Path of Pain

> Un jeu de plateforme troll développé en C++.

---

## Table des matières

- [Installation](#-installation)
- [Lancer le jeu](#-lancer-le-jeu)
- [Comment jouer](#-comment-jouer)
- [Raccourcis clavier](#-raccourcis-clavier)
- [Fonctionnalités](#-fonctionnalités)
- [Auteur](#-auteur)
- [Licence](#-licence)
- [IA](#-utilisation)

---

## Installation

1. Télécharger le fichier **`PathOfPain-Installer.exe`**
2. Lancer l'installateur
3. Laisser les paramètres par défaut et suivre les étapes
4. Cliquer sur **Terminer** — le jeu est prêt à être lancé

> Aucun prérequis supplémentaire, tout est inclus dans l'installateur.

---

## Lancer le jeu

Double-clique sur le raccourci **Path of Pain** créé sur le bureau, ou lance directement `PathOfPain.exe` depuis le dossier d'installation.

---

## Comment jouer

Le but est de traverser chaque niveau est de récupérer une clé tout en évitant les pièges, les boss et les obstacles pour atteindre la **porte de sortie**.

| Action | Description |
|--------|-------------|
| Se déplacer | Aller à gauche / droite |
| Sauter | Éviter les pièges et atteindre les plateformes |
| Trouver la clé | Les niveaux nécessitent une clé afin d'ouvrir la porte |
| Mourir | Toucher un pique, un boss, le sol, etc. = mort instantanée |
| Recommencer | Appuyer sur **Espace** après la mort |

> ⚠️ Le jeu est volontairement difficile. La patience est de mise !

---

## Raccourcis clavier

### Mouvements

| Touche | Action |
|--------|--------|
| `→` / `D` | Aller à droite |
| `←` / `A` | Aller à gauche |
| `↑` / `W` | Sauter |

### Interface

| Touche | Action |
|--------|--------|
| `Échap` | Ouvrir / fermer le menu pause |
| `→` / `←` / `↑` / `↓` / `D` / `A` / `W` / `S` | Parcourir le menu pause |
| `Espace` (menu pause) | Confirmer la séléction |
| `Espace` | Recommencer après une mort |
| `Espace` (depuis les crédits) | Recommencer depuis le début |

### Raccourcis secrets 🥷

| Combinaison | Action |
|-------------|--------|
| `Ctrl + Maj + P` | Passer au niveau suivant |
| `Ctrl + Maj + C` | Activer / désactiver le **Cheat Mode** (invincibilité) |
| `Y` (depuis les crédits) | Accéder au **niveau secret** |

---

## Fonctionnalités

- Système de physique avec gravité, saut et collisions
- Niveaux chargés dynamiquement depuis des fichiers `.txt`
- Boss avec animations et déplacements
- Musique de fond adaptée (normal / boss fight / crédits)
- Animation de mort avec explosion
- Statistiques : temps de jeu total, nombre de morts
- Menu pause avec reprise, restart et sélection de niveau
- Effet de transition (fondu) entre les niveaux
- Screen shake sur certains événements
- Écran de crédits défilant en fin de jeu
- Système de clé pour débloquer la porte de sortie
- Niveaux avec contrôles inversés

---

## Auteur

**Froidevaux Ethan**

Développement, game design, graphismes et intégration — mars 2026.

Ce projet s’appuie sur le framework développé par *Conus Jérôme*, dont le travail a permis de poser les bases techniques du jeu.

Merci aux bêta-testeurs : *Bélet Aedan*, *Fahrni Yoan*, *Sprunger Chris*.


---

## Licence

Ce projet utilise des ressources (images, sons, polices) libres de droits.  
Le code source est la propriété de l'auteur.

---

## Utilisation de l'intéligence artificielle

Ce projet a été réalisé avec l’aide d’outils d’intelligence artificielle.  
Certains fichiers ont été complètement générer par une intelligence artificielle comme le fichier **`generate_installer.bat`**.
