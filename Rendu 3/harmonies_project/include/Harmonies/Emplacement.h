#ifndef HARMONIES_EMPLACEMENT_HPP
#define HARMONIES_EMPLACEMENT_HPP

#include <vector>
#include "Jeton.h"

namespace Harmonies {

class Emplacement {
private:
    std::vector<Jeton> jetons;

public:
    Emplacement() = default;
    
    void ajouterJeton(const Jeton& j);
    std::vector<Jeton> vider();
    bool estVide() const { return jetons.empty(); }
    const std::vector<Jeton>& getJetons() const { return jetons; }
};

std::ostream& operator<<(std::ostream& os, const Emplacement& emp);

} // namespace Harmonies

#endif // HARMONIES_EMPLACEMENT_HPP
