#ifndef HARMONIES_CARTE_H
#define HARMONIES_CARTE_H

#include <string>
#include <vector>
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
    Motif motifExige;

public:
    Carte(int idCard, const std::string& n) : id(idCard), nom(n), motifExige(n) {}
    virtual ~Carte() = default;

    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    const Motif& getMotif() const { return motifExige; }
    bool verifierMotif(const PlateauPersonnel& plateau) const;
    virtual int calculerPoints(const PlateauPersonnel& p) const = 0;
};

// ==========================================
// CARTE ANIMAL
// ==========================================
class CarteAnimal : public Carte {
private:
    std::vector<int> paliersDePoints;
    std::vector<Cube> cubes;

public:
    CarteAnimal(int idCard, const std::string& n, const std::vector<int>& paliers)
        : Carte(idCard, n), paliersDePoints(paliers) {}
    
    ~CarteAnimal() override = default;

    int calculerPoints(const PlateauPersonnel& p) const override;
    const std::vector<Cube>& getCubes() const { return cubes; }
};

// ==========================================
// CARTE ESPRIT
// ==========================================
class CarteEsprit : public Carte {
private:
    std::vector<ConditionScoring> conditions;
    Cube cube;

public:
    CarteEsprit(int idCard, const std::string& n) 
        : Carte(idCard, n), cube(TypeCube::ESPRIT) {}
    
    ~CarteEsprit() override = default;

    int calculerPoints(const PlateauPersonnel& p) const override;
    const std::vector<ConditionScoring>& getConditions() const { return conditions; }
    const Cube& getCube() const { return cube; }
};

} // namespace Harmonies

#endif // HARMONIES_CARTE_HPP
