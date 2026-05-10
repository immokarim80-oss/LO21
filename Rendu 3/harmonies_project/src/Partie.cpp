#include "Harmonies/Partie.h"

namespace Harmonies {

Partie::Partie() 
    : indexJoueurActif(0), 
      plateauCentral(2) // Default nbJoueurs = 2
{
    // Ajout des Jetons dans le Sac
    sac.ajouterJetons(std::vector<Jeton> (23, Jeton (CouleurJeton::BLEU)));
    sac.ajouterJetons(std::vector<Jeton> (23, Jeton (CouleurJeton::GRIS)));
    sac.ajouterJetons(std::vector<Jeton> (21, Jeton (CouleurJeton::MARRON)));
    sac.ajouterJetons(std::vector<Jeton> (19, Jeton (CouleurJeton::VERT)));
    sac.ajouterJetons(std::vector<Jeton> (19, Jeton (CouleurJeton::JAUNE)));
    sac.ajouterJetons(std::vector<Jeton> (15, Jeton (CouleurJeton::ROUGE)));

    sac.melanger();
}

void Partie::demarrerPartie() {
    // TODO: Implementation
}

void Partie::tourSuivant() {
    // TODO: Implementation
}

bool Partie::verifierFinPartie() const {
    // TODO: Implementation
    return false;
}

void Partie::calculerScores() const {
    // TODO: Implementation
}

} // namespace Harmonies
