#include "Harmonies/Jeu.h"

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

void Jeu::lancerPartie(const std::string& mode) {
    if (partieEnCours != nullptr) {
        delete partieEnCours;
    }
    partieEnCours = new Partie();
}

void Jeu::chargerPartie(const std::string& cheminFichier) {
    // TODO: Implementation
}

void Jeu::sauvegarderPartie(const std::string& cheminFichier) const {
    // TODO: Implementation
}

} // namespace Harmonies
