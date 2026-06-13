#include "Harmonies/Partie.h"
#include "Harmonies/HarmoniesException.h"

namespace Harmonies {

Partie::Partie(int nbJoueurs, const std::vector<std::string>& nomsJoueurs, char facePlateau, bool espritActif)
    : indexJoueurActif(0),
      modeEspritActif(espritActif),
      plateauCentral(nbJoueurs) 
{
    // ************************A FAIRE COMPRENDRE CA :
    // Limiter le nombre de joueurs à la taille du tableau des noms (sécurité)
    int limit = std::min(nbJoueurs, static_cast<int>(nomsJoueurs.size()));
    for (int i = 0; i < limit; ++i) {
        joueurs.emplace_back(nomsJoueurs[i], facePlateau);
    }
}

void Partie::demarrerPartie() {
    remplirEmplacements();
    remplirCartesVisibles();
    
    if (modeEspritActif) {
        for (auto& joueur : joueurs) {
            // Piocher 2 cartes au lieu d'une pour le choix initial
            for (int i = 0; i < 2; ++i) {
                std::unique_ptr<CarteEsprit> carte = piocheEsprit.piocherEsprit();
                if (carte) {
                    joueur.ajouterChoixEspritInitial(std::move(carte));
                }
            }
        }
    }
}

void Partie::remplirEmplacements() {
    for (auto& emp : plateauCentral.getEmplacementsModifiables()) {
        if (emp.estVide()) {
            std::vector<Jeton> jetonsPioches = sac.piocher(3);
            for (const auto& j : jetonsPioches) {
                emp.ajouterJeton(j);
            }
            if (jetonsPioches.size() < 3) {
                // Le sac est vide et ne peut pas remplir complètement l'emplacement
                if (raisonFinPartie == RaisonFinPartie::NON_TERMINEE) {
                    raisonFinPartie = RaisonFinPartie::PLUS_DE_JETONS;
                }
            }
        }
    }
}

void Partie::remplirCartesVisibles() {
    // Tant qu'il y a moins de 5 cartes visibles et que la pioche n'est pas vide
    while (plateauCentral.getCartesAnimalVisibles().size() < 5 && !piocheAnimal.estVide()) {
        // On pioche une carte et on l'ajoute au plateau central
        std::unique_ptr<CarteAnimal> carte = piocheAnimal.piocherAnimal();
        if (carte != nullptr) {
            plateauCentral.ajouterCarteAnimal(std::move(carte));
        }
    }
}

void Partie::tourSuivant() {
    indexJoueurActif = (indexJoueurActif + 1) % joueurs.size();
}

// index de 1 à 5 et non de 0 à 4
bool Partie::piocherCarteAnimalJoueurActif(int indexCarte) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (aPiocheCarte) return false;
    if (estModeSolo() && aDefausseCarteCentrale) return false;
    
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif (" + std::to_string(indexJoueurActif) + ") est invalide.");
    }
    
    Joueur& joueurActif = joueurs[indexJoueurActif];
    if (joueurActif.peutPrendreCarteAnimal()) {
        std::unique_ptr<CarteAnimal> carte = plateauCentral.prendreCarteAnimal(indexCarte - 1);
        if (carte != nullptr) {
            joueurActif.ajouterCarteAnimal(std::move(carte));
            aPiocheCarte = true;
            return true;
        }
    }
    return false;
}

bool Partie::placerCubeAnimalJoueurActif(int indexCarteActive, Coordonnee cible) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }

    Joueur& joueurActif = joueurs[indexJoueurActif];
    const auto& cartesActives = joueurActif.getCartesAnimalActives();
    
    if (indexCarteActive < 0 || indexCarteActive >= static_cast<int>(cartesActives.size())) {
        return false;
    }
    
    auto& carte = cartesActives[indexCarteActive];

    if (!joueurActif.getPlateau().contientCase(cible)) {
        throw HarmoniesException("Coordonnées invalides : la case n'existe pas.");
    }
    
    // Vérification si la case cible peut recevoir un cube
    // Cela lève une exception si la case est vide de jetons ou a déjà un cube.
    joueurActif.getPlateau().getCase(cible).validerPoseCube();

    // Vérification géométrique du Motif
    if (carte->verifierMotif(joueurActif.getPlateau(), cible)) {
        
        // Pose du cube
        Cube nouveauCube(carte->getTypeCube());
        joueurActif.getPlateauModifiable().getCase(cible).ajouterCube(nouveauCube);
        
        carte->placerCube();
        
        // Si la carte est terminée (donc on ne peut plus placer de cubes), on la défausse
        bool terminee = !carte->peutPlacerCube();
        if (terminee) {
            joueurActif.defausserCarteAnimal(indexCarteActive);
        }
        return true;
    }
    
    return false;
}

