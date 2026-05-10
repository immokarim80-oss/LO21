#ifndef HARMONIES_PIOCHE_HPP
#define HARMONIES_PIOCHE_HPP

#include <vector>
#include <algorithm>
#include <random>
#include "Carte.h"

namespace Harmonies {

// ==========================================
// PIOCHE (ABSTRAITE)
// ==========================================
class Pioche {
protected:
    std::vector<Carte*> cartes;

public:
    Pioche() = default;
    virtual ~Pioche() = default;

    virtual Carte* piocher();
    bool estVide() const { return cartes.empty(); }
    int getNbCartes() const { return static_cast<int>(cartes.size()); }
    void melanger();
};

// ==========================================
// PIOCHE ANIMAL
// ==========================================
class PiocheAnimal : public Pioche {
public:
    PiocheAnimal() = default;
    ~PiocheAnimal() override = default;
    
    CarteAnimal* piocher() override;
};

// ==========================================
// PIOCHE ESPRIT
// ==========================================
class PiocheEsprit : public Pioche {
public:
    PiocheEsprit() = default;
    ~PiocheEsprit() override = default;
    
    CarteEsprit* piocher() override;
};

} // namespace Harmonies

#endif // HARMONIES_PIOCHE_HPP
