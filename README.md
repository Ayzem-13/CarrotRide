# CarrotRide

Projet réalisé dans le cadre du **TP2 – TP Noté** du module *C++ Moderne* (esimed).

## Sujet

**CarrotRide** est un jeu 2D à défilement horizontal inspiré de *Jetpack Joyride* :
le personnage court dans un couloir (sol et plafond), dans un **niveau unique et sans fin**,
monte quand on maintient **Espace** (jetpack) et redescend par gravité quand on relâche.
Des barres électriques, horizontales, verticales ou en diagonale, flottent dans le couloir avec une
longueur et une position tirées au hasard. La plupart visent le trajet du joueur : rester au sol, au
plafond ou au milieu sans rien faire fait perdre vite. Le niveau garde pourtant un chemin caché
toujours franchissable : avant chaque barre, il laisse au joueur le temps de changer de hauteur.
Les barres arrivent par rafales séparées par une courte pause : une ou deux au début, jusqu'à cinq
à la fin. Dans chaque pause (sauf les calmes), une barre d'encadrement se place à une hauteur et à un
endroit tirés au hasard, du côté du trajet caché où il reste le plus de place, sans jamais le couper :
aucune hauteur fixe n'est un abri, ni le sol, ni le plafond, ni le milieu, donc il faut voler. Il y a
souvent trois barres à l'écran. Deux barres ne sont jamais l'une au-dessus de l'autre, donc pas de
« portes » à la Flappy Bird.
Toutes les trois à cinq rafales, un calme laisse souffler (plus long en fin de partie), puis une
barre d'échauffement, courte et contre un mur, annonce la reprise. La partie commence elle aussi
par un calme.
Après 200 m arrivent aussi des barres tournantes, plus courtes, qui pivotent autour de leur centre :
le chemin caché contourne tout le disque qu'elles balaient.
Plus on avance, plus les barres sont longues et fréquentes, et la course **accélère** jusqu'à
une vitesse maximale.
La partie s'arrête dès qu'on touche une barre : le but est d'aller **le plus loin possible**.

Le jeu est d'abord réalisé avec des **formes simples** (rectangles, lignes, cercles) pour se
concentrer sur la logique. L'habillage graphique (personnage, obstacles, décor) viendra
ensuite, avec un thème propre au projet.

Bibliothèque externe : **Raylib** uniquement (fenêtre, sprites, clavier, caméra 2D).

Périmètre volontairement réduit pour tenir dans le délai (rendu le 3 décembre, oral le
4 décembre) : pas de pièces, pas de pouvoirs, pas de véhicules, pas de niveaux
supplémentaires.

Le projet est construit par petites étapes : d'abord une version minimale qui fonctionne,
puis une fonctionnalité à la fois, avec un commit à chaque étape. La logique du jeu
reste séparée de l'affichage et des entrées clavier.

### Fonctionnalités

- [x] Fenêtre Raylib et boucle de jeu
- [x] Personnage (rectangle) qui avance automatiquement
- [x] Jetpack (Espace pour monter) et gravité
- [x] Couloir : sol et plafond, départ en courant au sol
- [x] Niveau sans fin : barres électriques par motifs tirés au hasard
- [x] Collisions : toucher une barre fait perdre
- [x] Obstacles par héritage : classe abstraite `Obstacle`, barre électrique `Zapper`, barre tournante `RotatingZapper`
- [x] Caméra qui suit le personnage (défilement horizontal)
- [x] Recommencer après une défaite
- [x] Distance parcourue (compteur en mètres)
- [x] Accélération : la vitesse augmente avec le temps puis reste au maximum
- [x] Barres au hasard (longueur, hauteur, espacement), de plus en plus longues et rapprochées
- [x] Barres en diagonale (45°), montantes ou descendantes
- [x] Jamais deux barres de suite dans la même direction
- [x] Barres visées sur le trajet du joueur, toujours franchissables (chemin caché)
- [x] Barres par rafales puis une pause, rafales de plus en plus longues
- [x] Barres d'encadrement : dans une rafale, des barres en plus bordent le trajet sans le couper
- [x] Toujours en vol : une barre d'encadrement dans chaque pause, à une place au hasard ; aucune hauteur fixe n'est un abri
- [x] Calmes réguliers : longue pause toutes les trois à cinq rafales, puis une barre d'échauffement
- [x] Barres tournantes après 200 m, de plus en plus fréquentes
- [ ] Habillage graphique : sprites animés et thème du jeu ( bonus )

