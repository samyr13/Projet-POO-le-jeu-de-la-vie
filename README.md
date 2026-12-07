<p align="center">
  <img src="livrable1/titre.svg" alt="Jeu de la vie" width="100%">
</p>

Projet C++ fait en binôme pour le bloc Programmation Orientée Objet (CPI A2, CESI).
On devait coder le jeu de la vie de Conway en utilisant le plus possible la POO (classes, héritage, polymorphisme, SOLID). La partie graphique est faite avec SFML.

## Le principe

La grille est remplie de cellules vivantes ou mortes. À chaque tour, on compte les 8 voisines de chaque cellule :

- une cellule morte qui a exactement 3 voisines vivantes naît ;
- une cellule vivante qui a 2 ou 3 voisines vivantes survit, sinon elle meurt.

La simulation s'arrête quand plus rien ne bouge ou quand on a atteint le nombre d'itérations demandé.

## Le fichier de départ

On donne au programme un fichier texte. La première ligne contient le nombre de lignes puis le nombre de colonnes, ensuite vient la grille avec des 0 pour les cellules mortes et des 1 pour les vivantes. Pour le bonus des obstacles, on peut aussi mettre 2 pour un obstacle mort et 3 pour un obstacle vivant :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Il y a quelques grilles toutes prêtes dans `exemples/` : `planeur.txt`, `clignotant.txt`, `bloc.txt`, `obstacles.txt` (la petite grille des tests) et `obstacle.txt` (un planeur qui croise des obstacles).

## Compiler et lancer

Il faut avoir SFML :
```bash
sudo apt-get install libsfml-dev
```

Puis :
```bash
make
./jeu_de_la_vie exemples/planeur.txt
```

Le programme pose ensuite plusieurs questions : si on veut une grille torique (o/n), quel mode on veut (1 pour la console, 2 pour le graphique) et le nombre maximum d'itérations. En mode graphique, il demande aussi le délai entre deux générations, en millisecondes. Si on ne met pas de fichier dans la commande, il demande le chemin au début.

Pour les tests unitaires :
```bash
./jeu_de_la_vie --test
```

## Les deux modes

En mode console, chaque génération s'affiche dans le terminal avec les mêmes chiffres que dans le fichier de départ (0 pour une cellule morte, 1 pour une vivante, 2 pour un obstacle mort et 3 pour un obstacle vivant) et elle est aussi enregistrée dans un fichier, au même format que le fichier de départ. Les fichiers vont dans un dossier qui porte le nom du fichier de départ suivi de `_out`, par exemple `planeur_out/generation_0.txt`, `generation_1.txt`, etc.

En mode graphique, la grille s'affiche dans une fenêtre avec un quadrillage gris clair (cellules vivantes en noir, obstacles vivants en rouge, obstacles morts en gris) et la simulation se lance toute seule, avec le délai choisi au lancement entre deux générations. Pendant la simulation, la flèche du haut accélère (50 ms de moins, jusqu'à 50 ms minimum) et la flèche du bas ralentit (50 ms de plus). À la fin, la fenêtre reste ouverte sur la dernière génération jusqu'à ce qu'on la ferme.

## Organisation du code

Les `.h` sont dans `include/` et les `.cpp` dans `src/`. Des deux côtés, on retrouve les mêmes sous-dossiers, un par partie du programme :

```
etats/        Etat (classe abstraite), Vivante, Morte, ObstacleVivant, ObstacleMort
regles/       Regle (interface), RegleConway
jeu/          Cellule, Grille, Jeu
fichiers/     GestionFichiers, ErreurFichier
affichage/    Mode (classe abstraite), ModeConsole, ModeGraphique
tests/        Tests et la classe de tests de la boucle 3
```

À côté :

```
src/main.cpp  arguments, chargement du fichier et choix du mode
exemples/     grilles de départ et grilles attendues pour les tests
livrable1/    livrable 1 : le PDF, les diagrammes UML (classes, activité, séquence) et l'environnement de développement
```

Par exemple, la classe `Grille` est déclarée dans `include/jeu/Grille.h` et codée dans `src/jeu/Grille.cpp`. Tout le code est dans le namespace `jdv`. On a fait les diagrammes sur draw.io, et on en a mis une copie en Mermaid dans [livrable1/](livrable1/) pour qu'ils s'affichent sur GitHub.

## Architecture

On a séparé le programme en trois parties : la logique du jeu, les fichiers et l'affichage. Aucune ne dépend de l'affichage, ce qui nous permet de tester le jeu sans ouvrir de fenêtre.

### La logique du jeu

Une `Cellule` ne stocke pas un booléen mais un pointeur vers son état. Quand il faut savoir ce qu'elle devient, c'est son état qui décide.

`Etat` est une classe abstraite avec deux méthodes virtuelles pures, `estVivant()` et `suivant(voisines, regle)`, et une méthode `estObstacle()` qui renvoie `false` par défaut. Elle a quatre classes filles : `Vivante`, `Morte`, et les deux obstacles du bonus. Ce sont des singletons : il n'y a qu'un seul objet de chaque dans tout le programme, et toutes les cellules pointent vers l'un d'eux. Pour être sûr qu'on ne puisse pas en créer d'autres, le constructeur est privé et la copie est supprimée.

