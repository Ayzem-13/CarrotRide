# CarrotRide

Course sans fin en 2D dont le gameplay s'inspire de *Jetpack Joyride* : une jockey en jetpack fonce
sur un hippodrome, évite des barres électriques et des fers à cheval, puis affronte une rivale au QTE.
La battre ouvre un second monde, en orbite autour de la Terre.
Écrit en **C++23** (modules, `import std;`) avec **Raylib**.

TP noté du module *C++ Moderne* (esimed), sur un sujet choisi librement.

![Une course de jour : la joueuse passe sous trois barres électriques](docs/gameplay.png)

<p>
  <img src="docs/orbit.png" alt="Le monde Orbite : lasers devant une station spatiale" width="32%">
  <img src="docs/menu.png" alt="Menu principal, avec le record du monde choisi" width="32%">
  <img src="docs/game-over.png" alt="Tableau de fin de partie" width="32%">
</p>

## Fonctionnalités

- **Voler** : Espace allume le jetpack, la gravité fait redescendre. La course accélère avec la distance.
- **Éviter** : barres électriques fixes, en diagonale ou tournantes, et salves de fers à cheval
  annoncées par un panneau d'alerte. Le niveau est tiré au hasard mais garde toujours un passage.
- **La nuit** tombe à 500 m sur l'hippodrome et ajoute des haies, des rivières et des banderoles.
- **Le live** : une carotte dorée lance un niveau bonus en rythme, où chaque note attrapée vaut 5 m.
  Chaque monde a son concert.
- **La rivale** arrive à 800 m : taper les flèches du QTE lui lance des carottes, ses fers coûtent
  un des trois cœurs. La battre sur l'hippodrome débloque le monde Orbite.
- **Le monde Orbite** : la joueuse court en combinaison sur une station spatiale. La gravité y est plus
  faible : on monte plus vite et on retombe moins vite. Les barres deviennent des lasers, les fers des
  météorites, et le décor des caisses, réservoirs et bras robotisés. Le soleil se couche sur la Terre à
  300 m, puis les aurores boréales arrivent à 650 m.
- **Menus** : menu principal avec le record du monde choisi, pause, écran des touches, tableau de fin.
- **Tests unitaires** Catch2 sur toutes les règles du jeu.

## Commandes

| Touche | Action |
|---|---|
| Espace (maintenu) | Monter avec le jetpack |
| Z Q S D ou flèches | Taper le QTE pendant le combat (W A S D sur un clavier QWERTY) |
| ← → | Choisir un niveau dans le menu |
| Entrée | Jouer, reprendre, rejouer |
| Échap | Pause, retour au menu, quitter depuis le menu |
| T | Écran des touches, depuis le menu |
| F11 | Plein écran |

Le record de chaque monde et le déblocage de l'orbite sont enregistrés dans `save.txt`, à côté de
l'exécutable.

## Prérequis

