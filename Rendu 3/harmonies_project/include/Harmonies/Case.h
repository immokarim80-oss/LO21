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

    void validerEmpilementArbre(CouleurJeton c) const;
    void validerEmpilementMontagne(CouleurJeton c) const;
    void validerEmpilementBatiment(CouleurJeton c) const;
    void validerBaseArbre(CouleurJeton c) const;


public:
    explicit Case(const Coordonnee& c) : coord(c), cube(nullptr) {}
    
    const Coordonnee& getCoordonnee() const { return coord; }
    bool ajouterJeton(const Jeton& j);
    bool peutEmpiler(const Jeton& j) const;
    bool ajouterCube(Cube* c);
    
    const std::vector<Jeton>& getJetons() const { return jetons; }
    const Cube* getOccupant() const { return cube; }
    size_t hauteur() const { return jetons.size(); }
    bool estVide() const { return jetons.empty(); }
    void validerPlacement(CouleurJeton couleurAPoser) const;
    void validerPoseCubeAnimal() const;
};

} // namespace Harmonies

#endif // HARMONIES_CASE_HPP
