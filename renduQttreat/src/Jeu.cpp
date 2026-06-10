#include "Harmonies/Jeu.h"
#include "Harmonies/Sauvegarde.h"

namespace Harmonies {

Jeu* Jeu::instance = nullptr;

Jeu::Jeu() : partieEnCours(nullptr) {}

Jeu::~Jeu() {
    if (partieEnCours != nullptr) {
        delete partieEnCours;
    }
}

Jeu& Jeu::getInstance() {
    if (instance == nullptr) {
        instance = new Jeu();
    }
    return *instance;
}

void Jeu::libererInstance() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

void Jeu::lancerPartie(int nbJoueurs, const std::vector<std::string>& nomsJoueurs, char facePlateau, bool espritActif) {
    if (partieEnCours != nullptr) {
        delete partieEnCours;
    }
    partieEnCours = new Partie(nbJoueurs, nomsJoueurs, facePlateau, espritActif);
}


void Jeu::chargerPartie(const std::string& cheminFichier) {
    if (partieEnCours != nullptr) {
        delete partieEnCours;
    }
    auto p = Sauvegarde::charger(cheminFichier);
    partieEnCours = p.release();
}

void Jeu::sauvegarderPartie(const std::string& cheminFichier) const {
    if (partieEnCours) {
        Sauvegarde::sauvegarder(*partieEnCours, cheminFichier);
    }
}

} // namespace Harmonies
