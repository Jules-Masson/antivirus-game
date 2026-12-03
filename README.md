# Anti-Virus Game — Jeu de réflexion en C & SDL3

Adaptation numérique en langage **C** du célèbre jeu de logique **Anti-Virus**, développée en binôme à l'**ESIEA** sur la base d'un moteur 2D **SDL3**.

---

## Présentation et règles du jeu

Le jeu se déroule sur un plateau de **7×7 cases**. L'objectif est de faire sortir la pièce **Virus** (rouge, d'index `0`) par la sortie située tout en haut à gauche du plateau aux coordonnées `(0, 0)`.

* **Déplacements en diagonale uniquement :** Toutes les pièces mobiles glissent d'une case en diagonale (`|dx| = 1` et `|dy| = 1`).
* **Contrôles à la souris :** Cliquez sur une case d'une pièce pour la sélectionner (un marqueur blanc apparaît sur la pièce active), puis cliquez sur une case adjacente en diagonale pour la déplacer.
* **Obstacles fixes :** Les cases blanches (`POINT1`, `POINT2`) représentent les bosses fixes du plateau initial et ne peuvent pas être déplacées.
* **3 niveaux de difficulté croissante :** Du niveau 1 (Facile) au niveau 3 (Difficile), inspirés des défis officiels du jeu.

---

## Architecture technique (Notre contribution)

Le moteur graphique et la logique métier sont strictement séparés afin de garantir un code modulaire et maintenable :

* **Logique métier (`application/src/game/core/game_core.c` & `.h`) :**
  * Modélisation du plateau via une matrice 7×7 (`GameCore`) et gestion dynamique des pièces (`VIRUS`, `DIAG`, `TRIANGLE`, `VERTICAL`, `HORIZONTAL`, `ANGLE`, `GUN1`, `GUN2`, `POINT`).
  * Création procédurale des formes avec système de rotation matricielle à 90° autour d'un pivot (`appliquer_rotation`).
  * Détection des collisions, vérification des limites de la grille (`GameCore_canMovePiece`), déplacements diagonaux (`GameCore_movePiece`) et détection de la condition de victoire en `(0,0)` (`GameCore_victory`).
* **Gestion des scènes & rendu (`scene.c`, `game_graphics.c`, `game_config.c`) :**
  * Boucle principale de jeu, transitions de scènes avec fondu (`SCENE_STATE_FADING_IN` / `OUT`), gestion des entrées souris et affichage des états de sélection.

---

## Compilation et exécution

### Prérequis
* **Visual Studio 2026** (ou version récente avec support CMake)
* **CMake 4.1.2** ou supérieur

### Étapes
1. Cloner le dépôt :
      ```bash
   git clone [https://github.com/Jules-Masson/antivirus-game.git](https://github.com/Jules-Masson/antivirus-game.git)
    ```
---

## Auteurs & Crédits

* **Développement du jeu :** Thibault Pinard & Jules Masson — Étudiants ingénieurs à l'ESIEA
* **Moteur 2D & Template SDL3 :** Arnaud Bannier & Nicolas Bodin (sous licence MIT — voir `LICENSE.md`)
