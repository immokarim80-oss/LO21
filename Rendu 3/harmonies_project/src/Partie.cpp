#include "Harmonies/Partie.h"
#include "Harmonies/HarmoniesException.h"

namespace Harmonies {

Partie::Partie() 
    : indexJoueurActif(0), 
      plateauCentral(2) // Default nbJoueurs = 2
{
    // Ajout avec emplace_back pour les vecteurs permet de ne pas recopier totalement la mémoire du tableau a un autre endroit quand on ajoute un nouveau joueur
    // TO DO CHANGER
    // Création de joueurs fictifs pour les tests
    joueurs.emplace_back("Joueur1", 'A');
    joueurs.emplace_back("Joueur2", 'A');
}

void Partie::demarrerPartie() {
    remplirEmplacements();
    remplirCartesVisibles();
    // TODO: Autres initialisations (cartes visibles, etc.)
}

void Partie::remplirEmplacements() {
    for (auto& emp : plateauCentral.getEmplacementsModifiables()) {
        if (emp.estVide()) {
            std::vector<Jeton> jetonsPioches = sac.piocher(3);
            for (const auto& j : jetonsPioches) {
                emp.ajouterJeton(j);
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
    if (aPiocheCarte) return false;
    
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
    joueurActif.getPlateau().getCase(cible).validerPoseCubeAnimal();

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

bool Partie::prendreEtPoserJetonsJoueurActif(int indexEmplacement, std::vector<Coordonnee> cibles) {
    if (indexJoueurActif < 0 || indexJoueurActif >= static_cast<int>(joueurs.size())) {
        throw HarmoniesException("L'index du joueur actif est invalide.");
    }
    if (aJoueJetons) return false;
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
    
    aJoueJetons = true;
    return true;
}

bool Partie::terminerTour() {
    if (!aJoueJetons) {
        return false;
    }
    
    remplirCartesVisibles();
    
    if (joueurs.size() == 1) {
        plateauCentral.viderEmplacements();
    }
    remplirEmplacements();
    
    tourSuivant();
    aJoueJetons = false;
    aPiocheCarte = false;
    return true;
}

bool Partie::verifierFinPartie() const {
    // TODO: Implementation
    return false;
}

void Partie::calculerScores() const {
    // TODO: Implementation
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
