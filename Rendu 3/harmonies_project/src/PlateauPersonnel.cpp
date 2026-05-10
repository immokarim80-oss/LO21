#include "Harmonies/PlateauPersonnel.h"
#include <stdexcept>

namespace Harmonies {

PlateauPersonnel::PlateauPersonnel(char face) : nbCasesMax(25), nbCasesVides(25) {
    // TODO: Initialize grille with Case(x, y)
}

const Case& PlateauPersonnel::getCase(int x, int y) const {
    if (x < 0 || y < 0 || x >= static_cast<int>(grille.size()) || y >= static_cast<int>(grille[0].size())) {
        throw std::out_of_range("Coordonnées invalides sur le plateau personnel");
    }
    return grille[x][y];
}

} // namespace Harmonies
