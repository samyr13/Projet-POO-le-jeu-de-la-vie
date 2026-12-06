# Jeu de la vie – Projet POO

Projet de C++ réalisé en binôme dans le cadre du bloc Programmation Orientée Objet (CPI A2, CESI).
Le but est de coder le jeu de la vie de John Conway en C++ en s'appuyant au maximum sur la POO : classes, héritage, polymorphisme, principes SOLID… L'affichage graphique se fait avec SFML.

## Le principe

On a une grille 2D de cellules, chacune est soit vivante soit morte. À chaque tour, on regarde les 8 voisines de chaque cellule :

- une cellule morte avec exactement 3 voisines vivantes devient vivante ;
- une cellule vivante avec 2 ou 3 voisines vivantes reste en vie, sinon elle meurt.

La simulation s'arrête quand la grille ne bouge plus ou quand on atteint le nombre d'itérations max.

## Fichier d'entrée

Le programme prend en paramètre un fichier texte. La première ligne donne le nombre de lignes et de colonnes, puis on a la grille avec des 0 (morte) et des 1 (vivante) :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

## Les deux modes

- **Console** : le programme calcule les `n` premières itérations. Chaque génération est affichée dans le terminal (`#` pour une cellule vivante, `.` pour une morte) et écrite dans un fichier au même format que l'entrée. Les fichiers sont rangés dans un dossier `<nom_du_fichier>_out` (par exemple `planeur_out/generation_0.txt`, `generation_1.txt`…).
- **Graphique** : la grille s'affiche dans une fenêtre SFML et la simulation démarre direct. La flèche du haut accélère, celle du bas ralentit. Quand la grille est stable ou que le maximum est atteint, la fenêtre reste ouverte sur la dernière génération.

Dans les deux cas, la simulation s'arrête dès que la grille ne change plus.

## Compiler et lancer

Il faut SFML d'installé :
```bash
sudo apt-get install libsfml-dev
```

Ensuite :
```bash
make
./jeu_de_la_vie exemples/planeur.txt
```

Le programme demande ensuite si la grille est torique (o/n), le mode (1 console, 2 graphique) puis le nombre maximum d'itérations. Sans fichier en paramètre, il demande le chemin au début.

Pour lancer les tests unitaires :
```bash
./jeu_de_la_vie --test
```

Des grilles prêtes à l'emploi sont dans `exemples/` : `planeur.txt`, `clignotant.txt`, `bloc.txt`.

## Organisation du code

```
etats/        Etat (interface), Vivante, Morte
regles/       Regle (interface), RegleConway
jeu/          Cellule, Grille, Jeu
fichiers/     GestionFichiers, ErreurFichier
affichage/    Mode (classe abstraite), ModeConsole, ModeGraphique
tests/        Tests (tests unitaires)
exemples/     grilles de départ et grilles attendues par les tests
diagrammes/   diagrammes UML (classes, activité, séquence)
main.cpp      lecture des arguments, chargement, choix du mode
```

Tout le code est dans le namespace `jdv`. Les diagrammes sont faits avec draw.io, et une copie en Mermaid s'affiche directement sur GitHub dans [diagrammes/](diagrammes/).

## Architecture

Le programme est découpé en trois parties qui ne se mélangent pas : la logique du jeu, la gestion des fichiers et l'affichage.

### La logique du jeu

- **Cellule** garde un pointeur vers son état. Elle ne sait pas elle-même comment évoluer, elle demande à son état.
- **Etat** est une interface avec deux méthodes : `estVivant()` et `suivant(voisines, regle)`. **Vivante** et **Morte** l'implémentent. Chacune est un singleton : il n'existe qu'un objet `Vivante` et qu'un objet `Morte` pour tout le programme, et toutes les cellules pointent vers l'un des deux. Le constructeur est privé et la copie est supprimée pour garantir ça.
- **Regle** est une interface avec `naissance(voisines)` et `survie(voisines)`. **RegleConway** applique les règles de Conway (naissance à 3 voisines, survie à 2 ou 3). Une cellule vivante demande à la règle si elle survit, une cellule morte si elle naît.
- **Grille** possède ses cellules (`vector<vector<Cellule>>`). Elle compte les voisines vivantes d'une case : en grille normale, ce qui sort de la grille est ignoré ; en grille torique, les bords opposés se touchent, et l'opérateur `==` permet de comparer deux grilles. Comme les états sont des singletons, il suffit de comparer les adresses.
- **Jeu** possède sa grille et garde une référence vers la règle, sans la posséder. `avancer()` calcule la génération suivante dans une deuxième grille, pour que toutes les cellules changent en même temps à partir de la même génération. Elle renvoie `false` quand la nouvelle grille est identique à l'ancienne, c'est-à-dire quand le jeu est stable.

