#include "Harmonies/Joueur.h"
#include "Harmonies/PlateauCentral.h"

namespace Harmonies {

Joueur::Joueur(const std::string& n, char face) 
    : nom(n), scoreTotal(0), plateau(face), carteEsprit(nullptr) 
{}

void Joueur::jouerTour(PlateauCentral& plateauC) {
    // TODO: Implementation
}

std::ostream& operator<<(std::ostream& os, const Joueur& j) {
    os << "=== JOUEUR : " << j.getNom() << " ===\n";
    os << "Score: " << j.getScore() << "\n";
    os << "Plateau Personnel:\n" << j.getPlateau() << "\n";
    if (!j.getCartesAnimal().empty()) {
        os << "Cartes Animal:\n";
        for (const auto& c : j.getCartesAnimal()) {
            os << *c << "\n";
        }
    }
    if (j.getCarteEsprit() != nullptr) {
        os << "Carte Esprit:\n" << *(j.getCarteEsprit()) << "\n";
    }
    return os;
}

} // namespace Harmonies
