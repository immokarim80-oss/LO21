#include "Harmonies/Joueur.h"
#include "Harmonies/PlateauCentral.h"

namespace Harmonies {

Joueur::Joueur(const std::string& n) 
    : nom(n), scoreTotal(0), plateau('A'), carteEsprit(nullptr) 
{}

void Joueur::jouerTour(PlateauCentral& plateauC) {
    // TODO: Implementation
}

} // namespace Harmonies
