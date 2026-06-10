#ifndef HARMONIES_MOTIF_HPP
#define HARMONIES_MOTIF_HPP

#include <string>
#include <vector>
#include <cstddef>
#include "Enums.h"
#include "Case.h"

namespace Harmonies {

class PlateauPersonnel;

// ==========================================
// ELEMENT MOTIF
// ==========================================
class ElementMotif {
private:
    int dx;
    int dy;
    std::vector<std::vector<CouleurJeton>> empilementRequis;

public:
    ElementMotif(int x, int y, const std::vector<std::vector<CouleurJeton>>& empilement)
        : dx(x), dy(y), empilementRequis(empilement) {}

    int getDx() const { return dx; }
    int getDy() const { return dy; }
    const std::vector<std::vector<CouleurJeton>>& getEmpilementRequis() const { return empilementRequis; }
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

    Motif& ajouterElement(int dx, int dy, const std::vector<std::vector<CouleurJeton>>& empilement);
    bool estPresent(const PlateauPersonnel& p, const Coordonnee& origine) const;
    std::vector<Coordonnee> trouverToutesOccurrences(const PlateauPersonnel& p) const;
    const std::vector<ElementMotif>& getElements() const { return elements; }
    void afficher(std::ostream& os, bool avecCube = true) const;
};

std::ostream& operator<<(std::ostream& os, const Motif& m);

} // namespace Harmonies

#endif // HARMONIES_MOTIF_HPP