- CMake 3.29 ou plus, et Ninja
- Clang avec libc++, pour `import std;` (testé avec [llvm-mingw](https://github.com/mstorsjo/llvm-mingw), Clang 23)
- Git : CMake télécharge Raylib 6.2 et Catch2 3.7.0 au premier chargement

Le projet n'a été testé que sous Windows.

## Compilation

### Ligne de commande

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build
```

Lancer le jeu : `build\CarrotRide.exe`. Les images et les sons de `assets/` sont copiés à côté de
l'exécutable à chaque compilation.

### CLion

1. Ouvrir le dossier du dépôt avec une toolchain Clang (llvm-mingw).
2. Laisser CMake se charger.
3. Choisir la configuration `CarrotRide` et lancer.

## Tests

Les tests sont un exécutable séparé, `tests`, construit avec le jeu.

```sh
ctest --test-dir build --output-on-failure
```

Ou directement : `build\tests.exe`, ou la configuration `tests` sous CLion.

179 tests, un fichier par module des règles. Chaque test porte le nom d'une règle du jeu, comme
« La rivale revient 500 m plus loin avec la vie qui lui reste ». Les plus longs jouent des parties
entières sur de nombreux tirages pour vérifier que la piste reste toujours franchissable.

## Architecture

```mermaid
flowchart TD
    main["main.cpp"] --> app["Application<br/>boucle, clavier, sauvegarde"]
    app --> core["core/<br/>règles du jeu, C++ pur"]
    app --> platform["platform/<br/>Raylib enveloppé en RAII"]
    app --> view["view/<br/>dessin"]
    view --> core
    view --> platform
    platform -->|geometry, sprite| core
```

Une flèche de A vers B veut dire que A importe B. Aucune flèche ne part de `core` : il ne dépend de rien.

```text
src/
├── main.cpp          crée l'Application et la lance
├── application.*     boucle principale : clavier, partie en cours, sauvegarde
├── core/             règles du jeu, sans Raylib : partie, joueuse, géométrie, sprites, thèmes
│   ├── menu/         menu, mondes, records et déblocage sauvegardés
│   ├── level/        piste sans fin, générateur, live
│   ├── obstacles/    classe abstraite Obstacle et ses dérivées
│   └── boss/         rivale, QTE, tirs
├── platform/         Raylib en RAII : fenêtre et clavier, textures, sons
└── view/             dessin : Renderer, décors de chaque monde, planches de sprites, effets
    └── ui/           par-dessus le monde : HUD du combat, menu, touches, pause, fin
tests/                tests Catch2 des règles
assets/               pixel art rangé par monde (hippodrome, orbit, live, common) et sons
cmake/                module std, options de compilation, Raylib, Catch2
docs/                 captures d'écran du README
```

Une seule règle de dépendance :

- `core` n'importe jamais Raylib, `platform` ni `view` : les règles se testent sans fenêtre ;
- `platform` n'importe du cœur que `geometry` et `sprite` ;
- `view` lit le cœur par références `const`, sans jamais le modifier ;
- seule `Application` assemble les trois.

Chaque module est un `.ixx` qui déclare et un `.cpp` qui définit (compilation séparée). Le nom d'un
module (`carrotRide.boss`) ne dépend pas de son dossier. Un nouveau sous-dossier de `src/` s'ajoute
dans les deux `file(GLOB …)` du `CMakeLists.txt`.

## Choix techniques

- **Pas de temps fixe de 5 ms** : `Game::Update` consomme le temps écoulé par pas de 5 ms, avec un
  temps d'image plafonné à 100 ms. La vitesse du jeu ne dépend pas du nombre d'images par seconde.
- **Collisions au pixel près, en deux temps** : d'abord des boîtes englobantes, puis, seulement si
  elles se touchent, les masques de pixels lus une fois dans les PNG, rotation et agrandissement compris.
- **Un passage toujours libre** : le générateur place chaque barre en décalant un chemin caché que la
  joueuse peut toujours suivre, et des tests le vérifient avec une joueuse simulée.
- **Obstacles polymorphes** : `std::vector<std::unique_ptr<Obstacle>>` ; chaque sorte redéfinit
  `Update`, `Touches`, `GetBounds` et `GetSprites`, et `GetEffect` dit ce qu'un contact provoque
  (choc, note ramassée, début ou fin du live).
- **RAII pour Raylib** : fenêtre, texture, image, son et carte son sont des classes non copiables qui
  libèrent leur ressource une seule fois ; un chargement raté lève une exception.
- **Un seul `#include`** : `src/platform/raylib.ixx` inclut l'en-tête C de Raylib et le réexporte en
  module ; le reste du projet fait `import raylib;`.
- **Un monde est une donnée** : un `Theme` décrit un monde (planches de la joueuse et de la rivale,
  barres, missiles, gravité, décors posés, changements de ciel). Le générateur et la partie lisent le
  thème du monde choisi : la joueuse, la rivale et les obstacles ne testent jamais dans quel monde ils
  sont. Le passage toujours libre est calculé avec la gravité du monde, donc en orbite le générateur
  écarte tout seul les obstacles.
  Côté dessin, un `WorldLook` regroupe les images d'un monde (décors, concert, alertes).
- **Sauvegarde en texte** : trois valeurs nommées (`hippodromeRecord 4092`, `orbitRecord 1200`,
  `orbitUnlocked true`) lues et écrites avec les flux standard, sans dépendance. L'écriture passe par
  un fichier temporaire renommé ensuite, pour ne jamais laisser une sauvegarde à moitié écrite.
- **Réglages près de leur usage** : une constante lue par d'autres modules est `public static constexpr`
  dans sa classe (`Boss::firstMetres`), les autres restent dans le `.cpp` qui s'en sert. En changer une
  recompile le moins de fichiers possible. Ce qui évolue avec la distance est une rampe
  (`Ramp{.easy, .hard}`).

## Crédits

- Gameplay inspiré de *Jetpack Joyride* (Halfbrick Studios).
- Univers et personnages inspirés de *Uma Musume Pretty Derby* (Cygames).
- Images générées par IA (GPT Astra).
