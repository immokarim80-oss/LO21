#ifndef HARMONIES_PLATEAUCENTRAL_HPP
#define HARMONIES_PLATEAUCENTRAL_HPP

#include <vector>
#include "Emplacement.h"
#include "Carte.h"
#include "Jeton.h"
#include <memory>

namespace Harmonies {

class PlateauCentral {
private:
    std::vector<Emplacement> emplacements;
    std::vector<std::unique_ptr<CarteAnimal>> cartesVisibles;

public:
    explicit PlateauCentral(size_t nbJoueurs);
    
    void ajouterCarte(std::unique_ptr<CarteAnimal> c);
    std::unique_ptr<CarteAnimal> retirerCarte(int index);
    std::vector<Jeton> viderEmplacements();
    
    const std::vector<Emplacement>& getEmplacements() const { return emplacements; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesVisibles() const { return cartesVisibles; }
};

} // namespace Harmonies

#endif // HARMONIES_PLATEAUCENTRAL_HPP