## Critères d'évaluation

- Application des principes du C++ moderne (pas de « C avec des classes » ni de C++98)
- Réalisation par rapport au besoin initial
- Qualité du code
- Régularité du travail (commits fréquents)

### Lignes directrices

- Séparer la logique métier de l'affichage et des entrées utilisateur.
- Conteneurs et algorithmes de la bibliothèque standard, RAII, types modernes.
- Pas de variables globales, pas de `new` / `delete` explicites.
- `const`, `auto`, références, `std::span`, `std::string_view`,
  `std::optional` / `std::expected` et ranges lorsqu'ils simplifient vraiment le code.
- Peu de dépendances externes.

## Prérequis

- CMake ≥ 3.29
- Clang + libc++ (testé avec [llvm-mingw](https://github.com/mstorsjo/llvm-mingw)) ou MSVC, pour `import std;`
- Ninja 

Catch2 (v3.7.0) et Raylib (6.2) sont téléchargés automatiquement par CMake (FetchContent).

Raylib est une bibliothèque C, sans module C++ : son en-tête est inclus une seule fois,
dans `src/graphics/raylib.ixx`, qui l'expose sous forme de module. Le reste du projet fait
uniquement `import raylib;` (même principe que le module `std`).

## Compilation et exécution

```bash
cmake -S . -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug

# Application
./cmake-build-debug/CarrotRide

# Tests unitaires
./cmake-build-debug/tests
# ou
ctest --test-dir cmake-build-debug
```

Sous CLion : ouvrir le dossier, puis lancer la cible `CarrotRide` ou `tests`.

## Structure

```
CarrotRide/
├── CMakeLists.txt        # Configuration du projet (C++23, modules, warnings = erreurs)
├── cmake/
│   ├── std.cmake         # Compilation du module `std`
│   ├── compile_options.cmake
│   ├── catch2.cmake      # Récupération de Catch2
│   └── raylib.cmake      # Récupération de Raylib
├── src/
│   ├── main.cpp          # Point d'entrée
│   ├── application.ixx   # Boucle principale : clavier → règles → dessin
│   ├── application.cpp
│   ├── core/             # Règles du jeu : C++ pur, aucun import de Raylib
│   │   ├── config.ixx    # Paramètres partagés par plusieurs modules (constantes)
│   │   ├── game.ixx      # Partie en cours : pas de temps fixes, collisions, état
│   │   ├── game.cpp
│   │   ├── level.ixx     # Niveau sans fin : barres au hasard, de plus en plus difficiles
│   │   ├── level.cpp     # … et ses réglages, chacun une rampe `Ramp{.easy, .hard}`
│   │   ├── obstacle.ixx  # Obstacles : classe abstraite `Obstacle`, `Zapper` fixe et `RotatingZapper` qui tourne
│   │   ├── obstacle.cpp
│   │   ├── player.ixx    # Personnage : position, vitesse, gravité, jetpack, temps pour changer de hauteur
│   │   └── player.cpp
│   └── graphics/         # Tout ce qui touche à Raylib
│       ├── raylib.ixx    # Module `raylib` : expose Raylib (seul #include du projet)
│       ├── window.ixx    # Fenêtre, image dessinée et caméra (RAII)
│       └── window.cpp
└── tests/
    └── *.cpp             # Tests unitaires Catch2
```

Chaque classe suit la compilation séparée du cours : le `.ixx` déclare la classe, le `.cpp` contient le code.
`config.ixx` et `raylib.ixx` n'ont pas de code, donc pas de `.cpp`.
Une constante lue par un seul module vit dans le `.cpp` de ce module ; `config.ixx` ne garde que ce que
plusieurs modules partagent.

Les fichiers de `src/`, `src/core/`, `src/graphics/` et `tests/` sont détectés automatiquement.
Pour un nouveau sous-dossier de `src/`, l'ajouter dans les `file(GLOB …)` du `CMakeLists.txt`.

