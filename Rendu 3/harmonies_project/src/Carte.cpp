#include "Harmonies/Carte.h"
#include "Harmonies/PlateauPersonnel.h"

namespace Harmonies {

// Carte
bool Carte::verifierMotif(const PlateauPersonnel& plateau, const Coordonnee& origine) const {
    return motifExige.estPresent(plateau, origine);
}

void Carte::afficher(std::ostream& os) const {
    os << "=== CARTE : " << nom << " (ID: " << id << ") ===\n";
    os << "Motif exige :\n";
    os << motifExige;
}

std::ostream& operator<<(std::ostream& os, const Carte& c) {
    c.afficher(os);
    return os;
}

// CarteAnimal
int CarteAnimal::calculerPoints(const PlateauPersonnel& p) const {
    if (cubesPlaces == 0) return 0;
    return paliersDePoints[cubesPlaces - 1];
}

void CarteAnimal::afficher(std::ostream& os) const {
    Carte::afficher(os);
    os << "Cubes places : " << cubesPlaces << " / " << cubesMax << " [";
    for(size_t i=0; i<paliersDePoints.size(); ++i) {
        os << paliersDePoints[i] << (i < paliersDePoints.size() - 1 ? ", " : "");
    }
    os << " pts]\n";
}

// CarteEsprit
int CarteEsprit::calculerPoints(const PlateauPersonnel& p) const {
    // TODO: Implementation logic
    return 0;
}

void CarteEsprit::afficher(std::ostream& os) const {
    Carte::afficher(os);
    os << "Esprit (Cube place : " << (cubePlace ? "Oui" : "Non") << ") [";
    for(size_t i=0; i<paliersDePoints.size(); ++i) {
        os << paliersDePoints[i] << (i < paliersDePoints.size() - 1 ? ", " : "");
    }
    os << " pts]\n";
}

} // namespace Harmonies
