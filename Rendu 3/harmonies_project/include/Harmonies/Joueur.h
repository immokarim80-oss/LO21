#ifndef HARMONIES_JOUEUR_HPP
#define HARMONIES_JOUEUR_HPP

#include <string>
#include <vector>
#include "PlateauPersonnel.h"
#include "Carte.h"
#include <memory>

namespace Harmonies {

class PlateauCentral;

class Joueur {
private:
    std::string nom;
    int scoreTotal;
    PlateauPersonnel plateau;
    std::vector<std::unique_ptr<CarteAnimal>> cartesAnimal;
    std::unique_ptr<CarteEsprit> carteEsprit;

public:
    explicit Joueur(const std::string& n, char face = 'A');

    const std::string& getNom() const { return nom; }
    int getScore() const { return scoreTotal; }
    void ajouterScore(int points) { scoreTotal += points; }
    
    const PlateauPersonnel& getPlateau() const { return plateau; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesAnimal() const { return cartesAnimal; }
    const CarteEsprit* getCarteEsprit() const { return carteEsprit.get(); }
    
    void jouerTour(PlateauCentral& plateauC);
};

std::ostream& operator<<(std::ostream& os, const Joueur& j);

} // namespace Harmonies

#endif // HARMONIES_JOUEUR_HPP