bool Partie::placerCubeEspritJoueurActif(Coordonnee cible) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }

    Joueur& joueurActif = joueurs[indexJoueurActif];
    CarteEsprit* carte = joueurActif.getCarteEspritModifiable();
    
    if (carte == nullptr) {
        return false;
    }

    if (!carte->peutPlacerCube()) {
        throw HarmoniesException("Le cube a deja ete place sur cette carte Esprit.");
    }

    if (!joueurActif.getPlateau().contientCase(cible)) {
        throw HarmoniesException("Coordonnees invalides : la case n'existe pas.");
    }
    
    // Vérification si la case cible peut recevoir un cube
    joueurActif.getPlateau().getCase(cible).validerPoseCube();

    // Vérification géométrique du Motif
    if (carte->verifierMotif(joueurActif.getPlateau(), cible)) {
        
        // Pose du cube
        Cube nouveauCube(carte->getTypeCube());
        joueurActif.getPlateauModifiable().getCase(cible).ajouterCube(nouveauCube);
        
        carte->placerCube();
        
        return true;
    }
    
    return false;
}

bool Partie::prendreEtPoserJetonsJoueurActif(int indexEmplacement, std::vector<Coordonnee> cibles) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }
    if (aChoisiEmplacement) return false;
    if (cibles.size() != 3) return false;
    if (indexEmplacement < 0 || indexEmplacement >= static_cast<int>(plateauCentral.getEmplacements().size())) return false;
    
    auto& emplacement = plateauCentral.getEmplacementsModifiables()[indexEmplacement];
    if (emplacement.estVide()) return false;
    
    Joueur& joueurActif = joueurs[indexJoueurActif];
    PlateauPersonnel& plateau = joueurActif.getPlateauModifiable();
    
    // 1. On vérifie d'abord que TOUTES les cibles existent
    for (const auto& cible : cibles) {
        if (!plateau.contientCase(cible)) {
            throw HarmoniesException("Coordonnées invalides : une ou plusieurs cases n'existent pas.");
        }
    }

    // On extrait les jetons
    std::vector<Jeton> jetons = emplacement.vider();
    
    // On essaie de les placer
    bool succes = true;
    size_t i = 0;
    for (; i < 3; ++i) {
        if (!plateau.getCase(cibles[i]).ajouterJeton(jetons[i])) {
            succes = false;
            break;
        }
    }

    if (!succes) {
        // Rollback : On retire les jetons placés (j<i donc on s'arrete avant les jetons pas encore placés)
        for (size_t j = 0; j < i; ++j) {
            plateau.getCase(cibles[j]).retirerDernierJeton();
        }
        // On remet les jetons dans l'emplacement central
        for (const auto& jeton : jetons) {
            emplacement.ajouterJeton(jeton);
        }
        throw HarmoniesException("Empilement invalide. Action annulée et jetons remis à leur place.");
    }
    
    aChoisiEmplacement = true;
    joueurActif.viderJetonsAPlacer();
    return true;
}

bool Partie::choisirEmplacement(int indexEmplacement) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }
    if (aChoisiEmplacement) return false;
    if (indexEmplacement < 0 || indexEmplacement >= static_cast<int>(plateauCentral.getEmplacements().size())) return false;
    
    auto& emplacement = plateauCentral.getEmplacementsModifiables()[indexEmplacement];
    if (emplacement.estVide()) return false;
    
    Joueur& joueurActif = joueurs[indexJoueurActif];
    std::vector<Jeton> jetons = emplacement.vider();
    joueurActif.setJetonsAPlacer(jetons);
    
    aChoisiEmplacement = true;
    return true;
}

bool Partie::placerJetonUnParUn(Coordonnee coord, Jeton jeton) {
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }
    
    if (!aChoisiEmplacement) {
        throw HarmoniesException("Aucun emplacement central n'a ete choisi.");
    }
    
    Joueur& joueurActif = joueurs[indexJoueurActif];
    const std::vector<Jeton>& jetonsAPlacer = joueurActif.getJetonsAPlacer();
    
    // Vérifier si le jeton est dans les jetons à placer
    bool jetonTrouve = false;
    for (const auto& j : jetonsAPlacer) {
        if (j == jeton) {
            jetonTrouve = true;
            break;
        }
    }
    
    if (!jetonTrouve) {
        return false;
    }

    PlateauPersonnel& plateau = joueurActif.getPlateauModifiable();

    if (!plateau.contientCase(coord)) {
        throw HarmoniesException("Coordonnees invalides : la case n'existe pas.");
    }

    // Tenter d'ajouter le jeton sur le plateau
    if (plateau.getCase(coord).ajouterJeton(jeton)) {
        // Succès : on retire le jeton de la liste des jetons à placer
        joueurActif.retirerJetonAPlacer(jeton);
        return true;
    }
    
    return false;
}

