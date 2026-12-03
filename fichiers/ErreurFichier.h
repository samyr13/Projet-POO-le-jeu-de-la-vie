#pragma once //remplace les IFNDEF/DEFINE pour éviter les inclusions multiples
#include <stdexcept> // pour std::runtime_error
#include <string> //pour les textes etc...

namespace jdv {   //on utilise jdv pour éviter les collisions de noms avec d'autres bibliothèques

// Exception lancée par GestionFichiers quand un fichier ne peut pas être
// ouvert ou que son contenu ne respecte pas le format attendu.
// Elle hérite de std::runtime_error : on récupère le message avec what().
class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(const std::string& message)
        : std::runtime_error(message) {}
};

}