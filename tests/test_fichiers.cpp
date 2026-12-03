// Tests de GestionFichiers et ErreurFichier
// Lancement : make test

#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "fichiers/GestionFichiers.h"
#include "fichiers/ErreurFichier.h"

using namespace jdv;

static int reussis = 0;
static int rates = 0;

// Affiche OK / ECHEC pour un test et compte le résultat
static void verifier(bool condition, const std::string& nom) {
    if (condition) {
        std::cout << "  [OK]    " << nom << '\n';
        ++reussis;
    } else {
        std::cout << "  [ECHEC] " << nom << '\n';
        ++rates;
    }
}

// Crée un fichier texte temporaire avec le contenu donné
static void ecrireFichier(const std::string& chemin, const std::string& contenu) {
    std::ofstream f(chemin);
    f << contenu;
}

// Renvoie true si charger() lance bien une ErreurFichier sur ce contenu
static bool chargementEchoue(const std::string& contenu) {
    const std::string chemin = "test_tmp.txt";
    ecrireFichier(chemin, contenu);
    bool erreurLancee = false;
    try {
        GestionFichiers::charger(chemin);
    } catch (const ErreurFichier& e) {
        erreurLancee = true;
    }
    std::remove(chemin.c_str());
    return erreurLancee;
}

int main() {
    std::cout << "== Chargement d'un fichier correct ==\n";
    ecrireFichier("test_ok.txt",
        "3 4\n"
        "0 1 0 0\n"
        "0 0 1 0\n"
        "1 1 1 0\n");
    Grille g = GestionFichiers::charger("test_ok.txt");
    verifier(g.getLignes() == 3, "3 lignes lues");
    verifier(g.getColonnes() == 4, "4 colonnes lues");
    verifier(g.cellule(0, 1).estVivant(), "cellule (0,1) vivante");
    verifier(!g.cellule(0, 0).estVivant(), "cellule (0,0) morte");
    verifier(g.cellule(2, 2).estVivant(), "cellule (2,2) vivante");
    verifier(!g.cellule(2, 3).estVivant(), "cellule (2,3) morte");

    std::cout << "\n== Sauvegarde puis relecture ==\n";
    GestionFichiers::sauvegarder(g, "test_sortie.txt");
    Grille relue = GestionFichiers::charger("test_sortie.txt");
    verifier(relue == g, "la grille relue est identique a l'originale");

    std::cout << "\n== Fichiers incorrects : ErreurFichier attendue ==\n";
    bool introuvable = false;
    try {
        GestionFichiers::charger("ce_fichier_n_existe_pas.txt");
    } catch (const ErreurFichier& e) {
        introuvable = true;
    }
    verifier(introuvable, "fichier introuvable");
    verifier(chargementEchoue(""), "fichier vide");
    verifier(chargementEchoue("0 5\n"), "dimension nulle");
    verifier(chargementEchoue("-2 3\n"), "dimension negative");
    verifier(chargementEchoue("2 2\n0 1\n1\n"), "cellule manquante");
    verifier(chargementEchoue("2 2\n0 2\n1 0\n"), "valeur differente de 0 ou 1");
    verifier(chargementEchoue("2 2\n0 a\n1 0\n"), "caractere non numerique");
    verifier(chargementEchoue("1 2\n0 1 1\n"), "cellules en trop");

    std::cout << "\n== Sauvegarde impossible ==\n";
    bool sauvegardeEchoue = false;
    try {
        GestionFichiers::sauvegarder(g, "dossier_inexistant/sortie.txt");
    } catch (const ErreurFichier& e) {
        sauvegardeEchoue = true;
    }
    verifier(sauvegardeEchoue, "dossier inexistant");

    std::remove("test_ok.txt");
    std::remove("test_sortie.txt");

    std::cout << "\nResultat : " << reussis << " reussi(s), " << rates << " rate(s)\n";
    return rates == 0 ? 0 : 1;
}