#pragma once
#include <string>
#include "jeu/Grille.h"

namespace jdv {

// Lecture et écriture des grilles au format texte :
//   ligne 1      : <nb lignes> <nb colonnes>
//   lignes après : la grille, 0 = morte, 1 = vivante, séparés par des espaces
//
// La classe n'a aucun attribut : ses deux méthodes sont statiques,
// on les appelle directement avec GestionFichiers::charger(...).
class GestionFichiers {
public:
    // Lit le fichier et construit la grille correspondante.
    // Lance ErreurFichier si le fichier est introuvable ou mal formé.
    static Grille charger(const std::string& chemin);

    // Écrit la grille dans le fichier, au même format que l'entrée.
    // Lance ErreurFichier si le fichier ne peut pas être créé.
    static void sauvegarder(const Grille& grille, const std::string& chemin);
};

}