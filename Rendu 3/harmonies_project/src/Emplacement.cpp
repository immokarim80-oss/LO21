#include "Harmonies/Emplacement.h"
#include "Harmonies/HarmoniesException.h"

namespace Harmonies {

void Emplacement::ajouterJeton(const Jeton& j) {
    if (jetons.size() >= 3)
        throw HarmoniesException("Emplacement plein : impossible d'ajouter un jeton.");
    jetons.push_back(j);
}

} // namespace Harmonies
