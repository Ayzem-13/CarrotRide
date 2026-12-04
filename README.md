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
Entre deux barres, le niveau laisse une pause qui raccourcit avec la distance. Dans chaque pause
(sauf les calmes), quand il reste la place, une barre d'encadrement se place à une hauteur et à un
endroit tirés au hasard, du côté du trajet caché où il reste le plus de place, sans jamais le couper :
aucune hauteur fixe n'est un abri, ni le sol, ni le plafond, ni le milieu, donc il faut voler. Il y a
souvent deux ou trois barres à l'écran. Deux barres ne sont jamais l'une au-dessus de l'autre, donc pas de
« portes » à la Flappy Bird.
Après cinq à huit barres (sans compter les barres d'encadrement), un calme laisse souffler (plus long en fin de partie), puis une
barre d'échauffement, courte et contre un mur, annonce la reprise. La partie commence elle aussi
par un calme.
Après 200 m arrivent aussi des barres tournantes, plus courtes, qui pivotent autour de leur centre :
le chemin caché contourne tout le disque qu'elles balaient.
Après 100 m, un calme peut amener une **salve de missiles** : un seul au début, deux vers le
milieu, puis trois en fin de partie, espacés de 0,7 s. Pour chacun, un panneau d'alerte apparaît
au bord droit de l'écran et suit la hauteur du joueur pendant une seconde en clignotant, puis se
bloque : il cesse de clignoter et reste rouge vif ; 0,3 s plus tard le missile, un fer à cheval,
part vers la gauche à cette hauteur. Monter ou descendre un peu suffit pour l'esquiver, puis il
faut bouger de nouveau pour le suivant. Pendant une salve, aucune barre n'est à côté du joueur, et
le calme dure assez longtemps pour que tous les missiles soient passés et que le joueur revienne
sur le chemin caché avant la barre d'échauffement. Plus on avance, plus les calmes ont une salve,
jusqu'à tous en fin de partie.
Quand la **nuit tombe**, à partir de 500 m, la course devient un steeple : des **obstacles du
décor** apparaissent dans les pauses. Sur la piste, ce sont des haies, des rivières et des bottes de
foin ; au plafond, des banderoles et des guirlandes de lanternes. Ils sont posés hors du chemin
caché et à l'écart des barres. Courir au sol ou frôler le plafond devient encore plus risqué.
Après 150 m, la plupart des calmes cachent une **carotte dorée** sur le chemin caché, même quand une
salve de missiles arrive, sauf dans les 200 m qui suivent un live. L'attraper lance le **live de la
Satsuma Cup**, un niveau bonus en rythme : le décor passe en fondu à une scène de concert où trois
danseuses dansent sur les temps d'un morceau de 16 mesures à 138 BPM. Chaque live tire au hasard sa
**mélodie** : elle monte ou descend d'un cran par temps et alterne, toutes les deux mesures, une
phrase dans les graves et une phrase dans les aigus. Plus on est loin, plus elle a de silences. Des
**notes dorées** arrivent sur la joueuse exactement sur les temps, à la hauteur de la mélodie :
chacune rapporte 5 m, et un « +5 m » doré s'envole de l'endroit où on l'a attrapée. Le concert a ses
obstacles, posés au hasard comme ceux de la course : des **rampes de projecteurs** qui pendent du
plafond, des **drones caméra**, et surtout des **volées de bâtons lumineux** que les fans lancent
depuis la foule. Chaque bâton tourne sur lui-même et suit un arc de cercle tiré au hasard, dont il
atteint le sommet en passant à hauteur de la joueuse. La scène est chargée : il y a presque toujours
plusieurs obstacles à l'écran, et encore plus dans les lives lointains. Aucun obstacle ne coupe
jamais la ligne des notes : qui suit la mélodie finit le live, et c'est en s'en écartant qu'on se
fait toucher. Toucher un obstacle arrête le live, sans faire perdre : on revient à la course, qui
reprend par un calme. À la fin des 16 mesures, la course reprend aussi.
Plus on avance, plus les barres sont longues et fréquentes, jusqu'à environ 1500 m. La course
**accélère** elle aussi, jusqu'à sa vitesse maximale vers 800 m.
À 800 m au compteur (mètres bonus du live compris), en pleine nuit, arrive le **boss** : la piste
se vide, « BOSS ! » clignote et une jockey rivale en jetpack entre par la droite de l'écran. Si un
live est en cours, elle attend qu'il se termine. Elle plane face à la joueuse en ondulant. Sa
**barre de vie** en pourcentage est à côté de son nom « RIVALE » en haut à droite, avec une traînée
claire qui montre les derniers dégâts. Le combat se joue au **QTE** : quatre touches (une grande flèche, sa lettre en petit) s'affichent
juste au-dessus de la tête de l'héroïne (sous ses pieds quand elle touche le plafond), et les taper
dans l'ordre avec **Z Q S D** (ou les flèches du clavier) avant que la barre de temps se vide (3 s)
lui fait lancer une carotte : la rivale clignote en blanc et perd 15 à 25 %, d'autant plus que la
suite a été tapée vite. Une mauvaise touche passe au rouge, puis une nouvelle suite arrive. La
rivale lance un **fer à cheval** toutes les 3 s, et aussitôt après une suite ratée : on l'esquive
avec Espace. Touchée, l'héroïne recule et reste sonnée 1 s (la suite en cours est perdue), et la
rivale regagne 10 %. Trois cœurs en haut à gauche, face à la barre de la rivale, comptent les fers
qu'elle peut encore prendre : au **troisième**, elle chute, la rivale s'en va et la partie est perdue. Les cœurs perdus ne
reviennent pas quand la rivale revient. À 0 %, la rivale tombe
**KO** sous l'écran et ne revient plus ; pas battue au bout de 20 s, elle s'enfuit en haut à droite et **revient 500 m plus
loin** avec la vie qui lui reste, et « RIVALE DANS … m » compte les mètres jusqu'à son retour. La
course reprend entre-temps par un calme.
Toucher une barre, un missile ou un obstacle du décor fait perdre : la joueuse crie (un cri tiré
au hasard parmi trois), est projetée, rebondit de moins en moins haut
sur la piste, puis glisse sur le dos jusqu'à s'arrêter. Seulement alors s'affiche le tableau de
résultats de la Satsuma Cup, dessiné en pixel art : « PERDU ! », la distance parcourue, le record,
un bouton « REJOUER » qui clignote (touche Entrée) et « ECHAP MENU » pour revenir au
menu principal.
Le jeu s'ouvre sur ce **menu principal** en pixel art, devant l'hippodrome qui défile doucement : le
logo, deux cartes de niveau et le record. Les flèches ← et → choisissent une carte, Entrée lance la
course, T ouvre l'écran des **touches** qui les rappelle toutes (Échap y ramène au menu) et Échap
quitte le jeu. La première carte est l'hippodrome ; la seconde, « ??? », est un
**autre monde**, avec une nouvelle héroïne, encore verrouillé. Battre la rivale le **débloque** :
« NIVEAU DEBLOQUE ! » clignote dès qu'elle tombe KO, revient au-dessus du tableau de résultats à la
fin de la partie (seulement la première fois : une fois le niveau débloqué, les parties suivantes ne
l'affichent plus), et la carte montre un portail avec « BIENTÔT », car ce niveau n'est pas encore
jouable (Entrée n'y fait rien).
Le **record** et le monde débloqué sont **sauvegardés** dans `save.txt`, à côté du jeu : le
déblocage dès que la rivale tombe KO (même si l'on quitte ensuite par la pause), le record à la fin
d'une partie qui le bat. C'est un petit texte lisible (`record 1234` puis `mysteryUnlocked true`). Au
lancement, le jeu le relit ; s'il manque ou est abîmé, on repart de zéro.
Pendant la course, Échap met le jeu en **pause** sous un voile sombre : Entrée reprend la course et
Échap revient au menu. **F11** passe en plein écran et revient en fenêtre ; l'image
garde ses proportions, avec des bandes noires si l'écran est plus large ou plus haut.
Le but est d'aller **le plus loin possible**.

Le jeu a d'abord été réalisé avec des **formes simples** (rectangles, lignes, cercles) pour se
concentrer sur la logique. Il a maintenant son habillage en pixel art, sur le thème d'une piste de
course, avec des images rangées dans `assets/` :

- le décor (ciel, stade, collines et piste) défile en **parallaxe** : chaque couche avance à sa
  propre vitesse, plus lentement quand elle est loin, ce qui donne de la profondeur ;
- la **nuit tombe** à partir de 500 m : le même hippodrome passe en fondu sur 100 m du jour au
  crépuscule, puis à une course nocturne sous les projecteurs ;
- la joueuse est **animée** : elle court au sol, vole quand le jetpack est allumé, tombe quand on le
  relâche, se débat pendant les rebonds après un choc et finit allongée sur la piste ;
- chaque barre est faite de deux **bornes** reliées par un **arc électrique animé**, tournés selon
  l'angle de la barre (ils suivent aussi les barres tournantes) ;
- le missile est un **fer à cheval** qui tourne sur lui-même, avec des traits de vitesse derrière lui.

Les collisions sont **au pixel près** : on perd seulement quand un pixel plein de la joueuse touche
un pixel plein d'une borne, de l'éclair ou du fer à cheval, tels qu'ils sont dessinés à l'écran
(même image d'animation, rotation, agrandissement ×2 et décalage de la caméra compris). Les cheveux
et le jetpack comptent ; on peut en revanche passer dans le trou du fer à cheval ou entre les
zigzags de l'éclair. Le test se fait en deux temps, comme dans les jeux 2D classiques : d'abord des
formes englobantes simples et rapides, puis, seulement si elles se touchent, la comparaison des
pixels. Les masques de pixels sont lus une fois dans les PNG. Le générateur réserve la place du
dessin entier de la joueuse (110 × 116 px) et des bornes, donc le chemin caché reste toujours
franchissable. Les traits de vitesse et le panneau d'alerte sont des effets : ils ne touchent pas.

Bibliothèque externe : **Raylib** uniquement (fenêtre, sprites, son, clavier, caméra 2D).

Périmètre volontairement réduit pour tenir dans le délai (rendu le 3 décembre, oral le
4 décembre) : pas de pièces, pas de pouvoirs, pas de véhicules, et un seul niveau bonus (le
live).

Le projet est construit par petites étapes : d'abord une version minimale qui fonctionne,
puis une fonctionnalité à la fois, avec un commit à chaque étape. La logique du jeu
reste séparée de l'affichage et des entrées clavier.

### Fonctionnalités

- [x] Fenêtre Raylib et boucle de jeu
- [x] Personnage qui avance automatiquement
- [x] Jetpack (Espace pour monter) et gravité
- [x] Couloir : sol et plafond, départ en courant au sol
- [x] Niveau sans fin : barres électriques par motifs tirés au hasard
- [x] Collisions : toucher une barre fait perdre
- [x] Collisions au pixel près : masques lus dans les sprites, rotation et agrandissement compris
- [x] Obstacles par héritage : classe abstraite `Obstacle`, barre électrique `Zapper`, barre tournante `RotatingZapper`, missile `Missile`, obstacle du décor `Prop`
- [x] Caméra qui suit le personnage (défilement horizontal)
- [x] Recommencer après une défaite
- [x] Menu principal en pixel art : logo, cartes de niveau (l'hippodrome, un autre monde « ??? » verrouillé), record ; flèches pour choisir, Entrée pour jouer, Échap pour revenir au menu ou quitter
- [x] Pause en jeu : Échap met en pause, Entrée reprend, Échap revient au menu
- [x] Écran des touches : T dans le menu affiche toutes les touches du jeu dans le style du menu, Échap revient au menu
- [x] Tableau de résultats en pixel art : « PERDU ! », distance, record, bouton « REJOUER »
- [x] Niveau débloqué : battre la rivale débloque l'autre monde ; « NIVEAU DEBLOQUE ! » clignote dès qu'elle tombe KO et revient au-dessus du tableau de résultats (la première fois seulement), puis carte « BIENTÔT » dans le menu (pas encore jouable)
- [x] Sauvegarde : record et monde débloqué dans `save.txt` à côté du jeu, relus au lancement (fichier absent ou abîmé : on repart de zéro)
- [x] Distance parcourue (compteur en mètres)
- [x] Accélération : la vitesse augmente avec le temps puis reste au maximum
- [x] Barres au hasard (longueur, hauteur, espacement), de plus en plus longues et rapprochées
- [x] Barres en diagonale (45°), montantes ou descendantes
- [x] Jamais deux barres de suite dans la même direction
- [x] Barres visées sur le trajet du joueur, toujours franchissables (chemin caché)
- [x] Une pause entre deux barres, de plus en plus courte
- [x] Barres d'encadrement : dans les pauses, des barres en plus bordent le trajet sans le couper
- [x] Toujours en vol : une barre d'encadrement dans chaque pause, à une place au hasard ; aucune hauteur fixe n'est un abri
- [x] Calmes réguliers : longue pause après cinq à huit barres (sans compter l'encadrement), puis une barre d'échauffement
- [x] Barres tournantes après 200 m, de plus en plus fréquentes
- [x] Missiles après 100 m : alerte qui suit le joueur, se bloque, puis missile qui traverse l'écran
- [x] Salves de missiles : de 1 à 3 missiles espacés de 0,7 s selon la distance
- [x] Décor en pixel art : ciel, stade, collines et piste qui défilent en parallaxe
- [x] Tombée de la nuit à 500 m : fondu progressif du décor de jour vers le décor de nuit
- [x] Steeple de nuit : haies, rivières et bottes de foin sur la piste, banderoles et lanternes au plafond
- [x] Niveau bonus en rythme : carotte dorée fréquente, live avec danseuses, mélodie tirée au hasard, notes dorées sur les temps (« +5 m » affiché), rampes de projecteurs, drones caméra et volées de bâtons lumineux en arc, au hasard mais jamais sur la ligne des notes, qui ramènent à la course
- [x] Boss à 800 m au compteur, son apparition : la piste se vide (après la fin du live en cours), « BOSS ! » clignote, la rivale arrive en jetpack, plane face à la joueuse puis se retourne et repart
- [x] Vie du boss en pourcentage : barre « RIVALE » en haut à droite avec une traînée des derniers dégâts, flash blanc à chaque coup, chute KO à 0 %
- [x] Combat au QTE : quatre touches (flèche et lettre) au-dessus de l'héroïne à taper dans l'ordre avant la fin d'une barre de 3 s, une suite réussie lance une carotte qui retire 15 à 25 % selon la vitesse, une erreur passe au rouge et relance une suite, touches Z Q S D (ou flèches), combat de 20 s puis retour 500 m plus loin avec la vie restante si elle n'est pas battue, annoncé par « RIVALE DANS … m »
- [x] Attaques de la rivale : un fer à cheval toutes les 3 s et après une suite ratée, à esquiver ; touchée, l'héroïne recule et reste sonnée 1 s, et la rivale regagne 10 % ; au 3e fer, la partie est perdue (trois cœurs en haut à gauche, qui ne reviennent pas quand elle revient)
- [x] Plein écran avec F11 : l'image du jeu est agrandie au centre de l'écran sans être déformée
- [x] Joueuse animée : course au sol, vol jetpack allumé, chute, choc à la défaite
- [x] Barres et missiles en sprites : bornes et arc électrique animé, fer à cheval, panneau d'alerte qui clignote
- [x] Chute après un choc : la joueuse rebondit puis glisse jusqu'à s'arrêter avant le message de défaite
- [x] Cri au moment du choc, tiré au hasard parmi trois sons

## Critères d'évaluation

- Application des principes du C++ moderne (pas de « C avec des classes » ni de C++98)
- Réalisation par rapport au besoin initial
- Qualité du code
- Régularité du travail (commits fréquents)

### Lignes directrices

- Séparer la logique métier de l'affichage et des entrées utilisateur.
- Conteneurs et algorithmes de la bibliothèque standard, RAII, types modernes.
- Pas de variables globales, pas de `new` / `delete` explicites.
- `const`, `auto`, références, `std::string_view`,
  `std::optional` / `std::expected` et ranges lorsqu'ils simplifient vraiment le code.
- Peu de dépendances externes.

## Prérequis

- CMake ≥ 3.29
- Clang + libc++ (testé avec [llvm-mingw](https://github.com/mstorsjo/llvm-mingw)) ou MSVC, pour `import std;`
- Ninja 

Catch2 (v3.7.0) et Raylib (6.2) sont téléchargés automatiquement par CMake (FetchContent).

Raylib est une bibliothèque C, sans module C++ : son en-tête est inclus une seule fois,
dans `src/platform/raylib.ixx`, qui l'expose sous forme de module. Le reste du projet fait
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
├── assets/               # Images (pixel art) et sons du jeu, copiés à côté de l'exécutable à chaque compilation
│   ├── background/       # Décor en parallaxe : ciel, stade, collines, piste
│   │   ├── day/          # L'hippodrome de jour
│   │   ├── night/        # Le même hippodrome de nuit, sous les projecteurs
│   │   └── live/         # La scène du live : la couche du stade a huit images, une par pas de danse
│   ├── sprites/          # Joueuse, bornes et arc des barres, fer à cheval, traits de vitesse, panneau d'alerte, obstacles du décor de nuit, carotte dorée, notes, rampe de projecteurs, drone caméra et bâtons lumineux du live, rivale (boss) et sa chute KO, carotte lancée par la joueuse et éclat d'un tir
│   ├── sounds/           # Cris au moment du choc
│   └── ui/               # Tableau de résultats : panneau, « PERDU ! », bandeau « NIVEAU DEBLOQUE ! », libellés, chiffres, bouton « REJOUER », « ECHAP MENU » ; chiffres dorés des « +5 m » ; menu principal : logo, cartes de niveau (dont la carte « BIENTÔT » de l'autre monde débloqué), aide des touches ; écran des touches : titre « TOUCHES », tableau des touches et « ECHAP RETOUR » ; écran de pause : « PAUSE » et aide des touches ; bannière « BOSS ! », nom « RIVALE » et sa barre de vie, touches du QTE (flèche et lettre : à taper, en cours, tapée, fausse), sa barre de temps (rouge dans le dernier quart) et les cœurs de l'héroïne
├── cmake/
│   ├── std.cmake         # Compilation du module `std`
│   ├── compile_options.cmake
│   ├── catch2.cmake      # Récupération de Catch2
│   └── raylib.cmake      # Récupération de Raylib
├── src/
│   ├── main.cpp           # Point d'entrée : crée l'`Application`, la lance (`Run`) et affiche les erreurs
│   ├── application.ixx    # `Application` : assemble le cœur, la plateforme et la vue ; elle possède la fenêtre, le rendu, les sons, les masques de collision, le menu, la progression du joueur chargée au lancement (`PlayerProgress`, fichier `save.txt`) et la partie en cours (`std::optional<Game>` vide dans le menu) ; `Run` est la boucle principale : clavier (menu, écran des touches, flèches tapées pendant le combat, pause, recommencer, plein écran avec F11), temps écoulé plafonné par image, cri au moment du choc, l'autre monde débloqué dès que la rivale est battue, la distance soumise à la fin de la partie (`canUnlock` : seule la partie qui le débloque l'annonce), puis dessin du menu ou de la partie
│   ├── application.cpp
│   ├── core/              # Règles du jeu : C++ pur, aucun import de Raylib ; à la racine, le vocabulaire partagé (`geometry`, `sprite`), la partie et la joueuse
│   │   ├── geometry.ixx   # Types simples `Point`, `Box` (et `Overlaps` : deux boîtes se chevauchent), `Ramp` (réglage qui va de facile à difficile) et dimensions du monde (`world`)
│   │   ├── sprite.ixx     # `Sprite` (quelle image, quelle case, où, tournée de combien), `Animation` (quelle case selon le temps, en boucle ou jouée une seule fois), `Mask` (pixels pleins ou vides) et `FindContact` (premier pixel commun à deux sprites, ou rien : `std::optional`)
│   │   ├── sprite.cpp
│   │   ├── game.ixx       # Partie en cours : pas de temps fixes, horloge du jeu, collisions, état (`GameState` : en jeu, chute après un choc, perdu), distance (avec les mètres bonus), tombée de la nuit (`GetNightfall`), effet de ce que touche la joueuse (`Effect` : choc, note ramassée, début ou fin du live) ; le boss à 800 m au compteur : il attend la fin du live en cours, arrive quand la piste est vide, reçoit les flèches tapées pendant le combat (`Type` : l'héroïne lance une carotte) et lance ses fers à cheval ; les tirs en vol (`GetShots`) : la carotte touche la rivale, un fer qui touche l'héroïne pendant le combat la sonne et soigne la rivale, et le troisième la fait chuter (les tirs finissent leur vol pendant sa chute) ; puis la course reprend après son départ, et la rivale pas battue revient 500 m plus loin (`ComeBack`)
│   │   ├── game.cpp
│   │   ├── player.ixx     # Personnage : position, vitesse, gravité, état du jetpack (allumé ou éteint), rebonds et glissade après un choc, animation affichée (`GetSprite`), boîte de la taille du dessin, temps pour changer de hauteur ; lancer de carotte (`Attack`, depuis sa main : `GetHand`), recul et 1 s sonnée quand un fer la touche (`Recoil`, `IsStunned`)
│   │   ├── player.cpp
│   │   ├── menu/          # Ce qui vit autour d'une partie : le menu, les mondes qu'il propose et la progression qu'il affiche (record, monde débloqué)
│   │   │   ├── menu.ixx       # Menu principal, navigation seulement : la carte choisie (`SelectPrevious`, `SelectNext`), l'écran des touches (`OpenControls`, `CloseControls`, `IsShowingControls`) pendant lequel les flèches et Entrée ne font rien, les niveaux prêts à jouer (`IsReady` : pour l'instant l'hippodrome seulement), et `Choose` qui ne lance qu'un niveau prêt (sinon `std::nullopt`)
│   │   │   ├── menu.cpp
│   │   │   ├── course.ixx     # Les niveaux (`Course` : l'hippodrome, puis un autre monde), partagés par le menu et la progression du joueur
│   │   │   ├── progress.ixx   # `PlayerProgress` : la progression du joueur, seule source de vérité de ce qui est sauvegardé d'une partie à l'autre dans un fichier texte lu et écrit avec les flux de la bibliothèque standard (comme le conseille la consigne : pas de JSON ni de dépendance pour deux valeurs) : le record (`SubmitDistance` ne garde qu'une distance plus longue, `GetRecord`) et les niveaux débloqués (`Unlock`, `IsUnlocked`), chacun écrit dès qu'il change ; un fichier absent ou abîmé (clé inconnue, nombre illisible ou négatif) fait repartir de zéro, et l'écriture passe par un fichier temporaire renommé ensuite pour ne jamais laisser une sauvegarde à moitié écrite
│   │   │   └── progress.cpp
│   │   ├── level/         # La piste : ce qui est posé devant la joueuse et comment c'est généré (course et live)
│   │   │   ├── level.ixx  # Niveau sans fin : possède les obstacles, les fait générer devant le joueur, les met à jour avec la boîte du joueur, retire ceux dépassés ; retire une note ramassée (`Remove`), passe au live (`StartLive`) et revient à la course (`EndLive`) ; s'arrête avant le boss (`StopAt`), dit quand la piste est vide (`IsCleared`) et repart par un calme (`Restart`)
│   │   │   ├── level.cpp
│   │   │   ├── generator.ixx # Générateur `Generator` : quand vient la barre suivante (`NextPause`), une salve de missiles dans un calme (`ChooseMissile`), quelle barre (`ChooseBar`, `PickDirection`), où la poser en décalant le chemin caché toujours franchissable (`PlaceBarAndShiftRoute`), puis l'encadrement et la barre (`MakeFrame`, `MakeBar`) ; où la nuit tombe (`nightfallX`, `NightfallAt` : de 0 le jour à 1 la nuit) et les obstacles du décor de nuit (`MakeProp`) ; la carotte dorée dans un calme, mais pas dans les 200 m après un live (`goldenCarrotAfterLive`), le live à la place de la course avec une mélodie tirée au hasard (`StartLive`) et la reprise après un calme (`Resume`)
│   │   │   ├── generator.cpp
│   │   │   ├── live.ixx   # Le live : `Live` (en cours ou non, temps écoulés, fondu du décor, notes ramassées : `Collect` compte les mètres bonus et garde un `Reward` à afficher) ; `MakeMelody` tire une mélodie (`Melody` : un `Beat` par temps, sa hauteur et s'il est chanté) et `MakeLiveStage` en fait la scène : les notes, placées là où sera la joueuse à chaque temps, puis, sur des temps tirés au hasard, les rampes de projecteurs, les drones et les volées de bâtons lumineux, toujours à l'écart de la ligne des notes
│   │   │   └── live.cpp
│   │   ├── obstacles/     # Un module par sorte d'obstacle, tous dérivés de `Obstacle`
│   │   │   ├── obstacle.ixx # Classe abstraite `Obstacle` : `Update` (reçoit la boîte du joueur), `Touches`, `GetBounds`, `GetSprites` virtuelles pures ; `GetEffect` (ce qui arrive quand on le touche, un choc par défaut)
│   │   │   ├── zapper.ixx # `Zapper` (barre fixe) et `RotatingZapper` (barre qui tourne, dérivée de `Zapper`) ; ses sprites : deux bornes et des morceaux d'éclair
│   │   │   ├── zapper.cpp
│   │   │   ├── missile.ixx # `Missile` : machine à états (`MissileState` : attente, alerte, cible bloquée, vol) ; son sprite : le fer à cheval en vol
│   │   │   ├── missile.cpp
│   │   │   ├── prop.ixx   # `Prop` : un obstacle du décor (`PropKind` : son image, sa taille, posé sur la piste ou accroché au plafond), toutes les sortes dans `Prop::kinds`
│   │   │   ├── prop.cpp
│   │   │   ├── item.ixx   # `Item` : un objet qui flotte (`ItemKind` : image animée, taille, effet) : la carotte dorée, la note dorée et le drone caméra du live
│   │   │   ├── item.cpp
│   │   │   ├── column.ixx # `Column` : une colonne du live qui pend du plafond, de longueur variable : un bout, un morceau répété, un autre bout (`ColumnKind`) ; la rampe de projecteurs (`Column::lightRig`) ; la toucher arrête le live
│   │   │   ├── column.cpp
│   │   │   ├── glowstick.ixx # `Glowstick` : un bâton lumineux lancé par la foule ; il attend la joueuse, puis vole en tournant le long d'un arc (`Throw` : départ, vitesse, gravité) ; le toucher arrête le live
│   │   │   └── glowstick.cpp
│   │   └── boss/          # Le combat contre la rivale : le boss, son QTE et les tirs
│   │       ├── boss.ixx   # Le boss : `Boss`, machine à états (`BossState` : attente, arrivée, vol face à la joueuse, fuite, chute KO, partie) ; où s'arrête la piste pour qu'elle arrive à 800 m au compteur (`firstMetres`), mètres bonus compris (`ArrivalX`), puis, pas battue, 500 m après sa fuite avec la vie qui lui reste (`ComeBack`, `returnMetres`) et combien de mètres avant ce retour (`MetresBeforeReturn`) ; la rivale entre par la droite, ondule, lance ses fers, se retourne une seule fois et s'enfuit en haut à droite, ou tombe KO sous l'écran (`GetSprite`), et « BOSS ! » s'annonce à son arrivée (`IsAnnouncing`) ; elle est là tant qu'elle est à l'écran (`IsPresent`), se bat 20 s (`IsFighting`) avec 100 % de vie (`maxHealth`, `GetHealth`) et une traînée des derniers dégâts (`GetTrail`) ; un coup la fait clignoter en blanc (`Hit`, visé à son corps : `GetTarget`), son fer qui touche l'héroïne (`LandHorseshoe`) lui rend 10 % et coûte à l'héroïne une de ses trois vies, qu'elle ne retrouve pas au retour de la rivale (`heroineLives`, `GetHeroineLives`), elle est battue à 0 % (`IsBeaten`) et annonce alors sa défaite pendant 3 s, même une fois tombée (`IsAnnouncingDefeat`, `defeatSeconds`), et lance un fer toutes les 3 s et après une suite ratée (`Update` rend le point de lancer, `throwEvery`) ; elle possède le QTE du combat (`GetQte`), et chaque suite de flèches réussie (`Type`) vaut 15 à 25 % selon la vitesse (`minDamage`, `maxDamage`)
│   │       ├── boss.cpp
│   │       ├── qte.ixx    # Le QTE du boss : `Qte` tire au hasard une suite de quatre flèches (`Arrow`) à taper dans l'ordre (`Press`) avant la fin de sa barre de temps (`GetTimeShare`), dit où en est chaque flèche (`MarkOf` : à taper, tapée, fausse), donne le résultat (`QteResult` : réussi ou raté) puis tire une nouvelle suite après une courte pause
│   │       ├── qte.cpp
│   │       ├── shot.ixx   # Les tirs du combat : `Shot` (`ShotKind` : carotte de l'héroïne ou fer à cheval de la rivale) ; la carotte file sur la rivale même quand elle bouge, le fer file tout droit vers la place de l'héroïne au lancer (`Update`), puis le tir éclate (`Burst`) et disparaît (`IsOver`)
│   │       └── shot.cpp
│   ├── platform/          # Raylib enveloppé : le module `raylib` et les ressources en RAII (fenêtre et clavier, textures, son) ; aucune règle du jeu
│   │   ├── raylib.ixx     # Module `raylib` : expose Raylib (seul #include de `src/`)
│   │   ├── window.ixx     # Fenêtre (touches Espace, Entrée, Échap, flèches, Z Q S D et T, lues à leur place sur un clavier AZERTY ; Échap ne ferme plus la fenêtre tout seul ; F11 passe en plein écran sans bordure : `ToggleFullscreen`), image dessinée (`Frame` : on dessine dans une texture à la taille du jeu, `GetCanvas`, puis elle est agrandie au centre de l'écran avec des bandes noires) et caméra (RAII), dossier du jeu (`ApplicationFolder`, où vit la sauvegarde) et chemin des fichiers de `assets/` (`AssetPath`)
│   │   ├── window.cpp
│   │   ├── texture.ixx    # `Texture` : une image chargée dans la carte graphique, qui en dessine une case (`DrawCentered` : centrée sur un point, à l'échelle du jeu), `Image` : une image lue en mémoire pour en tirer un masque (RAII toutes les deux), `LoadMasks`
│   │   ├── texture.cpp
│   │   ├── sound.ixx      # Son (RAII) : `AudioDevice` ouvre la carte son, `Sound` charge un son  ; `SoundEffects` possède les trois cris et en joue un au hasard
│   │   └── sound.cpp
│   └── view/              # Ce qu'on dessine : le `Renderer` lit le cœur sans le modifier et assemble ses parties, chacune possède ses images ; à la racine, le monde (décors et ce que suit la caméra)
│       ├── renderer.ixx   # `Renderer` dessine une partie dans l'ordre : décor de jour, puis de nuit selon la tombée de la nuit, puis du live selon son fondu (la danse suit les temps), plafond, obstacles, rivale, joueuse et tirs vus par la caméra, distance, compteur avant le retour de la rivale, annonce, vie du boss et QTE, tableau de résultats, voile et écran de pause ; ou le menu principal, ou l'écran des touches quand il est ouvert (`DrawMenu`), devant le décor de jour qui défile
│       ├── renderer.cpp
│       ├── backdrop.ixx   # `Backdrop` : un décor (`Scenery`) de quatre couches qui défilent en parallaxe, chacune une `ParallaxLayer` (image, vitesse, hauteur, nombre d'images d'animation), dessinées plus ou moins opaques
│       ├── backdrop.cpp
│       ├── sprite_sheets.ixx # `SpriteSheets` : les planches de la joueuse, de la rivale, des tirs et des obstacles, dessine un `Sprite` donné par le cœur
│       ├── sprite_sheets.cpp
│       ├── missile_effects.ixx # `MissileEffects` : panneau d'alerte qui clignote, cible bloquée, traînée de vitesse du missile
│       ├── missile_effects.cpp
│       ├── popups.ixx     # `Popups` : les « +5 m » dorés qui s'envolent et s'effacent quand on attrape une note
│       ├── popups.cpp
│       └── ui/            # Ce qui se dessine par-dessus le monde, hors caméra : HUD du combat, menu, touches, pause, tableau de fin
│           ├── boss_hud.ixx   # `BossHud` : la bannière « BOSS ! » qui clignote à l'arrivée de la rivale, « NIVEAU DEBLOQUE ! » qui clignote quand elle est battue si la partie débloque le niveau, sa barre de vie et la traînée des derniers dégâts à côté de son nom en haut à droite, et pendant le combat les touches du QTE (la prochaine à taper en orange) et leur barre de temps (rouge dans le dernier quart), sans cadre, au-dessus de l'héroïne ou sous ses pieds quand elle touche le plafond (`QteArea`), et ses trois cœurs en haut à gauche
│           ├── boss_hud.cpp
│           ├── menu_screen.ixx # `MenuScreen` : le menu principal, logo, cartes de niveau (la carte choisie en surbrillance, « BIENTÔT » sur un niveau débloqué pas encore prêt), aide des touches et record, lus dans la progression du joueur
│           ├── menu_screen.cpp
│           ├── controls_screen.ixx # `ControlsScreen` : l'écran des touches, titre « TOUCHES », tableau de toutes les touches du jeu et « ECHAP RETOUR »
│           ├── controls_screen.cpp
│           ├── pause_screen.ixx # `PauseScreen` : l'écran de pause, « PAUSE » et l'aide des touches
│           ├── pause_screen.cpp
│           ├── result_board.ixx # `ResultBoard` : tableau de fin « PERDU ! » avec la distance, le record, le bouton « REJOUER » et « ECHAP MENU », et au-dessus « NIVEAU DEBLOQUE ! » quand la partie a débloqué le niveau
│           └── result_board.cpp
└── tests/
    └── *.cpp             # Tests unitaires Catch2
```

Chaque module suit la compilation séparée du cours : le `.ixx` déclare, le `.cpp` contient le code.
`geometry.ixx`, `course.ixx`, `obstacle.ixx` et `raylib.ixx` n'ont pas de `.cpp` : ils déclarent des types, des constantes
ou, pour `raylib.ixx`, les fonctions de Raylib qu'il réexporte. Seuls `Ramp::At` et `world::MetresToPixels` font
un petit calcul, écrit directement dans `geometry.ixx`.

Chaque réglage du jeu est une constante rangée là où elle sert, pour qu'en changer un recompile le moins de
fichiers possible (avec les modules, modifier un `.ixx` recompile tous les fichiers qui l'importent) :

- un réglage lu par d'autres modules ou par les tests est une constante publique de sa classe, comme
  `Player::floorY`, `Missile::speed`, `Generator::barPause`, `Boss::firstMetres` ou `Game::timeStep` ;
- un réglage lu par un seul fichier est dans le namespace anonyme de ce `.cpp` : la gravité et le choc dans
  `player.cpp`, le placement des barres dans `generator.cpp`, le vol de la rivale dans `boss.cpp`, le
  décor et les messages dans `renderer.cpp`, le placement du tableau de fin dans `result_board.cpp`,
  celui du menu dans `menu_screen.cpp`, les cris dans `sound.cpp`.
  Le modifier ne recompile que ce fichier ;
- les dimensions du monde (taille de l'écran, murs, pixels par mètre), partagées par tout le jeu et presque
  jamais modifiées, sont dans `world`, dans `geometry.ixx`.

Un réglage qui évolue avec la difficulté est une rampe, comme `static constexpr Ramp barPause{.easy = 1.0f, .hard = 0.2f};`.
Les distances annoncées plus haut sont écrites en mètres, comptés depuis le départ comme le compteur :
`Player::startX + world::MetresToPixels(200.0f)` pour les barres tournantes, `world::MetresToPixels(1500.0f)`
pour la difficulté maximale.

Les fichiers de `src/`, `src/core/` (et ses sous-dossiers `menu/`, `level/`, `obstacles/`, `boss/`), `src/platform/`, `src/view/` (et son sous-dossier `ui/`) et `tests/`
sont détectés automatiquement.
Pour un nouveau sous-dossier de `src/`, l'ajouter dans les `file(GLOB …)` du `CMakeLists.txt`.

