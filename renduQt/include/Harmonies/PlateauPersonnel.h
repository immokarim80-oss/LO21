#ifndef HARMONIES_PLATEAUPERSONNEL_HPP
#define HARMONIES_PLATEAUPERSONNEL_HPP

#include <map>
#include <iostream>
#include "Case.h"

namespace Harmonies {

class PlateauPersonnel {
private:
    //
    friend class Sauvegarde;


    size_t nbCasesMax;
    size_t nbCasesVides;
    char facePlateau;
    std::map<Coordonnee, Case> grille;

public:
    explicit PlateauPersonnel(char face);
    
    char getFacePlateau() const { return facePlateau; }
    
    size_t getNbCasesVides() const { return nbCasesVides; }
    bool estPlein() const { return nbCasesVides == 0; }
    const std::map<Coordonnee, Case>& getGrille() const { return grille; }
    const Case& getCase(const Coordonnee& c) const;
    Case& getCase(const Coordonnee& c);
    bool contientCase(const Coordonnee& c) const;
    std::vector<Coordonnee> getVoisins(const Coordonnee& c) const;

    // SCORING
    int calculerPointsBatiments() const;
    int calculerPointsRiviere(bool getInfo = false) const;
    int calculerPointsRiviereFaceA(bool getLongueur = false) const;
    int calculerPointsRiviereFaceB(bool getNbIles = false) const;
    int calculerPointsArbres() const;
    int calculerPointsChamps() const;
    int calculerPointsMontagnes() const;

    int getNombreCasesVides() const;

    void afficher(std::ostream& os, bool afficherCoordonnees = false) const;

    friend std::ostream& operator<<(std::ostream& os, const PlateauPersonnel& plateau);
};

} // namespace Harmonies

#endif // HARMONIES_PLATEAUPERSONNEL_HPP
