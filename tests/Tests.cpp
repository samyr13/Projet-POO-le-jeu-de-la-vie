#include "tests/Tests.h"
#include "jeu/Jeu.h"
#include "regles/RegleConway.h"
#include "fichiers/GestionFichiers.h"
#include <iostream>


namespace jdv {

bool Tests::testerIterations(const Grille& depart, const Grille& attendue, int n) {
    RegleConway regle;
    Jeu jeu(depart, regle);

    for (int i = 0; i < n; ++i) {
        jeu.avancer();
    }

    if (jeu.getGrille() == attendue) {
        return true;
    } else {
        return false;
    }
}

bool Tests::lancerTests() {
    bool toutEstBon = true;

    try {
        Grille clignotant = GestionFichiers::charger("exemples/clignotant.txt");
        Grille clignotantAttendu = GestionFichiers::charger("exemples/clignotant_1.txt");
        Grille planeur = GestionFichiers::charger("exemples/planeur.txt");
        Grille planeurAttendu = GestionFichiers::charger("exemples/planeur_4.txt");

        if (testerIterations(clignotant, clignotantAttendu, 1)) {
            std::cout << "Test 1 (clignotant) reussi." << std::endl;
        } else {
            std::cout << "Test 1 (clignotant) echoue." << std::endl;
            toutEstBon = false;
        }

        if (testerIterations(planeur, planeurAttendu, 4)) {
            std::cout << "Test 2 (planeur) reussi." << std::endl;
        } else {
            std::cout << "Test 2 (planeur) echoue." << std::endl;
            toutEstBon = false;
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur lors du lancement des tests : " << e.what() << std::endl;
        return false;
    }

    return toutEstBon;
}
}
