#ifndef HARMONIES_PLATEAUPERSONNEL_HPP
#define HARMONIES_PLATEAUPERSONNEL_HPP

#include <vector>
#include "Case.h"

namespace Harmonies {

class PlateauPersonnel {
private:
    size_t nbCasesMax;
    size_t nbCasesVides;
    std::vector<std::vector<Case>> grille; // Composition (PlateauPersonnel "1" *-- "23..25" Case)

public:
    explicit PlateauPersonnel(char face);
    
    size_t getNbCasesVides() const { return nbCasesVides; }
    bool estPlein() const { return nbCasesVides == 0; }
    const std::vector<std::vector<Case>>& getGrille() const { return grille; }
    const Case& getCase(int x, int y) const;
};

} // namespace Harmonies

#endif // HARMONIES_PLATEAUPERSONNEL_HPP
