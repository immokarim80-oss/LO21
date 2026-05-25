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
    std::unique_ptr<CarteAnimal> prendreCarte(int index);
    std::vector<Jeton> viderEmplacements();
    
    // Pour l'affichage uniquement a cause du const
    const std::vector<Emplacement>& getEmplacements() const { return emplacements; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesVisibles() const { return cartesVisibles; }

    // Pour la modification
    std::vector<Emplacement>& getEmplacementsModifiables() { return emplacements; }
};

std::ostream& operator<<(std::ostream& os, const PlateauCentral& pc);

} // namespace Harmonies

#endif // HARMONIES_PLATEAUCENTRAL_HPP
