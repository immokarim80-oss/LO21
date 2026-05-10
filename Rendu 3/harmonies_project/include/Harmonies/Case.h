#ifndef HARMONIES_CASE_HPP
#define HARMONIES_CASE_HPP

#include <vector>
#include "Jeton.h"
#include "Enums.h"

namespace Harmonies {

class Cube;

class Case {
private:
    int coordX;
    int coordY;
    std::vector<Jeton> jetons;
    Cube* cube; // Raw pointer as it's non-owning aggregation (Case "1" o-- "0..1" Cube)

public:
    Case(int x, int y) : coordX(x), coordY(y), cube(nullptr) {}
    
    bool ajouterJeton(const Jeton& j);
    bool peutEmpiler(const Jeton& j) const;
    bool ajouterCube(Cube* c);
    
    CouleurJeton getCouleurSommet() const;
    const std::vector<Jeton>& getJetons() const { return jetons; }
    const Cube* getOccupant() const { return cube; }
};

} // namespace Harmonies

#endif // HARMONIES_CASE_HPP
