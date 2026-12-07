# Livrable 1 - Conception

Ce dossier contient le livrable 1 du projet : le diagramme de classes, le diagramme d'activité, le diagramme de séquence et notre environnement de développement (partie 5).

Le livrable à rendre est le PDF [Livrable1_Jeu_de_la_vie.pdf](Livrable1_Jeu_de_la_vie.pdf).

Les fichiers `.drawio` sont les sources (à ouvrir avec draw.io).
Les diagrammes ci-dessous en sont la copie en Mermaid, pour qu'ils s'affichent directement sur GitHub.

## 1. Vue d'ensemble des classes

```mermaid
flowchart TD
    main["main()<br/>fonction de départ"]
    GF["GestionFichiers"]
    EF["ErreurFichier"]
    Mode["Mode"]
    MC["ModeConsole"]
    MG["ModeGraphique"]
    Jeu["Jeu"]
    Regle["Regle"]
    RC["RegleConway"]
    Grille["Grille"]
    Cellule["Cellule"]
    Etat["Etat"]
    Vivante["Vivante"]
    Morte["Morte"]
    OV["ObstacleVivant"]
    OM["ObstacleMort"]
    Tests["Tests"]

    main -->|"étape 1 : charge le fichier"| GF
    main -->|"étape 2 : crée"| Jeu
    main -->|"étape 3 : lance"| Mode
    main -->|"si --test : lance"| Tests
    Tests -.->|"teste"| Jeu

    MC -->|"est un"| Mode
    MG -->|"est un"| Mode
    MC -->|"fait avancer"| Jeu
    MG -->|"fait avancer"| Jeu
    MC -->|"sauvegarde avec"| GF
    GF -->|"lance si fichier faux"| EF

    Jeu -->|"possède"| Grille
    Jeu -->|"utilise"| Regle
    RC -->|"est une"| Regle

    Grille -->|"contient"| Cellule
    Cellule -->|"pointe vers"| Etat
    Vivante -->|"est un"| Etat
    Morte -->|"est un"| Etat
    OV -->|"est un"| Etat
    OM -->|"est un"| Etat
    Etat -.->|"demande à"| Regle

    classDef depart fill:#ffffff,stroke:#333333,stroke-dasharray:5 5,color:#000000
    classDef fichiers fill:#f5f5f5,stroke:#666666,color:#000000
    classDef modes fill:#ffe6cc,stroke:#d79b00,color:#000000
    classDef jeu fill:#f8cecc,stroke:#b85450,color:#000000
    classDef regles fill:#d5e8d4,stroke:#82b366,color:#000000
    classDef grille fill:#fff2cc,stroke:#d6b656,color:#000000
    classDef etats fill:#dae8fc,stroke:#6c8ebf,color:#000000
    classDef tests fill:#e1d5e7,stroke:#9673a6,color:#000000

    class main depart
    class GF,EF fichiers
    class Mode,MC,MG modes
    class Jeu jeu
    class Regle,RC regles
    class Grille,Cellule grille
    class Etat,Vivante,Morte,OV,OM etats
    class Tests tests
```

## 2. Détail des classes

