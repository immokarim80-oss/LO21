#include "Harmonies/Motif.h"
#include "Harmonies/PlateauPersonnel.h"

namespace Harmonies {

// Motif
Motif& Motif::ajouterElement(int dx, int dy, const std::vector<std::vector<CouleurJeton>>& empilement) {
    elements.emplace_back(dx, dy, empilement);
    return *this;
}

bool Motif::estPresent(const PlateauPersonnel& p, int xOrigine, int yOrigine) const {
    // TODO: Implementation logic
    return false;
}

// ElementMotif & ConditionScoring: mostly inline or simple constructors already in header

} // namespace Harmonies
