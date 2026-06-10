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

    friend class Sauvegarde;
    std::vector<Emplacement> emplacements;
    std::vector<std::unique_ptr<CarteAnimal>> cartesVisibles;

public:
    explicit PlateauCentral(size_t nbJoueurs);
    
    void ajouterCarteAnimal(std::unique_ptr<CarteAnimal> c);
    std::unique_ptr<CarteAnimal> prendreCarteAnimal(int index);
    void viderEmplacements();
    
    // Pour l'affichage uniquement a cause du const
    const std::vector<Emplacement>& getEmplacements() const { return emplacements; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesAnimalVisibles() const { return cartesVisibles; }

    // Pour la modification
    std::vector<Emplacement>& getEmplacementsModifiables() { return emplacements; }
};

std::ostream& operator<<(std::ostream& os, const PlateauCentral& pc);

} // namespace Harmonies

#endif // HARMONIES_PLATEAUCENTRAL_HPP
