#ifndef HARMONIES_CASE_HPP
#define HARMONIES_CASE_HPP

#include <vector>
#include "Jeton.h"
#include "Enums.h"

namespace Harmonies {

struct Coordonnee {
    int x;
    int y;

    bool operator<(const Coordonnee& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    bool operator==(const Coordonnee& other) const {
        return x == other.x && y == other.y;
    }
};

class Cube;

class Case {
private:
    Coordonnee coord;
    std::vector<Jeton> jetons;
    Cube* cube;

public:
    explicit Case(const Coordonnee& c) : coord(c), cube(nullptr) {}
    
    const Coordonnee& getCoordonnee() const { return coord; }
    bool ajouterJeton(const Jeton& j);
    bool peutEmpiler(const Jeton& j) const;
    bool ajouterCube(Cube* c);
    
    CouleurJeton getCouleurSommet() const;
    const std::vector<Jeton>& getJetons() const { return jetons; }
    const Cube* getOccupant() const { return cube; }
};

} // namespace Harmonies

#endif // HARMONIES_CASE_HPP
