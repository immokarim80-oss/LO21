#ifndef HARMONIES_CARTE_H
#define HARMONIES_CARTE_H

#include <string>
#include <vector>
#include <memory>
#include "Motif.h"
#include "Cube.h"


namespace Harmonies {

class PlateauPersonnel;

// ==========================================
// CARTE (ABSTRAITE)
// ==========================================
class Carte {
protected:
    int id;
    std::string nom;
    std::vector<int> paliersDePoints;
    Motif motifExige;

public:
    Carte(int idCard, const std::string& n, const std::vector<int>& paliers, const Motif& mExige) 
        : id(idCard), nom(n), paliersDePoints(paliers), motifExige(mExige) {}
    virtual ~Carte() = default;

    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    const int& getId() const { return id; }
    const std::string& getNom() const { return nom; }
    const Motif& getMotif() const { return motifExige; }
    bool verifierMotif(const PlateauPersonnel& plateau, const Coordonnee& origine) const;
    virtual int calculerPoints(const PlateauPersonnel& p) const = 0;

    virtual bool peutPlacerCube() const = 0;
    virtual void placerCube() = 0;
    virtual TypeCube getTypeCube() const = 0;

    virtual void afficher(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Carte& c);

// ==========================================
// CARTE ANIMAL
// ==========================================
class CarteAnimal : public Carte {
private:
    friend class Sauvegarde;
    int cubesMax;
    int cubesPlaces;

public:
    CarteAnimal(int idCard, const std::string& n, const std::vector<int>& paliers, const Motif& mExige)
        : Carte(idCard, n, paliers, mExige), cubesMax(paliers.size()), cubesPlaces(0) {}
    
    ~CarteAnimal() override = default;

    int calculerPoints(const PlateauPersonnel& p) const override;
    
    bool peutPlacerCube() const override { return cubesPlaces < cubesMax; }
    void placerCube() override { if (cubesPlaces < cubesMax) cubesPlaces++; }
    TypeCube getTypeCube() const override { return TypeCube::ANIMAL; }

    int getCubesMax() const { return cubesMax; }
    int getCubesPlaces() const { return cubesPlaces; }
    const std::vector<int>& getPaliers() const { return paliersDePoints; }

    void afficher(std::ostream& os) const override;
};

// ==========================================
// CARTE ESPRIT (ABSTRAITE)
// ==========================================
class CarteEsprit : public Carte {
private:
    // ££££££ SAUVEGARDE ££££££
    friend class Sauvegarde; //REFAIRE LA SAUVEGARDE CAR ERREUR DE VERSION
protected:
    bool cubePlace;

public:
    // On passe directement "paliers" à la classe parente Carte

    CarteEsprit(int idCard, const std::string& n, const std::vector<int>& paliers, const Motif& mExige)
        : Carte(idCard, n, paliers, mExige), cubePlace(false) {}

    virtual ~CarteEsprit() = default;

    bool peutPlacerCube() const override { return !cubePlace; }
    void placerCube() override { cubePlace = true; }
    TypeCube getTypeCube() const override { return TypeCube::ESPRIT; }

    bool estCubePlace() const { return cubePlace; }
    const std::vector<int>& getPaliers() const { return paliersDePoints; }

    void afficher(std::ostream& os) const override;

    // Reste abstraite car les filles définiront comment compter

    virtual int calculerPoints(const PlateauPersonnel& p) const override = 0;
};
// ==========================================
// CARTE QUANTITE (Ex: Biche, Hibou, Tortue)
// ==========================================
class CarteQuantite : public CarteEsprit {
private:
    // Permet d'accepter plusieurs empilements valides (ex: [MARRON, VERT] ou [MARRON, MARRON, VERT])
    std::vector<std::vector<CouleurJeton>> empilementsCibles;

public:
    CarteQuantite(int idCard, const std::string& n, const Motif& mExige,
                  const std::vector<std::vector<CouleurJeton>>& empilements,
                  const std::vector<int>& paliers)
        : CarteEsprit(idCard, n, paliers, mExige), empilementsCibles(empilements) {}

    int calculerPoints(const PlateauPersonnel& p) const override;
};

// ==========================================
// CARTE PAYSAGE (Ex: Lion, Papillon)
// ==========================================
class CartePaysage : public CarteEsprit {
private:
    std::vector<std::vector<CouleurJeton>> empilementsCibles;

public:

    CartePaysage(int idCard, const std::string& n, const Motif& mExige,
                 const std::vector<std::vector<CouleurJeton>>& empilements,
                 const std::vector<int>& paliers)
        : CarteEsprit(idCard, n, paliers, mExige), empilementsCibles(empilements) {}

    int calculerPoints(const PlateauPersonnel& p) const override;
};
} // namespace Harmonies

#endif // HARMONIES_CARTE_HPP
