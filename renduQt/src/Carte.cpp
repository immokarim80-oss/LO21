#include "Harmonies/Carte.h"
#include "Harmonies/PlateauPersonnel.h"
#include <map>
#include <queue>
#include <algorithm>

namespace Harmonies {

// Carte
bool Carte::verifierMotif(const PlateauPersonnel& plateau, const Coordonnee& origine) const {
    return motifExige.estPresent(plateau, origine);
}

void Carte::afficher(std::ostream& os) const {
    os << "=== CARTE : " << nom << " (ID: " << id << ") ===\n";
    os << "Motif exige :\n";
    os << motifExige;
}

std::ostream& operator<<(std::ostream& os, const Carte& c) {
    c.afficher(os);
    return os;
}

// CarteAnimal
int CarteAnimal::calculerPoints(const PlateauPersonnel& p) const {
    if (cubesPlaces == 0) return 0;
    return paliersDePoints[cubesPlaces - 1];
}

void CarteAnimal::afficher(std::ostream& os) const {
    Carte::afficher(os);
    os << "Cubes places : " << cubesPlaces << " / " << cubesMax << " [";
    for(size_t i=0; i<paliersDePoints.size(); ++i) {
        os << paliersDePoints[i] << (i < paliersDePoints.size() - 1 ? ", " : "");
    }
    os << " pts]\n";
}

// CarteEsprit (Affichage commun)
void CarteEsprit::afficher(std::ostream& os) const {
    Carte::afficher(os);
    os << "Esprit (Cube place : " << (cubePlace ? "Oui" : "Non") << ") [";
    for(size_t i=0; i<paliersDePoints.size(); ++i) {
        os << paliersDePoints[i] << (i < paliersDePoints.size() - 1 ? ", " : "");
    }
    os << " pts]\n";
}
// ====================================================
// CarteQuantite : Comptage d'occurrences isolées
// ====================================================
int CarteQuantite::calculerPoints(const PlateauPersonnel& p) const {
    if (!cubePlace) return 0;

    int occurrences = 0;

    for (const auto& [coord, case_] : p.getGrille()) {
        const auto& jetons = case_.getJetons();
        bool matchTrouve = false;

        for (const auto& cible : empilementsCibles) {
            if (jetons.size() == cible.size()) {
                bool correspond = true;
                for (size_t i = 0; i < jetons.size(); ++i) {
                    if (jetons[i].getCouleur() != cible[i]) {
                        correspond = false;
                        break;
                    }
                }
                if (correspond) {
                    matchTrouve = true;
                    break;
                }
            }
        }
        if (matchTrouve) occurrences++;
    }

    int score = 0;
    // Ajout du score par occurrence selon la limite de paliers disponibles
    for (int i = 0; i < occurrences && i < static_cast<int>(paliersDePoints.size()); ++i) {
        score += paliersDePoints[i];
    }
    return score;
}

// ====================================================
// CartePaysage : Comptage par zones contiguës (BFS)
// ====================================================
int CartePaysage::calculerPoints(const PlateauPersonnel& p) const {
    if (!cubePlace) return 0;

    int scoreTotal = 0;
    std::vector<Coordonnee> casesValides;

    // 1. Trouver toutes les cases qui matchent un des empilements
    for (const auto& [coord, case_] : p.getGrille()) {
        const auto& jetons = case_.getJetons();
        bool matchTrouve = false;

        for (const auto& cible : empilementsCibles) {
            if (jetons.size() == cible.size()) {
                bool correspond = true;
                for (size_t i = 0; i < jetons.size(); ++i) {
                    if (jetons[i].getCouleur() != cible[i]) {
                        correspond = false;
                        break;
                    }
                }
                if (correspond) {
                    matchTrouve = true;
                    break;
                }
            }
        }
        if (matchTrouve) casesValides.push_back(coord);
    }

    if (casesValides.empty()) return 0;

    // 2. BFS pour regrouper les cases connectées (Paysages)
    std::map<Coordonnee, bool> visite;
    for (const auto& c : casesValides) visite[c] = false;

    for (const auto& depart : casesValides) {
        if (visite[depart]) continue;

        int taillePaysage = 0;
        std::queue<Coordonnee> file;
        file.push(depart);
        visite[depart] = true;

        while (!file.empty()) {
            Coordonnee courant = file.front();
            file.pop();
            taillePaysage++;

            // On vérifie les voisins : s'ils sont dans "visite", c'est qu'ils font
            // partie des cases valides pour ce paysage.
            for (const Coordonnee& v : p.getVoisins(courant)) {
                if (visite.count(v) && !visite.at(v)) {
                    visite[v] = true;
                    file.push(v);
                }
            }
        }

        // 3. Attribution des points selon la taille
        if (taillePaysage > 0) {
            // Index sécurisé : on ne dépasse jamais le dernier palier
            int indexPalier = std::min(taillePaysage - 1, static_cast<int>(paliersDePoints.size()) - 1);
            scoreTotal += paliersDePoints[indexPalier];
        }
    }

    return scoreTotal;

}
    os << " pts]\n";
}

} // namespace Harmonies
