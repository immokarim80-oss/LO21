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
    void tourSuivant();
    bool verifierFinPartie() const;
    void calculerScores() const;

    Sac& getSac(){ return sac; }
    const std::vector<Joueur>& getJoueurs() const { return joueurs; }
    const PlateauCentral& getPlateauCentral() const { return plateauCentral; }
};

} // namespace Harmonies

#endif // HARMONIES_PARTIE_HPP
