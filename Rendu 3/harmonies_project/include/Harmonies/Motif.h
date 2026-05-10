#ifndef HARMONIES_MOTIF_HPP
#define HARMONIES_MOTIF_HPP

#include <string>
#include <vector>
#include <cstddef>
#include "Enums.h"

namespace Harmonies {

class PlateauPersonnel;

// ==========================================
// ELEMENT MOTIF
// ==========================================
class ElementMotif {
private:
    int dx;
    int dy;
    std::vector<CouleurJeton> empilementRequis;

public:
    ElementMotif(int x, int y, const std::vector<CouleurJeton>& empilement)
        : dx(x), dy(y), empilementRequis(empilement) {}

    int getDx() const { return dx; }
    int getDy() const { return dy; }
    const std::vector<CouleurJeton>& getEmpilementRequis() const { return empilementRequis; }
};

// ==========================================
// MOTIF
// ==========================================
class Motif {
private:
    std::string nom;
    std::vector<ElementMotif> elements;

public:
    explicit Motif(const std::string& n) : nom(n) {}
    ~Motif() = default;
    Motif(const Motif&) = default;
    Motif& operator=(const Motif&) = default;

    void ajouterElement(int dx, int dy, const std::vector<CouleurJeton>& empilement);
    bool estPresent(const PlateauPersonnel& p, int xOrigine, int yOrigine) const;
    const std::vector<ElementMotif>& getElements() const { return elements; }
};

// ==========================================
// CONDITION SCORING
// ==========================================
class ConditionScoring {
private:
    const Motif* motifCible;
    size_t pointsGagnes;
    std::string description;

public:
    ConditionScoring(const Motif* m, size_t pg, const std::string& desc)
        : motifCible(m), pointsGagnes(pg), description(desc) {}

    size_t getPointsGagnes() const { return pointsGagnes; }
    const std::string& getDesc() const { return description; }
    const Motif* getMotifCible() const { return motifCible; }
};

} // namespace Harmonies

#endif // HARMONIES_MOTIF_HPP
