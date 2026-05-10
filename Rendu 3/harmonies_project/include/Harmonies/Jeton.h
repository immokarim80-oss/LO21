#ifndef HARMONIES_JETON_HPP
#define HARMONIES_JETON_HPP

#include "Enums.h"

namespace Harmonies {

class Jeton {
private:
    CouleurJeton couleur;

public:
    explicit Jeton(CouleurJeton c) : couleur(c) {}
    CouleurJeton getCouleur() const { return couleur; }
};

} // namespace Harmonies

#endif // HARMONIES_JETON_HPP
