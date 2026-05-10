#include "Harmonies/Case.h"
#include "Harmonies/Cube.h"

namespace Harmonies {

bool Case::ajouterJeton(const Jeton& j) {
    if (peutEmpiler(j)) {
        jetons.push_back(j);
        return true;
    }
    return false;
}

bool Case::peutEmpiler(const Jeton& j) const {
    // TODO: Implementation logic
    return jetons.size() < 3;
}

bool Case::ajouterCube(Cube* c) {
    if (cube == nullptr) {
        cube = c;
        return true;
    }
    return false;
}

CouleurJeton Case::getCouleurSommet() const {
    if (jetons.empty()) return CouleurJeton::GRIS; // Default
    return jetons.back().getCouleur();
}

} // namespace Harmonies
