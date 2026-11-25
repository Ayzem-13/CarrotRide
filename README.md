# CarrotRide

Projet réalisé dans le cadre du **TP2 – TP Noté** du module *C++ Moderne* (esimed).

## Sujet

**CarrotRide** est un jeu 2D à défilement horizontal inspiré de *Jetpack Joyride* :
le personnage avance automatiquement dans un **niveau unique et fixe** (avec un début
et une fin), monte quand on maintient **Espace** (jetpack) et redescend par gravité quand
on relâche. Il doit éviter les obstacles pour atteindre la fin du parcours.

Le jeu est d'abord réalisé avec des **formes simples** (rectangles, cercles) pour se
concentrer sur la logique. L'habillage graphique (personnage, obstacles, décor) viendra
ensuite, avec un thème propre au projet.

Bibliothèque externe : **Raylib** uniquement (fenêtre, sprites, clavier, caméra 2D).

Périmètre volontairement réduit pour tenir dans le délai (rendu le 3 décembre, oral le
4 décembre) : pas de pièces, pas de pouvoirs, pas de génération aléatoire, pas de niveaux
supplémentaires.

Le projet est construit par petites étapes : d'abord une version minimale qui fonctionne,
puis une fonctionnalité à la fois, avec un commit à chaque étape. La logique du jeu
reste séparée de l'affichage et des entrées clavier.

### Fonctionnalités

- [ ] Fenêtre Raylib et boucle de jeu
- [ ] Personnage (rectangle) qui avance automatiquement
- [ ] Jetpack (Espace pour monter) et gravité
- [ ] Obstacles fixes du niveau (formes simples)
- [ ] Collisions : toucher un obstacle fait perdre
- [ ] Caméra qui suit le personnage (défilement horizontal)
- [ ] Victoire en atteignant la fin du niveau
- [ ] Recommencer après une défaite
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

Catch2 (v3.7.0) est téléchargé automatiquement par CMake pour les tests.
Raylib sera ajouté de la même façon (FetchContent) à l'étape « fenêtre et boucle de jeu ».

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
│   └── catch2.cmake      # Récupération de Catch2
├── src/
│   ├── main.cpp          # Point d'entrée
│   └── *.ixx             # Modules C++
└── tests/
    └── *.cpp             # Tests unitaires Catch2
```

Les fichiers `src/*.cpp`, `src/*.ixx` et `tests/*.cpp` sont détectés automatiquement.
Pour un sous-dossier de `src/`, l'ajouter dans les `file(GLOB …)` du `CMakeLists.txt`.