`Regle` est aussi une interface, avec `naissance(voisines)` et `survie(voisines)`. `RegleConway` contient les règles classiques. Une cellule vivante demande à la règle si elle survit, une cellule morte si elle naît.

`Grille` contient les cellules dans un `vector<vector<Cellule>>`. C'est elle qui compte les voisines vivantes d'une case. Normalement les cases en dehors de la grille sont ignorées, mais si la grille est torique on repasse de l'autre côté. On peut aussi comparer deux grilles avec `==` : comme les états sont des singletons, il suffit de comparer les adresses.

`Jeu` a sa propre copie de la grille et une référence vers la règle (il s'en sert mais ne la possède pas). Dans `avancer()`, on calcule la génération suivante dans une deuxième grille, comme ça toutes les cellules sont calculées à partir de la même génération. La méthode renvoie `false` si la nouvelle grille est la même que l'ancienne, ce qui veut dire que le jeu est stable.

### Les fichiers

`GestionFichiers` a deux méthodes statiques : `charger` lit un fichier et renvoie une `Grille`, `sauvegarder` fait l'inverse.

Si le fichier n'existe pas ou qu'il est mal écrit (mauvaises dimensions, autre chose que 0, 1, 2 ou 3, cellules en trop ou en moins), on lance une `ErreurFichier`, qui hérite de `std::runtime_error`. Elle est attrapée dans le `main`, qui affiche le message au lieu de planter.

### L'affichage

`Mode` est une classe abstraite qui garde le nombre maximum d'itérations et déclare `executer(Jeu&)`.

`ModeConsole` crée le dossier `_out`, puis à chaque génération il affiche la grille et la sauvegarde avec `GestionFichiers`.

`ModeGraphique` ouvre une fenêtre SFML. Le délai demandé dans le terminal est passé à son constructeur. On utilise un `sf::Clock` pour savoir quand passer à la génération suivante, comme ça la fenêtre ne se bloque pas pendant l'attente.

### Le main

Le `main` lit les arguments, charge la grille, crée la `RegleConway` et le `Jeu`, puis le mode choisi dans un `std::unique_ptr<Mode>`. Quand on appelle `mode->executer(jeu)`, c'est la version du bon mode qui s'exécute grâce au polymorphisme.

## Nos choix

On utilise le polymorphisme à trois endroits : les états, les règles et les modes. Si on veut ajouter une règle, un type de cellule ou un mode, il suffit d'écrire une nouvelle classe fille, sans toucher à `Jeu` ni à `Grille`.

On a choisi le singleton pour les états pour ne pas créer un objet par cellule, et parce que ça rend la comparaison des grilles très simple.

Les attributs sont privés, sauf `maxIterations` dans `Mode`, qui est protégé pour que `ModeConsole` et `ModeGraphique` puissent s'en servir. Par exemple, `lignes` et `colonnes` ont des getters mais pas de setters, donc la taille d'une grille ne peut plus changer une fois qu'elle est créée.

`Jeu` possède sa `Grille`, qui possède ses cellules (composition). Par contre `Jeu` utilise la `Regle` sans la posséder (agrégation).

## Tests

`./jeu_de_la_vie --test` lance la classe `Tests`. On a repris la classe de tests unitaires de la boucle 3 (`include/tests/UI_test.h`) : `test::printResult` affiche `[OK]` ou `[FAIL]` et compte les résultats.

On vérifie :

- la règle de Conway : une cellule naît avec 3 voisines, survit avec 2 ou 3, meurt avec 1 ou 4 ;
- les états : `Vivante` et `Morte` renvoient le bon état suivant ;
- la grille à une itération t, avec `testerIterations(depart, attendue, n)` qui fait avancer un jeu `n` fois et compare le résultat avec la grille attendue. Le clignotant après 1 itération doit donner `exemples/clignotant_1.txt`, et le planeur après 4 itérations `exemples/planeur_4.txt` ;
- la grille torique : le coin de la grille voit bien les cellules du coin opposé, et sur une grille 15×15 le planeur revient à sa place au bout de 60 itérations ;
- les obstacles : ils restent dans le même état quelles que soient leurs voisines, un obstacle vivant compte comme une voisine vivante, et `exemples/obstacles.txt` après 1 itération doit donner `exemples/obstacles_1.txt`.

## Bonus

On a fait deux bonus.

- la grille torique. Les bords opposés se touchent, un peu comme sur un donut. `setTorique(true)` ne change que le calcul des voisines : une coordonnée qui sort de la grille est ramenée de l'autre côté avec `(position + taille) % taille`.

- les cellules obstacles, qui ne changent jamais d'état. Ce sont deux nouvelles classes filles d'`Etat`, `ObstacleVivant` et `ObstacleMort`, dont la méthode `suivant` se renvoie elle-même. Un obstacle vivant compte quand même comme une voisine vivante, et un obstacle mort empêche une naissance à sa place. On n'a pas eu à modifier `Jeu` ni `Grille` : il a suffi d'ajouter les deux classes, puis de gérer les valeurs 2 et 3 dans les fichiers et leur affichage.

On n'a pas fait l'ajout de motifs au clavier ni le calcul des générations en parallèle.

## Auteurs

- Samy Rachad
- Rémy HAMOUM
