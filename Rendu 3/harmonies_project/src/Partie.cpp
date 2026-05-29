#include "Harmonies/Partie.h"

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
    while (plateauCentral.getCartesVisibles().size() < 5 && !piocheAnimal.estVide()) {
        // On pioche une carte et on l'ajoute au plateau central
        std::unique_ptr<CarteAnimal> carte = piocheAnimal.piocherAnimal();
        if (carte != nullptr) {
            plateauCentral.ajouterCarte(std::move(carte));
        }
    }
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
