# Colonie de fourmis

Simulation en C++17 de l'exploration, de la collecte de nourriture et de
l'évolution d'une colonie de fourmis sur une grille. Les ouvrières déposent
des phéromones au retour ; les pistes influencent leurs recherches suivantes.

L'objectif est d'observer comment une colonie découvre son environnement et
ramène de la nourriture. La simulation visualise les pistes, mais ne mesure
pas encore si elles correspondent aux chemins les plus courts.

## Sommaire

1. [Installation et lancement](#installation-et-lancement)
2. [Lire la simulation](#lire-la-simulation)
3. [Conception](#conception)
4. [Fonctionnement de la colonie](#fonctionnement-de-la-colonie)
5. [Paramètres de la simulation](#paramètres-de-la-simulation)
6. [Statistiques et tests](#statistiques-et-tests)
7. [Limites connues](#limites-connues)

## Installation et lancement

### Prérequis

- CMake 3.16 ou supérieur et compilateur compatible C++17.
- Pour la fenêtre graphique : **SFML 3**, avec les modules Graphics, Window et
  System, ainsi qu'un affichage X11 sous Linux.
- Gnuplot est facultatif pour visualiser les statistiques.

Attention : certaines distributions, notamment Ubuntu 24.04, proposent SFML
2 avec `libsfml-dev`. Vérifier la version avec `apt-cache policy libsfml-dev` ;
si nécessaire, installer SFML 3 en suivant le
[guide officiel](https://www.sfml-dev.org/tutorials/3.0/getting-started/linux/).

### Version graphique

Depuis la racine du dépôt :

```sh
cmake -S . -B build -DANTS_WITH_SFML=ON
cmake --build build
./build/ants_colony
```

Si SFML 3 est installé dans un répertoire non standard, ajouter
`-DCMAKE_PREFIX_PATH=/chemin/vers/sfml` à la commande de configuration. Pour
une installation statique de SFML, ajouter aussi `-DSFML_STATIC_LIBRARIES=ON`.

### Version terminal

Sans SFML, désactiver l'interface graphique lors de la configuration :

```sh
cmake -S . -B build -DANTS_WITH_SFML=OFF
cmake --build build
./build/ants_colony
```

La version terminal affiche un aperçu initial et un aperçu final, plutôt
qu'une animation. Pour revenir à la version graphique dans le même répertoire
de compilation, reconfigurer avec `-DANTS_WITH_SFML=ON`, puis recompiler.

## Lire la simulation

Un tour correspond à **une heure simulée**. La fenêtre vise environ 200 heures
simulées par seconde, selon les performances de la machine. La simulation se
termine à la mort de la reine ou après dix ans simulés ; la fenêtre reste
ouverte à la fin. **Espace** met en pause et fermer la fenêtre arrête
l'exécution.

| Élément | Affichage graphique |
| --- | --- |
| Colonie / reine | Brun / magenta |
| Éclaireuse | Bleu |
| Ouvrière | Orange, ou jaune lorsqu'elle transporte de la nourriture |
| Soldat | Rouge |
| Case inexplorée / explorée | Gris / vert pâle pour une case libre |
| Nourriture / obstacle | Vert / gris foncé, assombri si inexploré |
| Piste de phéromones | Case libre d'autant plus sombre que son niveau est élevé |

Plusieurs fourmis sur une même case peuvent se masquer. Dans le terminal,
`C` désigne la colonie, `$` la nourriture, `#` un obstacle et `~` une piste
visible ; l'aperçu réduit peut regrouper plusieurs cases. La graine aléatoire
utilisée est affichée au démarrage.

> **Attention :** chaque lancement réinitialise `assets/evolution.txt`.
> Sauvegarder ce fichier avant de relancer le programme pour conserver les
> données précédentes.

## Conception

Les sources sont organisées dans `include/`, `src/` et `test/`. La classe
`Simulation` gère les tours, les naissances et la population ; `Terrain`
contient la grille. Les comportements d'alimentation et de déplacement sont
injectables pour faciliter leur remplacement et les tests.

| Répertoire | Responsabilité |
| --- | --- |
| [`include/ants/`](include/ants/) | Déclarations des classes et constantes |
| [`src/domain/`](src/domain/) | Types de fourmis et comportements communs |
| [`src/simulation/`](src/simulation/) | Terrain, déplacements, recherche et affichages |
| [`src/handler/`](src/handler/) | Écriture des statistiques |
| [`src/app/`](src/app/) | Initialisation et lancement de la simulation |
| [`test/`](test/) | Tests du domaine, du terrain et de la simulation |
| [`assets/`](assets/) | Fichier de données et scripts Gnuplot |

La population est stockée sous forme de `std::unique_ptr<Ant>` : la simulation
manipule les différents types par leur classe de base tout en gérant
automatiquement leur durée de vie. Le diagramme ci-dessous présente les
principales classes ; il ne détaille pas tous leurs attributs ni toutes leurs
méthodes.

### Diagramme de classes

```mermaid
classDiagram
    class Simulation {
        -Terrain terrain
        -Queen queen
        -vector~unique_ptr~Ant~~ ants
        -double foodStock
        -int larvae
        -int hours
        +playTurn()
        +finished() bool
        +dumpGnuplot()
    }
    class Terrain {
        -vector~vector~Cell~~ cells
        +generate()
        +growColony(cells)
        +evaporateAndDiffusePheromones()
    }
    class Cell {
        -CellType type
        -int food
        -double pheromones
        -bool explored
        +addPheromones(amount)
    }
    class Ant {
        <<abstract>>
        -Position position
        -int age
        -AntBehaviors behaviors
        +act()*
        +eat(foodStock)
        +move(destination)
    }
    class Queen {
        +layLarvae() int
    }
    class Worker {
        -double pheromoneReserve
        -vector~Position~ path
        +search(destination)
        +takeFood(availableFood)
        +dropPheromone() double
        +bringBackFood(foodStock)
    }
    class Scout {
        +explore(destination)
    }
    class Soldier {
        +attack(slaver) bool
    }
    class SlaveMaster {
        +stealLarvae(availableLarvae)
    }
    class AntBehaviors
    class EatingBehavior {
        <<interface>>
    }
    class MovingBehavior {
        <<interface>>
    }
    class FileManager
    class Display
    class SfmlDisplay
    Simulation *-- Terrain
    Simulation *-- Queen
    Simulation *-- "0..*" Ant
    Simulation *-- FileManager
    Terrain *-- "*" Cell
    Ant *-- AntBehaviors
    AntBehaviors o-- EatingBehavior
    AntBehaviors o-- MovingBehavior
    Ant <|-- Queen
    Ant <|-- Worker
    Ant <|-- Soldier
    Ant <|-- SlaveMaster
    Worker <|-- Scout
    Display ..> Terrain
    SfmlDisplay ..> Simulation
```

## Fonctionnement de la colonie

### Terrain et déroulement d'un tour

Le terrain est une matrice de **211 × 201 cases**, dont le centre accueille la
reine et la première case de colonie. La génération place aléatoirement :

- des obstacles couvrant environ 30 % du terrain, construits en groupes
  reliés par leurs côtés ;
- deux grands stocks de 100 000 unités chacun, répartis chacun sur cinq cases
  près des bords supérieur et inférieur ;
- de petits stocks isolés de 10 unités, sur environ 0,02 % des cases.

Les déplacements utilisent les huit cases voisines. Une fourmi ne peut pas
entrer dans un obstacle ni dans une case ayant atteint sa capacité de
déplacement : 12 individus pour une case ordinaire et 100 pour une case de
colonie. Les naissances sont traitées séparément de ce contrôle.

À chaque heure, les éclaireuses majeures se déplacent, puis les ouvrières
majeures recherchent de la nourriture ou rentrent. Toutes les 24 heures, la
simulation met à jour les phéromones, l'alimentation, l'âge et les
naissances. La colonie cherche alors à s'étendre sur des cases libres
adjacentes, avec un objectif d'une case pour 100 individus.

### Reine et naissance

```mermaid
sequenceDiagram
    participant S as Simulation
    participant R as Reine
    Note over S,R: À la fin de chaque journée
    S->>R: Consommer de la nourriture et vieillir
    alt Reine morte
        S->>S: Arrêter la simulation
    else Reine vivante
        S->>S: Faire éclore les larves existantes
        S->>R: Pondre si la ponte est autorisée
        R-->>S: Deux larves ou aucune
    end
```

La première fourmi créée est une éclaireuse. Les suivantes sont tirées avec
80 % de chances d'être ouvrières, 15 % soldats et 5 % éclaireuses. Les
larves pondues éclosent à la fin de la journée suivante. Chaque jour, la
reine consomme 0,01 unité de nourriture et les autres fourmis de la colonie
0,001 unité chacune. La reine peut vivre jusqu'à dix ans, les autres fourmis
jusqu'à un an ; une fourmi de la colonie qui ne peut pas s'alimenter meurt.

### Exploration par une éclaireuse

```mermaid
sequenceDiagram
    participant S as Simulation
    participant E as Éclaireuse
    participant T as Terrain
    S->>E: Vérifier la maturité
    opt Éclaireuse majeure et case accessible
        S->>T: Choisir une case voisine libre au hasard
        S->>E: Déplacer
        S->>T: Marquer la case comme explorée
    end
```

Les éclaireuses deviennent majeures après deux jours et les ouvrières après
quinze jours. Les ouvrières cherchent la nourriture uniquement dans les cases
déjà explorées. Les éclaireuses choisissent aléatoirement une case voisine
accessible et marquent la destination comme explorée ; elles peuvent ainsi
ouvrir progressivement de nouvelles zones aux ouvrières.

### Collecte par une ouvrière

```mermaid
sequenceDiagram
    participant S as Simulation
    participant O as Ouvrière
    participant T as Terrain
    loop Recherche sur les cases explorées
        S->>T: Examiner les cases voisines accessibles
        S->>O: Choisir une direction et mémoriser le chemin
    end
    S->>O: Prendre une unité de nourriture
    loop Retour vers la colonie
        S->>T: Déposer des phéromones sur la case quittée
        S->>O: Revenir par le chemin mémorisé
    end
    S->>O: Déposer la nourriture et remplir la réserve
    Note over S,T: Chaque jour, évaporation puis diffusion
```

À l'aller, l'ouvrière mémorise son trajet et prend au maximum une unité de
nourriture. Si elle trouve une case accessible et non encore présente dans son
chemin dont le niveau de phéromones dépasse celui de sa case actuelle, elle
choisit la plus chargée avec une probabilité de 90 % ; dans les 10 % restants,
elle choisit une case accessible au hasard. Sans piste plus forte, elle
privilégie sa direction courante, puis une autre case, et ne fait demi-tour
que si nécessaire.

Au retour, elle suit son chemin mémorisé ou entre directement dans une case de
colonie voisine accessible. Elle dépose sur chaque case quittée une dose égale
à **5 % de sa réserve restante** : avec une réserve initiale de 500, les
premiers dépôts sont donc de 25 puis 23,75 unités. Le dépôt de nourriture
reconstitue sa réserve. Si l'ouvrière meurt en portant de la nourriture,
celle-ci est laissée sur place ou ajoutée au stock si elle est dans la
colonie.

Chaque jour, les niveaux perdent **10 %** par évaporation ; **0,2 % du reste**
est ensuite partagé entre les cases voisines accessibles. Le calcul utilise
une seconde grille afin que la diffusion ne dépende pas de l'ordre de parcours
des cases. Les niveaux sont plafonnés à 1 000 et les valeurs inférieures à
0,01 sont remises à zéro.

### Soldats et esclavagistes

Les diagrammes suivants décrivent les **comportements prévus** par le sujet,
pas une simulation complète actuellement opérationnelle :

```mermaid
sequenceDiagram
    participant S as Soldat
    participant T as Terrain
    participant E as Esclavagiste
    loop Patrouille prévue
        S->>T: Se déplacer dans la zone explorée
        opt Rencontre avec un ennemi
            S->>E: Tenter une attaque
        end
    end
    Note over S,T: Retour prévu au centre tous les 100 jours
```

```mermaid
sequenceDiagram
    participant E as Esclavagiste
    participant T as Terrain
    participant C as Colonie
    E->>T: Entrer par un coin
    E->>C: Rejoindre la colonie et voler des larves
    E->>T: Retourner vers l'extérieur avec les larves
    Note over E,C: Apparition et trajet non intégrés actuellement
```

## Paramètres de la simulation

Les paramètres sont définis dans
[`include/ants/constants.hpp`](include/ants/constants.hpp). Pour les modifier,
éditer ce fichier, puis recompiler avec `cmake --build build` avant de lancer
le programme. Les valeurs ci-dessous sont celles du code actuel.

### Terrain et nourriture

| Constante | Valeur | Rôle |
| --- | --- | --- |
| `terrainWidth`, `terrainHeight` | 211, 201 | Dimensions de la grille |
| `cellCapacity`, `colonyCellCapacity` | 12, 100 | Capacités utilisées pour les déplacements |
| `antsPerColonyCell` | 100 | Nombre d'individus par case visée pour l'extension |
| `obstacleCoverage` | 0,30 | Part de la surface couverte par les obstacles |
| `obstacleSizeThresholds` | 50, 80, 90, 95, 99, 100 | Seuils cumulés de tirage des tailles de groupes, de 1 à 6 cases |
| `smallFoodCoverage` | 0,0002 | Part de la surface réservée aux petits stocks, soit 0,02 % |
| `smallFoodStock` | 10 | Unités de nourriture par petit stock |
| `largeFoodStock` | 100 000 | Unités de nourriture par grand stock |
| `largeFoodCells` | 5 | Nombre de cases par grand stock |
| `largeFoodPerCell` | `largeFoodStock / largeFoodCells` | Nourriture par case d'un grand stock |
| `initialFoodStock` | 200 | Stock initial de la colonie |

Les dimensions doivent être impaires et, pour la génération, au moins égales à
5 × 7. La forme actuelle des grands stocks impose `largeFoodCells = 5`.
`largeFoodPerCell` utilise une division entière.

### Temps et population

| Constante | Valeur | Rôle |
| --- | --- | --- |
| `hoursPerDay` | 24 | Nombre de tours par jour simulé |
| `simulationHourSeconds` | 0,005 | Durée visée d'une heure simulée dans la fenêtre, en secondes réelles |
| `antLifeDays`, `queenLifeDays` | 365, 3 650 | Durées de vie maximales, en jours |
| `workerMaturityDays`, `scoutMaturityDays` | 15, 2 | Âge de maturité des ouvrières et éclaireuses, en jours |
| `queenDailyFood`, `antDailyFood` | 0,01, 0,001 | Nourriture consommée par jour par la reine et par une autre fourmi |
| `larvaePerDay` | 2 | Larves pondues par jour lorsque la ponte est autorisée |
| `workerBirthPercent`, `soldierBirthPercent` | 80, 15 | Probabilités de naissance en pourcentage ; le reste correspond aux éclaireuses |
| `percent` | 100 | Base utilisée pour les tirages en pourcentage |

La première fourmi reste une éclaireuse, indépendamment des probabilités.
Les constantes `slaveDaysWithoutFood = 10` et `maxStolenLarvae = 2` existent
pour les esclavagistes, dont le comportement complet n'est pas encore intégré
à la simulation.

### Phéromones

| Constante | Valeur | Rôle |
| --- | --- | --- |
| `workerPheromoneReserve` | 500 | Réserve d'une ouvrière, reconstituée à la livraison |
| `pheromoneMax` | 1 000 | Niveau maximal par case |
| `pheromoneDropRatio` | 0,05 | Part de la réserve restante déposée à chaque étape du retour |
| `pheromoneEvaporationRate` | 0,10 | Part évaporée chaque jour |
| `pheromoneDiffusionRate` | 0,002 | Part du niveau restant diffusée chaque jour, soit 0,2 % |
| `pheromoneMinimum` | 0,01 | Seuil sous lequel un niveau est remis à zéro |
| `followPheromonePercent` | 90 | Probabilité en pourcentage de suivre la piste la plus forte admissible |

## Statistiques et tests

### Visualiser les données

Le programme écrit une ligne par journée simulée dans
`assets/evolution.txt`, relativement au répertoire
depuis lequel il est lancé. Les colonnes sont, dans l'ordre :

| Colonne | Contenu |
| --- | --- |
| `Day` | Jour simulé |
| `Scouts` | Nombre d'éclaireuses |
| `Soldiers` | Nombre de soldats |
| `Workers` | Nombre d'ouvrières |
| `FoodStock` | Stock de nourriture de la colonie |

Exemples de courbes obtenues lors d'une simulation :

**Évolution de la population**

![Évolution du nombre d'éclaireuses, de soldats et d'ouvrières](doc/ants.svg)

**Évolution du stock de nourriture**

![Évolution du stock de nourriture de la colonie](doc/food.svg)

Ces graphiques sont des exemples enregistrés ; ils ne sont pas mis à jour
automatiquement lors d'une nouvelle simulation.

Pour afficher les courbes avec Gnuplot, après avoir lancé le programme depuis
la racine du dépôt :

```sh
cd assets
gnuplot -persist ants.gnuplot
gnuplot -persist food.gnuplot
```

### Exécuter les tests

Après compilation, les tests de la configuration courante s'exécutent avec :

```sh
ctest --test-dir build --output-on-failure
```

Les suites `ants_domain_tests`, `terrain_tests` et `simulation_tests` couvrent
notamment le cycle de vie, la génération du terrain, les phéromones et la
collecte. Elles vérifient des comportements ciblés, mais ne démontrent pas
l'optimalité des trajets ni l'absence de défauts dans tous les cas.

## Limites connues

- Les classes de soldats et d'esclavagistes ont des méthodes élémentaires,
  mais leurs patrouilles, apparitions et combats ne sont pas intégrés à la
  boucle de simulation.
- Le stock initial est de 200 unités et l'évaporation de 10 % par jour ; le
  sujet demande respectivement 2 unités et 5 %.
- Le journal est quotidien plutôt qu'horaire, et la graine affichée ne peut
  pas être imposée au lancement. Les paramètres principaux sont dans
  [`include/ants/constants.hpp`](include/ants/constants.hpp) ; les modifier
  nécessite de recompiler.
- La génération ne garantit pas que tous les stocks soient accessibles.
  L'extension de la colonie peut aussi s'arrêter faute de case libre adjacente.
- Le fichier de statistiques est écrit relativement au répertoire courant et
  une erreur d'ouverture n'est pas signalée.


Les diagrammes Mermaid d'origine restent disponibles dans
[`doc/diagrammes/`](doc/diagrammes/) ; certains décrivent des fonctionnalités
envisagées plutôt que celles déjà intégrées.
