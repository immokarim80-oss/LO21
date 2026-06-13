#include "Harmonies/PlateauCentral.h"

namespace Harmonies {

PlateauCentral::PlateauCentral(size_t nbJoueurs) {
    size_t nbEmplacements;

    if (nbJoueurs <= 1) nbEmplacements = 3;
    else nbEmplacements = 5;

    // 3 emplacements de jetons max en mode solo, 5 pour plusieurs joueurs
    emplacements = std::vector<Emplacement>(nbEmplacements);
}

void PlateauCentral::ajouterCarteAnimal(std::unique_ptr<CarteAnimal> c) {
    cartesVisibles.push_back(std::move(c));
}

std::unique_ptr<CarteAnimal> PlateauCentral::prendreCarteAnimal(int index) {
    // Si il n'y a plus de carte renvoyer nullptr
    if (index < 0 || index >= static_cast<int>(cartesVisibles.size())) return nullptr;

    // Si il y a une carte on renvoie le pointeur intelligent avec .move
    std::unique_ptr<CarteAnimal> c = std::move(cartesVisibles[index]);

    // Supprimer la case vide du tableau
    cartesVisibles.erase(cartesVisibles.begin() + index);

    // Renvoyer le pointeur intelligent
    return c;
}

void PlateauCentral::viderEmplacements() {
    for (auto& emp : emplacements) {
        if (!emp.estVide()) {
            emp.vider();
        }
    }
}

std::ostream& operator<<(std::ostream& os, const PlateauCentral& pc) {
    os << "=== PLATEAU CENTRAL ===\nEmplacements: ";
    for (const auto& emp : pc.getEmplacements()) {
        os << emp << " ";
    }
    os << "\n\n";
    if (!pc.getCartesAnimalVisibles().empty()) {
        os << "Cartes Animal Visibles:\n\n";
        for (const auto& c : pc.getCartesAnimalVisibles()) {
            os << *c << "\n";
        }
    }
    return os;
}

} // namespace Harmonies