```mermaid
classDiagram
    direction TB

    class runtime_error {
        <<std>>
        +what() const char*
    }
    class ErreurFichier {
        +ErreurFichier(const std::string& message)
    }
    class GestionFichiers {
        +charger(const std::string& chemin)$ Grille
        +sauvegarder(const Grille& grille, const std::string& chemin)$
    }

    class Mode {
        <<abstract>>
        #int maxIterations
        +Mode(int maxIterations)
        +executer(Jeu& jeu)*
    }
    class ModeConsole {
        -std::string dossier
        +ModeConsole(std::string dossier, int maxIterations)
        +executer(Jeu& jeu)
        -afficherGrille(const Grille& grille, int generation)
    }
    class ModeGraphique {
        -sf::RenderWindow fenetre
        -sf::Time delai
        +ModeGraphique(int maxIterations, int millisecondes)
        +executer(Jeu& jeu)
    }

    class Jeu {
        -Grille grille
        -const Regle& regle
        -int generation
        +Jeu(const Grille& depart, const Regle& regle)
        +avancer() bool
        +getGrille() const Grille&
        +getGeneration() int
    }

    class Grille {
        -int lignes
        -int colonnes
        -std::vector~std::vector~Cellule~~ cellules
        -bool torique
        +Grille(int lignes, int colonnes)
        +getLignes() int
        +getColonnes() int
        +setTorique(bool torique)
        +cellule(int l, int c) Cellule&
        +cellule(int l, int c) const Cellule&
        +compterVoisinesVivantes(int l, int c) int
        +operator==(const Grille& autre) bool
    }

    class Cellule {
        -const Etat* etat
        +Cellule(const Etat& etatInitial)
        +estVivant() bool
        +getEtat() const Etat&
        +changerEtat(const Etat& nouvelEtat)
    }

    class Etat {
        <<abstract>>
        +estVivant() bool*
        +estObstacle() bool
        +suivant(int voisines, const Regle& regle) const Etat&*
    }
    class Vivante {
        -Vivante()
        +instance()$ const Vivante&
        +estVivant() bool
        +suivant(int voisines, const Regle& regle) const Etat&
    }
    class Morte {
        -Morte()
        +instance()$ const Morte&
        +estVivant() bool
        +suivant(int voisines, const Regle& regle) const Etat&
    }
    class ObstacleVivant {
        -ObstacleVivant()
        +instance()$ const ObstacleVivant&
        +estVivant() bool
        +estObstacle() bool
        +suivant(int voisines, const Regle& regle) const Etat&
    }
    class ObstacleMort {
        -ObstacleMort()
        +instance()$ const ObstacleMort&
        +estVivant() bool
        +estObstacle() bool
        +suivant(int voisines, const Regle& regle) const Etat&
    }

    class Regle {
        <<interface>>
        +naissance(int voisines) bool*
        +survie(int voisines) bool*
    }
    class RegleConway {
        +naissance(int voisines) bool
        +survie(int voisines) bool
    }

    class Tests {
        +testerIterations(const Grille& depart, const Grille& attendue, int n)$ bool
        +lancerTests()$ bool
    }

    runtime_error <|-- ErreurFichier
    Mode <|-- ModeConsole
    Mode <|-- ModeGraphique
    Etat <|-- Vivante
    Etat <|-- Morte
    Etat <|-- ObstacleVivant
    Etat <|-- ObstacleMort
    Regle <|.. RegleConway

    Jeu "1" *-- "1" Grille
    Jeu "1" o-- "1" Regle
    Grille "1" *-- "lignes × colonnes" Cellule
    Cellule --> "1" Etat

    Etat ..> Regle : interroge
    GestionFichiers ..> Grille : charge / sauvegarde
    GestionFichiers ..> ErreurFichier : lance
    ModeConsole ..> Jeu : fait avancer
    ModeGraphique ..> Jeu : fait avancer
    ModeConsole ..> GestionFichiers : utilise
    Tests ..> Jeu : teste
    Tests ..> GestionFichiers : charge les grilles
```

## 3. Diagramme d'activité

