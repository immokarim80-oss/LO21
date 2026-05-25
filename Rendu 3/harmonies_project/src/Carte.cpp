#include "Harmonies/Carte.h"
#include "Harmonies/PlateauPersonnel.h"

namespace Harmonies {

// Carte
bool Carte::verifierMotif(const PlateauPersonnel& plateau) const {
    // TODO: Implementation logic using motifExige
    return false;
}

std::ostream& operator<<(std::ostream& os, const Carte& c) {
    os << "=== CARTE : " << c.getNom() << " (ID: " << c.getId() << ") ===\n";
    os << "Motif exigé :\n";
    os << c.getMotif();
    return os;
}

// CarteAnimal
int CarteAnimal::calculerPoints(const PlateauPersonnel& p) const {
    // TODO: Implementation logic
    return 0;
}

// CarteEsprit
int CarteEsprit::calculerPoints(const PlateauPersonnel& p) const {
    // TODO: Implementation logic
    return 0;
}

} // namespace Harmonies
