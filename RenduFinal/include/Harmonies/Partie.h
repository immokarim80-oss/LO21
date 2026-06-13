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
    friend class Sauvegarde;
    int indexJoueurActif;
    bool modeEspritActif;
    std::vector<Joueur> joueurs;
    Sac sac;
    PiocheAnimal piocheAnimal;
    PiocheEsprit piocheEsprit;
    PlateauCentral plateauCentral;
    bool aChoisiEmplacement = false;
    bool aPiocheCarte = false;
    bool aDefausseCarteCentrale = false;
    RaisonFinPartie raisonFinPartie = RaisonFinPartie::NON_TERMINEE;

public:
    Partie(int nbJoueurs = 2, const std::vector<std::string>& nomsJoueurs = {"Joueur1", "Joueur2"}, char facePlateau = 'A', bool espritActif = false);
    ~Partie() = default;

    Partie(const Partie&) = delete;
    Partie& operator=(const Partie&) = delete;

    void demarrerPartie();
    void remplirEmplacements();
    void tourSuivant();
    void remplirCartesVisibles();
    RaisonFinPartie verifierFinPartie() const;
    void calculerScores();
    
    // Actions du tour
    bool placerCubeAnimalJoueurActif(int indexCarteActive, Coordonnee cible);
    bool placerCubeEspritJoueurActif(Coordonnee cible);
    bool prendreEtPoserJetonsJoueurActif(int indexEmplacement, std::vector<Coordonnee> cibles);
    bool choisirEmplacement(int indexEmplacement);
    bool placerJetonUnParUn(Coordonnee coord, Jeton jeton);
    bool terminerTour();

    Sac& getSac(){ return sac; }
    const std::vector<Joueur>& getJoueurs() const { return joueurs; }
    std::vector<Joueur>& getJoueursModifiables() { return joueurs; }
    int getIndexJoueurActif() const { return indexJoueurActif; }
    bool getModeEspritActif() const { return modeEspritActif; }
    Joueur& getJoueurActif() { return joueurs[indexJoueurActif]; }

    const PlateauCentral& getPlateauCentral() const { return plateauCentral; }
    const PiocheAnimal& getPiocheAnimal() const { return piocheAnimal; }
    const PiocheEsprit& getPiocheEsprit() const { return piocheEsprit; }
    bool aChoisiEmplacementCentral() const { return aChoisiEmplacement; }
    bool aDejaPiocheCarte() const { return aPiocheCarte; }
    
    bool piocherCarteAnimalJoueurActif(int indexCarte);
    bool defausserCarteAnimalCentrale(int indexCarte);

    bool estModeSolo() const { return joueurs.size() == 1; }
    bool aDejaDefausseCarteCentrale() const { return aDefausseCarteCentrale; }

    int calculerScoreSoleil() const;
};

std::ostream& operator<<(std::ostream& os, const Partie& p);

} // namespace Harmonies

#endif // HARMONIES_PARTIE_HPP
