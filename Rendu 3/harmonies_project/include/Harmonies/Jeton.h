#ifndef HARMONIES_JETON_HPP
#define HARMONIES_JETON_HPP

#include "Enums.h"
#include <iostream>

namespace Harmonies {

class Jeton {
private:
    CouleurJeton couleur;

public:
    explicit Jeton(CouleurJeton c) : couleur(c) {}
    CouleurJeton getCouleur() const { return couleur; }
    bool operator==(const Jeton& autre) const {
        return this->couleur == autre.couleur;
    }
};

// Permet d'afficher la couleur du jeton en texte quand on fait un jeton.getCouleur()
std::ostream& operator<<(std::ostream& os, const CouleurJeton& c);

// Permet d'afficher la couleur du jeton quand on veut afficher un Jeton
std::ostream& operator<<(std::ostream& os, const Jeton& j);

// Permet de récupérer l'initiale de la couleur pour l'affichage en grille
char couleurToChar(CouleurJeton c);

} // namespace Harmonies

#endif // HARMONIES_JETON_HPP
