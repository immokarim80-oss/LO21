#include "Harmonies/PlateauPersonnel.h"

#include "Harmonies/HarmoniesException.h"
#include <string>

namespace Harmonies {

PlateauPersonnel::PlateauPersonnel(char face) : nbCasesMax(19), nbCasesVides(19) {

    std::vector<Coordonnee> coordsFace;

    if (face == 'A' || face == 'a') {
        coordsFace = {
            {2, 3},
            {0, 2}, {1, 2}, {2, 2},
            {-2, 1}, {-1, 1}, {0, 1}, {1, 1}, {2, 1},
            {-2, 0}, {-1, 0}, {0, 0}, {1, 0}, {2, 0},
            {-2, -1}, {-1, -1}, {0, -1}, {1, -1}, {2, -1},
            {-2, -2}, {-1, -2}, {0, -2},
            {-2, -3}
        };
    }
    else if (face == 'B' || face == 'b') {
        coordsFace = {
            {3, 3},
            {1, 2}, {2, 2}, {3, 2},
            {-1, 1}, {0, 1}, {1, 1}, {2, 1}, {3, 1},
            {-3, 0}, {-2, 0}, {-1, 0}, {0, 0}, {1, 0}, {2, 0}, {3, 0},
            {-3, -1}, {-2, -1}, {-1, -1}, {0, -1}, {1, -1},
            {-3, -2}, {-2, -2}, {-1, -2},
            {-3, -3}
        };
    }
    else {
        throw HarmoniesException("Face de plateau inconnue. Seules les faces A et B sont supportées.");
    }

    // Ajoute les paires (clé = coordonnées, valeur = Case) au dictionnaire grille
    for (const auto& c : coordsFace) {
        grille.emplace(std::make_pair(c, Case(c)));
    }
}
// grille.find(Coordonnée c) permet de trouver la case associées à ces coordonnées, si ce ne sont pas des coordonnées valides elle renvoie grille.end()
bool PlateauPersonnel::contientCase(const Coordonnee& c) const {
    return grille.find(c) != grille.end();
}

const Case& PlateauPersonnel::getCase(const Coordonnee& c) const {
    // Renvoie un pointeur sur une paire (clé = coordonnées, valeur = Case)
    auto paireTrouvee = grille.find(c);
    if (paireTrouvee == grille.end()) {
        throw HarmoniesException("Coordonnées invalides sur le plateau personnel");
    }
    // Renvoie la deuxieme valeur de la paire (clé = coordonnées, valeur = Case) donc la case trouvées aux coordonnées (x,y)
    return paireTrouvee->second;
}

Case& PlateauPersonnel::getCase(const Coordonnee& c) {
    auto it = grille.find(c);
    if (it == grille.end()) {
        throw HarmoniesException("Coordonnées invalides sur le plateau personnel");
    }
    return it->second;
}

std::ostream& operator<<(std::ostream& os, const PlateauPersonnel& plateau) {
    if (plateau.getGrille().empty()) return os;

    int min_x = 1000, max_x = -1000;
    int min_vRow = 1000, max_vRow = -1000;

    // 1. Calcul des bornes de la grille hexagonale axiale
    for (const auto& pair : plateau.getGrille()) {
        int x = pair.first.x;
        int y = pair.first.y;

        if (x < min_x) min_x = x;
        if (x > max_x) max_x = x;

        // La ligne visuelle est déterminée par la formule 2y - x
        int vRow = 2 * y - x;
        if (vRow < min_vRow) min_vRow = vRow;
        if (vRow > max_vRow) max_vRow = vRow;
    }

    // 2. Affichage ligne par ligne visuelle (de la plus haute à la plus basse)
    for (int vRow = max_vRow; vRow >= min_vRow; --vRow) {

        // Longueur max de la ligne (5 caractères par étape de x + une marge)
        int max_len = (max_x - min_x) * 5 + 10;
        std::string ligne(max_len, ' ');
        bool ligneVide = true;

        for (int x = min_x; x <= max_x; ++x) {

            int y_num = vRow + x;
            // Une case existe sur cette ligne visuelle uniquement si y_num est pair
            if (y_num % 2 == 0) {
                int y = y_num / 2;
                Coordonnee c{x, y};

                if (plateau.contientCase(c)) {
                    ligneVide = false;

                    int pos = (x - min_x) * 5;
                    
                    // Formatage pour afficher le jeton ou une case vide (toujours 7 caractères pour s'aligner)
                    std::string cell;
                    const Case& casePlateau = plateau.getCase(c);
                    const auto& jetons = casePlateau.getJetons();
                    
                    if (jetons.empty()) {
                        cell = " [   ] ";
                    } else {
                        std::string stackStr = "";
                        for (const auto& j : jetons) {
                            stackStr += couleurToChar(j.getCouleur());
                        }
                        // On complète avec des espaces si on n'a pas 3 jetons
                        while (stackStr.length() < 3) {
                            stackStr += " ";
                        }
                        // Cela donne exactement 7 caractères : " [" (2) + stackStr (3) + "] " (2)
                        cell = " [" + stackStr + "] ";
                    }

                    // Insertion de la cellule formatée dans la ligne d'affichage courante
                    for (size_t i = 0; i < cell.length() && (pos + i) < ligne.length(); ++i) {
                        ligne[pos + i] = cell[i];
                    }
                }
            }
        }

        // 3. Impression de la ligne générée
        if (!ligneVide) {
            // Nettoyage des espaces de fin de ligne pour éviter de polluer la console
            ligne.erase(ligne.find_last_not_of(" ") + 1);
            os << ligne << "\n";
        }
    }
    return os;
}

} // namespace Harmonies
