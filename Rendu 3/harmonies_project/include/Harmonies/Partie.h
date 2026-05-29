#ifndef HARMONIES_PARTIE_H
#define HARMONIES_PARTIE_H

#include <string>
#include <vector>
#include "Joueur.h"
#include "Sac.h"
#include "Pioche.h"
#include "PlateauCentral.h"


namespace Harmonies {

class Partie {
private:
    int indexJoueurActif;
    std::string mode;
    std::vector<Joueur> joueurs;
    Sac sac;
    PiocheAnimal piocheAnimal;
    PiocheEsprit piocheEsprit;
    PlateauCentral plateauCentral;

public:
    Partie();
    ~Partie() = default;

    Partie(const Partie&) = delete;
    Partie& operator=(const Partie&) = delete;

    void demarrerPartie();
    void remplirEmplacements();
    void tourSuivant();
    void remplirCartesVisibles();
    bool verifierFinPartie() const;
    void calculerScores() const;

    Sac& getSac(){ return sac; }
    const std::vector<Joueur>& getJoueurs() const { return joueurs; }
    const PlateauCentral& getPlateauCentral() const { return plateauCentral; }
    const PiocheAnimal& getPiocheAnimal() const { return piocheAnimal; }
    const PiocheEsprit& getPiocheEsprit() const { return piocheEsprit; }
};

std::ostream& operator<<(std::ostream& os, const Partie& p);

} // namespace Harmonies

#endif // HARMONIES_PARTIE_HPP
