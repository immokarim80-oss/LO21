#ifndef HARMONIES_PLATEAUCENTRAL_HPP
#define HARMONIES_PLATEAUCENTRAL_HPP

#include <vector>
#include "Emplacement.h"
#include "Carte.h"
#include "Jeton.h"

namespace Harmonies {

class PlateauCentral {
private:
    std::vector<Emplacement> emplacements;
    std::vector<CarteAnimal*> cartesVisibles;

public:
    explicit PlateauCentral(size_t nbJoueurs);
    
    void ajouterCarte(CarteAnimal* c);
    CarteAnimal* retirerCarte(int index);
    std::vector<Jeton> viderEmplacements();
    
    const std::vector<Emplacement>& getEmplacements() const { return emplacements; }
    const std::vector<CarteAnimal*>& getCartesVisibles() const { return cartesVisibles; }
};

} // namespace Harmonies

#endif // HARMONIES_PLATEAUCENTRAL_HPP
