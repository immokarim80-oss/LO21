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
    bool verifierMotif(const PlateauPersonnel& plateau) const;
    virtual int calculerPoints(const PlateauPersonnel& p) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Carte& c);

// ==========================================
// CARTE ANIMAL
// ==========================================
class CarteAnimal : public Carte {
private:
    std::vector<Cube> cubes;

public:
    CarteAnimal(int idCard, const std::string& n, const std::vector<int>& paliers, const Motif& mExige)
        : Carte(idCard, n, paliers, mExige) {}
    
    ~CarteAnimal() override = default;

    int calculerPoints(const PlateauPersonnel& p) const override;
    const std::vector<Cube>& getCubes() const { return cubes; }
};

// ==========================================
// CARTE ESPRIT
// ==========================================
class CarteEsprit : public Carte {
private:
    std::vector<Motif> motifs;
    Cube cube;

public:
    CarteEsprit(int idCard, const std::string& n, const std::vector<int>& paliers, const Motif& mExige, const std::vector<Motif>& mExtras = {}) 
        : Carte(idCard, n, paliers, mExige), motifs(mExtras), cube(TypeCube::ESPRIT) {}
    
    ~CarteEsprit() override = default;

    int calculerPoints(const PlateauPersonnel& p) const override;
    CarteEsprit& ajouterMotif(const Motif& m) { motifs.push_back(m); return *this; }
    const std::vector<Motif>& getMotifs() const { return motifs; }
    const Cube& getCube() const { return cube; }
};

} // namespace Harmonies

#endif // HARMONIES_CARTE_HPP