### Les fichiers

- **GestionFichiers** a deux méthodes statiques : `charger` lit un fichier et renvoie une `Grille`, `sauvegarder` écrit une grille dans un fichier.
- **ErreurFichier** hérite de `std::runtime_error`. Elle est lancée quand un fichier est introuvable ou mal formé (mauvaises dimensions, valeur autre que 0 ou 1, cellules manquantes ou en trop) et elle est attrapée dans le `main`, qui affiche le message au lieu de planter.

### L'affichage

- **Mode** est une classe abstraite avec la méthode `executer(Jeu&)` et le nombre maximum d'itérations.
- **ModeConsole** crée le dossier `<nom>_out`, puis à chaque génération affiche la grille dans le terminal et la sauvegarde avec `GestionFichiers`.
- **ModeGraphique** ouvre une fenêtre SFML. Un `sf::Clock` décide quand avancer, ce qui permet de régler la vitesse sans bloquer la fenêtre.

Les modes ne font qu'utiliser `Jeu`. La logique du jeu ne connaît rien de l'affichage, ce qui permet de la tester sans fenêtre et d'ajouter un autre mode sans y toucher.

### Le main

Le `main` lit les arguments, charge la grille, crée la `RegleConway` et le `Jeu`, puis crée le mode choisi dans un `std::unique_ptr<Mode>`. L'appel `mode->executer(jeu)` lance la bonne version grâce au polymorphisme.

## Choix de conception

- **Polymorphisme d'héritage** à trois endroits : les états, les règles et les modes. Pour ajouter une règle, un type de cellule ou un mode, on écrit une nouvelle classe fille sans modifier `Jeu` ni `Grille`.
- **Singleton** pour `Vivante` et `Morte` : pas un objet par cellule, et une comparaison de grilles très simple.
- **Encapsulation** : tous les attributs sont privés. Par exemple, `lignes` et `colonnes` n'ont que des getters, la taille d'une grille ne peut pas changer après sa création.
- **Composition et agrégation** : `Jeu` possède sa `Grille`, qui possède ses `Cellule`. `Jeu` utilise la `Regle` sans la posséder.
- **Exceptions** : les erreurs de fichier remontent jusqu'au `main` avec `ErreurFichier`.

## Tests

`./jeu_de_la_vie --test` lance la classe `Tests`. Elle utilise la classe de tests unitaires vue dans la boucle 3 (`tests/UI_test.h`) : `test::printResult` affiche `[OK]` ou `[FAIL]` pour chaque test et compte les résultats. Trois choses sont vérifiées :

- **la règle de Conway** : naissance avec 3 voisines, survie avec 2 ou 3, mort avec 1 ou 4 ;
- **les états** : une `Vivante` ou une `Morte` renvoie le bon état suivant selon son nombre de voisines ;
- **la grille torique** : le coin d'une grille torique voit les cellules du coin opposé, et le planeur revient à sa place après 60 itérations sur une grille 15×15 ;
- **la grille à une itération t** : la fonction `testerIterations(depart, attendue, n)` crée un jeu à partir de la grille de départ, le fait avancer `n` fois et compare le résultat avec la grille attendue. Le clignotant après 1 itération doit donner `exemples/clignotant_1.txt`, le planeur après 4 itérations `exemples/planeur_4.txt`.

## Bonus 

- ✅ **grille torique** : les bords opposés se touchent, comme sur un donut. `setTorique(true)` change seulement le calcul des voisines : les coordonnées qui sortent de la grille sont ramenées de l'autre côté avec un modulo, `(position + taille) % taille`.
- cellules obstacles qui ne changent jamais d'état
- ajout de motifs pré-faits au clavier pendant l'exécution
- calcul des générations en parallèle

## Auteurs

- Samy Rachad
- Rémy HAMOUM