```mermaid
flowchart TD
    debut(["Début"])
    lancer["L'utilisateur lance<br/>./jeu_de_la_vie [fichier.txt | --test]"]
    testOk{"Argument<br/>--test ?"}
    tests["Lancer les tests unitaires<br/>(Tests::lancerTests)"]
    finTests(["Fin"])
    argsOk{"Fichier donné<br/>en argument ?"}
    usage["Demander le chemin du fichier"]
    charger["Charger le fichier<br/>(GestionFichiers::charger)"]
    fichierOk{"Fichier valide ?"}
    erreur["Afficher l'erreur<br/>(fichier ou choix invalide)"]
    creer["Demander si la grille est torique, créer la RegleConway<br/>et le Jeu, puis demander le mode et le nombre d'itérations"]
    modeChoix{"Mode choisi ?"}
    fin(["Fin"])

    subgraph console["Mode console"]
        dossier["Créer le dossier #lt;nom#gt;_out"]
        sauver["Afficher la génération et la<br/>sauvegarder dans un fichier"]
        avancerC["jeu.avancer()"]
        finC{"Grille stable ou<br/>maximum atteint ?"}
    end

    subgraph graphique["Mode graphique"]
        ouvrir["Demander le délai (ms),<br/>puis ouvrir la fenêtre SFML"]
        evts["Traiter les événements<br/>(fermeture de la fenêtre)"]
        ferme{"Fenêtre fermée ?"}
        delai{"Délai écoulé et<br/>pas encore fini ?"}
        avancerG["jeu.avancer()"]
        dessiner["Dessiner la grille"]
    end

    debut --> lancer --> testOk
    testOk -->|"oui"| tests --> finTests
    testOk -->|"non"| argsOk
    argsOk -->|"non"| usage --> charger
    argsOk -->|"oui"| charger --> fichierOk
    fichierOk -->|"non"| erreur --> fin
    fichierOk -->|"oui"| creer --> modeChoix
    modeChoix -->|"choix invalide"| erreur

    modeChoix -->|"1 : console"| dossier
    dossier --> sauver --> avancerC --> finC
    finC -->|"non"| sauver
    finC -->|"oui"| fin

    modeChoix -->|"2 : graphique"| ouvrir
    ouvrir --> evts --> ferme
    ferme -->|"oui"| fin
    ferme -->|"non"| delai
    delai -->|"oui"| avancerG --> dessiner
    delai -->|"non"| dessiner
    dessiner --> evts

    classDef action fill:#dae8fc,stroke:#6c8ebf,color:#000000
    classDef choix fill:#fff2cc,stroke:#d6b656,color:#000000
    classDef sortie fill:#f8cecc,stroke:#b85450,color:#000000
    classDef mode fill:#ffe6cc,stroke:#d79b00,color:#000000
    classDef borne fill:#000000,stroke:#000000,color:#ffffff

    class lancer,tests,usage,charger,creer,avancerC,avancerG action
    class testOk,argsOk,fichierOk,modeChoix,finC,ferme,delai choix
    class erreur sortie
    class dossier,sauver,ouvrir,evts,dessiner mode
    class debut,fin,finTests borne
```

## 4. Diagramme de séquence

```mermaid
sequenceDiagram
    participant Main as main()
    participant GF as :GestionFichiers
    participant Mo as :Mode
    participant J as :Jeu
    participant G as :Grille
    participant C as :Cellule
    participant E as :Etat
    participant R as :Regle

    Main->>GF: charger(chemin)
    GF-->>Main: grille de départ
    Main->>J: Jeu(grille, regle)
    Main->>Mo: executer(jeu)

    loop tant que pas stable et pas au maximum
        Mo->>J: avancer()
        loop pour chaque case (l, c)
            J->>G: compterVoisinesVivantes(l, c)
            G->>C: estVivant() ×8 voisines
            G-->>J: n
            J->>C: getEtat()
            C-->>J: etat (Vivante, Morte ou obstacle)
            J->>E: suivant(n, regle)
            E->>R: survie(n) ou naissance(n) (un obstacle ne demande rien)
            R-->>E: vrai / faux
            E-->>J: état suivant
            J->>C: changerEtat(état suivant) dans la grille suivante
        end
        J->>G: operator==(suivante)
        G-->>J: identiques ?
        J-->>Mo: aChange
        alt mode console
            Mo->>GF: sauvegarder(grille, chemin)
        else mode graphique
            Mo->>Mo: dessiner la grille
        end
    end
```

## 5. Environnement de développement

On code sur Windows avec VS Code, et on compile dans WSL (le sous-système Linux de Windows) avec Debian 11. Comme ça on a le même environnement Linux que celui prévu par le sujet, et la fenêtre SFML s'affiche quand même sous Windows.

- langage : C++17, avec la bibliothèque standard (STL) ;
- compilateur : g++ 10.2 ;
- compilation : un `Makefile` (`make` pour compiler, `make clean` pour tout supprimer), avec les options `-std=c++17 -Wall -Wextra` ;
- interface graphique : SFML 2.5, installée avec `sudo apt-get install libsfml-dev` ;
- tests : la classe de tests unitaires de la boucle 3 ;
- diagrammes : draw.io, et Mermaid pour l'affichage sur GitHub ;
- versions : Git, avec un dépôt privé sur GitHub.

Pour vérifier que tout marche :

```bash
make
./jeu_de_la_vie --test
./jeu_de_la_vie exemples/planeur.txt
```

Les tests doivent tous afficher `[OK]`, puis le programme se lance en mode console ou graphique.
