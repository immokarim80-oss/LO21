#include "Harmonies/Pioche.h"

namespace Harmonies {

// Pioche
Carte* Pioche::piocher() {
    if (cartes.empty()) return nullptr;
    Carte* c = cartes.back();
    cartes.pop_back();
    return c;
}

void Pioche::melanger() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cartes.begin(), cartes.end(), g);
}

// PiocheAnimal
CarteAnimal* PiocheAnimal::piocher() {
    return static_cast<CarteAnimal*>(Pioche::piocher());
}

// PiocheEsprit
CarteEsprit* PiocheEsprit::piocher() {
    return static_cast<CarteEsprit*>(Pioche::piocher());
}

} // namespace Harmonies
