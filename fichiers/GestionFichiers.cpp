#include "jeu/Grille.h"
#include "regles/Regle.h"
#include <fstream>
#include <string>

namespace jdv {

Grille GestionFichiers::charger(const std::string& chemin) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier pour la lecture : " + chemin);
        
    
    }

 }

void GestionFichiers::sauvegarder(const Grille& grille, const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier pour l'écriture : " + chemin);
 }

} 
}