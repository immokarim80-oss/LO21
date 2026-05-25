#include "Harmonies/PlateauCentral.h"

namespace Harmonies {

PlateauCentral::PlateauCentral(size_t nbJoueurs) {
    // TODO: Initialize emplacements based on nbJoueurs
}

void PlateauCentral::ajouterCarte(std::unique_ptr<CarteAnimal> c) {
    cartesVisibles.push_back(std::move(c));
}

std::unique_ptr<CarteAnimal> PlateauCentral::retirerCarte(int index) {
    if (index < 0 || index >= static_cast<int>(cartesVisibles.size())) return nullptr;
    std::unique_ptr<CarteAnimal> c = std::move(cartesVisibles[index]);
    cartesVisibles.erase(cartesVisibles.begin() + index);
    return c;
}

std::vector<Jeton> PlateauCentral::viderEmplacements() {
    std::vector<Jeton> result;
    // TODO: Implementation
    return result;
}

} // namespace Harmonies