bool Partie::defausserCarteAnimalCentrale(int indexCarte) {
    if (raisonFinPartie != RaisonFinPartie::NON_TERMINEE) return false;
    if (!estModeSolo()) return false;
    if (aDefausseCarteCentrale) return false;
    if (aPiocheCarte) return false;

    std::unique_ptr<CarteAnimal> carteRetiree = plateauCentral.prendreCarteAnimal(indexCarte);
    if (!carteRetiree) return false;

    // La carte retirée est simplement détruite (défaussée hors jeu)
    if (!piocheAnimal.estVide()) {
        std::unique_ptr<CarteAnimal> nouvelleCarte = piocheAnimal.piocherAnimal();
        if (nouvelleCarte) {
            plateauCentral.ajouterCarteAnimal(std::move(nouvelleCarte));
        }
    }

    aDefausseCarteCentrale = true;
    return true;
}

bool Partie::terminerTour() {
    if (!aChoisiEmplacement || !joueurs[indexJoueurActif].getJetonsAPlacer().empty()) {
        return false;
    }
    
    remplirCartesVisibles();
    
    if (joueurs.size() == 1) {
        plateauCentral.viderEmplacements();
    }
    // La vérification de fin de partie pour le manque de jetons pour remplir les emplacements est faite dans cette fonction
    remplirEmplacements();
    
    // Vérifier si le joueur actif a 2 cases vides ou moins sur son plateau
    if (joueurs[indexJoueurActif].getPlateau().getNombreCasesVides() <= 2) {
        if (raisonFinPartie == RaisonFinPartie::NON_TERMINEE) {
            raisonFinPartie = RaisonFinPartie::PLATEAU_REMPLI;
        }
    }

    tourSuivant();
    aChoisiEmplacement = false;
    aPiocheCarte = false;
    aDefausseCarteCentrale = false;
    return true;
}

RaisonFinPartie Partie::verifierFinPartie() const {
    return raisonFinPartie;
}

void Partie::calculerScores() {
    for (auto& joueur : joueurs) {
        int pointsPaysages = 0;
        pointsPaysages += joueur.getPlateau().calculerPointsBatiments();
        pointsPaysages += joueur.getPlateau().calculerPointsArbres();
        pointsPaysages += joueur.getPlateau().calculerPointsChamps();
        pointsPaysages += joueur.getPlateau().calculerPointsMontagnes();
        pointsPaysages += joueur.getPlateau().calculerPointsRiviere();
        
        int pointsAnimaux = 0;
        for (const auto& carte : joueur.getCartesAnimalActives()) {
            pointsAnimaux += carte->calculerPoints(joueur.getPlateau());
        }
        for (const auto& carte : joueur.getCartesAnimalSauvegardees()) {
            pointsAnimaux += carte->calculerPoints(joueur.getPlateau());
        }

        int pointsEsprit = 0;
        if (modeEspritActif && joueur.getCarteEsprit() != nullptr) {
            pointsEsprit = joueur.getCarteEsprit()->calculerPoints(joueur.getPlateau());
        }

        int scoreTotal = pointsPaysages + pointsAnimaux + pointsEsprit;
        joueur.ajouterScore(scoreTotal);
    }
}

int Partie::calculerScoreSoleil() const {
    if (!estModeSolo() || joueurs.empty()) return 0;

    const Joueur& joueur = joueurs[0];
    int points = joueur.getScore();

    // Conversion points → soleils de base
    int soleils = 0;
    if      (points >= 160) soleils = 8;
    else if (points >= 150) soleils = 7;
    else if (points >= 140) soleils = 6;
    else if (points >= 130) soleils = 5;
    else if (points >= 120) soleils = 4;
    else if (points >= 100) soleils = 3;
    else if (points >= 70)  soleils = 2;
    else if (points >= 40)  soleils = 1;

    // Bonus face : +1 sur face A
    if (joueur.getPlateau().getFacePlateau() == 'A' || joueur.getPlateau().getFacePlateau() == 'a') {
        soleils += 1;
    }

    // Bonus carte Esprit
    const CarteEsprit* esprit = joueur.getCarteEsprit();
    if (esprit == nullptr) {
        soleils += 2; // Pas de carte Esprit
    } else if (dynamic_cast<const CartePaysage*>(esprit) != nullptr) {
        soleils += 1; // Carte Paysage
    }
    // CarteQuantite : +0

    return soleils;
}

std::ostream& operator<<(std::ostream& os, const Partie& p) {
    os << "================ PARTIE ================\n";
    os << p.getPlateauCentral() << "\n";
    for (const auto& j : p.getJoueurs()) {
        os << j << "\n";
    }
    os << "========================================\n";
    return os;
}

} // namespace Harmonies
