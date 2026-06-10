#ifndef HARMONIES_PIOCHE_HPP
#define HARMONIES_PIOCHE_HPP

#include <vector>
#include <algorithm>
#include <random>
#include <memory>
#include "Carte.h"

namespace Harmonies {

// ==========================================
// PIOCHE (ABSTRAITE)
// ==========================================
class Pioche {
    friend class Sauvegarde;

protected:
    std::vector<std::unique_ptr<Carte>> cartes;

public:
    Pioche() = default;
    virtual ~Pioche() = default;

    virtual std::unique_ptr<Carte> piocher();
    bool estVide() const { return cartes.empty(); }
    int getNbCartes() const { return static_cast<int>(cartes.size()); }
    void melanger();

    friend std::ostream& operator<<(std::ostream& os, const Pioche& pioche);
};

// ==========================================
// PIOCHE ANIMAL
// ==========================================
class PiocheAnimal : public Pioche {
public:
    PiocheAnimal();
    ~PiocheAnimal() override = default;
    
    std::unique_ptr<CarteAnimal> piocherAnimal();
};

// ==========================================
// PIOCHE ESPRIT
// ==========================================
class PiocheEsprit : public Pioche {
public:
    PiocheEsprit();
    ~PiocheEsprit() override = default;
    
    std::unique_ptr<CarteEsprit> piocherEsprit();
};

} // namespace Harmonies

#endif // HARMONIES_PIOCHE_HPP
