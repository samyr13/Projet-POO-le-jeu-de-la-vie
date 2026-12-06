#include "tests/Tests.h"
#include "tests/UI_test.h"
#include "jeu/Jeu.h"
#include "regles/RegleConway.h"
#include "etats/Vivante.h"
#include "etats/Morte.h"
#include "etats/ObstacleVivant.h"
#include "etats/ObstacleMort.h"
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
    std::cout << "===== Lancement des tests unitaires =====" << std::endl << std::endl;

    RegleConway regle;

    std::cout << "-- Regle de Conway --" << std::endl;
    test::printResult(regle.naissance(3), "Une cellule morte avec 3 voisines nait");
    test::printResult(!regle.naissance(2), "Une cellule morte avec 2 voisines reste morte");
    test::printResult(regle.survie(2), "Une cellule vivante avec 2 voisines survit");
    test::printResult(regle.survie(3), "Une cellule vivante avec 3 voisines survit");
    test::printResult(!regle.survie(1), "Une cellule vivante avec 1 voisine meurt");
    test::printResult(!regle.survie(4), "Une cellule vivante avec 4 voisines meurt");

    std::cout << std::endl << "-- Etats --" << std::endl;
    test::printResult(&Vivante::instance().suivant(1, regle) == &Morte::instance(), "Vivante avec 1 voisine devient Morte");
    test::printResult(&Vivante::instance().suivant(2, regle) == &Vivante::instance(), "Vivante avec 2 voisines reste Vivante");
    test::printResult(&Morte::instance().suivant(3, regle) == &Vivante::instance(), "Morte avec 3 voisines devient Vivante");
    test::printResult(&Morte::instance().suivant(2, regle) == &Morte::instance(), "Morte avec 2 voisines reste Morte");

    std::cout << std::endl << "-- Grille a une iteration t --" << std::endl;
    try {
        Grille clignotant = GestionFichiers::charger("exemples/clignotant.txt");
        Grille clignotantAttendu = GestionFichiers::charger("exemples/clignotant_1.txt");
        Grille planeur = GestionFichiers::charger("exemples/planeur.txt");
        Grille planeurAttendu = GestionFichiers::charger("exemples/planeur_4.txt");

        test::printResult(testerIterations(clignotant, clignotantAttendu, 1), "Clignotant apres 1 iteration");
        test::printResult(testerIterations(planeur, planeurAttendu, 4), "Planeur apres 4 iterations");
    } catch (const std::exception& e) {
        test::printResult(false, std::string("Chargement des fichiers de test : ") + e.what());
    }

    std::cout << std::endl << "-- Grille torique --" << std::endl;
    Grille coin(5, 5);
    coin.cellule(4, 4).changerEtat(Vivante::instance());
    coin.cellule(0, 4).changerEtat(Vivante::instance());
    coin.cellule(4, 0).changerEtat(Vivante::instance());
    test::printResult(coin.compterVoisinesVivantes(0, 0) == 0, "Coin d'une grille normale : 0 voisine");
    coin.setTorique(true);
    test::printResult(coin.compterVoisinesVivantes(0, 0) == 3, "Coin d'une grille torique : 3 voisines de l'autre cote");

    try {
        Grille planeurTorique = GestionFichiers::charger("exemples/planeur.txt");
        planeurTorique.setTorique(true);
        test::printResult(testerIterations(planeurTorique, planeurTorique, 60), "Planeur torique revenu au depart apres 60 iterations");
    } catch (const std::exception& e) {
        test::printResult(false, std::string("Chargement des fichiers de test : ") + e.what());
    }

    std::cout << std::endl << "-- Cellules obstacles --" << std::endl;
    test::printResult(&ObstacleVivant::instance().suivant(0, regle) == &ObstacleVivant::instance(), "Obstacle vivant isole reste vivant");
    test::printResult(&ObstacleMort::instance().suivant(3, regle) == &ObstacleMort::instance(), "Obstacle mort avec 3 voisines reste mort");

    Grille voisinage(3, 3);
    voisinage.cellule(0, 0).changerEtat(Vivante::instance());
    voisinage.cellule(0, 1).changerEtat(Vivante::instance());
    voisinage.cellule(0, 2).changerEtat(ObstacleVivant::instance());
    test::printResult(voisinage.compterVoisinesVivantes(1, 1) == 3, "Un obstacle vivant compte comme une voisine vivante");

    try {
        Grille obstacles = GestionFichiers::charger("exemples/obstacles.txt");
        Grille obstaclesAttendu = GestionFichiers::charger("exemples/obstacles_1.txt");
        test::printResult(testerIterations(obstacles, obstaclesAttendu, 1), "Grille avec obstacles apres 1 iteration");
    } catch (const std::exception& e) {
        test::printResult(false, std::string("Chargement des fichiers de test : ") + e.what());
    }

    std::cout << std::endl << "===== Resultats =====" << std::endl;
    std::cout << "Tests OK   : " << test::tests_reussis << std::endl;
    std::cout << "Tests FAIL : " << test::tests_rates << std::endl;

    if (test::tests_rates == 0) {
        return true;
    } else {
        return false;
    }
}
}
