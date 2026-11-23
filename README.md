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

- **Console** : le programme calcule les `n` premières itérations et écrit chaque état dans un fichier, au même format que l'entrée. Les fichiers sont rangés dans un dossier `<nom_du_fichier>_out`.
- **Graphique** : la grille s'affiche dans une fenêtre SFML et la simulation démarre direct. On peut régler la vitesse entre deux itérations.

## Compiler et lancer

Il faut SFML d'installé :
```bash
sudo apt-get install libsfml-dev
```

Ensuite :
```bash
make
./main chemin/vers/fichier.txt
```

## Bonus 

- grille torique (les bords se rejoignent)
- cellules obstacles qui ne changent jamais d'état
- ajout de motifs pré-faits au clavier pendant l'exécution
- calcul des générations en parallèle

## Auteurs

- Samy Rachad
- Rémy HAMOUM
