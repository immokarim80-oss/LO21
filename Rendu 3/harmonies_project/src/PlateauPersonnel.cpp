#include "Harmonies/PlateauPersonnel.h"

#include "Harmonies/HarmoniesException.h"
#include <string>
#include <queue>
#include <set>
#include <vector>

namespace Harmonies {

PlateauPersonnel::PlateauPersonnel(char face) : nbCasesMax(19), nbCasesVides(19), facePlateau(face) {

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

std::vector<Coordonnee> PlateauPersonnel::getVoisins(const Coordonnee& c) const {
    return {
        {c.x + 1, c.y}, {c.x - 1, c.y},
        {c.x, c.y + 1}, {c.x, c.y - 1},
        {c.x + 1, c.y + 1}, {c.x - 1, c.y - 1}
    };
}

void PlateauPersonnel::afficher(std::ostream& os, bool afficherCoordonnees) const {
    if (grille.empty()) return;

    int min_x = 1000, max_x = -1000;
    int min_vRow = 1000, max_vRow = -1000;

    // 1. Calcul des bornes de la grille hexagonale axiale
    for (const auto& pair : grille) {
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

                if (contientCase(c)) {
                    ligneVide = false;

                    int pos = (x - min_x) * 5;
                    
                    std::string cell;
                    if (afficherCoordonnees) {
                        cell = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
                        while (cell.length() < 7) cell += " ";
                    } else {
                        const Case& casePlateau = getCase(c);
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
                            cell = " [" + stackStr + "] ";
                        }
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
}

std::ostream& operator<<(std::ostream& os, const PlateauPersonnel& plateau) {
    plateau.afficher(os, false);
    return os;
}



//************* */
// STEVE
//*************
//  SCORING batiment 
//*************************************************************** */
// Règle harmonies
//   Un Bâtiment = 1 jeton rouge posé sur 1 jeton ROUGE/GRIS/MARRON (pile de hauteur 2).
//   Il rapporte 5 points sil est entouré d'au moins 3 couleurs diffrente parmi ses
//   voisins. Seul le jeton du dessus de chaque voisin est pris en compte sinon, il rapporte 0 point.

int PlateauPersonnel::calculerPointsBatiments() const {
    int score = 0;

    // Ici je parcours toutes les cases de la grille 
    for (const auto& [coord, cas] : grille) {
        const auto& pile = cas.getJetons();

        if (pile.size() != 2) continue;// seules les piles a 2 jetons m'intéresse

        if (pile[1].getCouleur() != CouleurJeton::ROUGE) continue;

        CouleurJeton base = pile[0].getCouleur();
        if (base != CouleurJeton::ROUGE &&
            base != CouleurJeton::GRIS  &&
            base != CouleurJeton::MARRON) continue;

        // Ici j'utilise un dictionnaire std::set<CouleurJeton> parce qu'un set ne stocke que des valeurs uniques et compte auto les couleurs voisins différents .
        std::set<CouleurJeton> couleursVoisins;

        for (const Coordonnee& voisin : getVoisins(coord)) {
            if (!contientCase(voisin)) continue;

            const auto& pileVoisin = grille.at(voisin).getJetons();
            if (!pileVoisin.empty()) {
                couleursVoisins.insert(pileVoisin.back().getCouleur());
            }
        }

        // règle du jeu : 3 couleurs distinctes autour du Bâtiment +5 points
        if (couleursVoisins.size() >= 3) {
            score += 5;
        }
    }
    return score;
}



// SCORING eau face A
// "******************************

//   je compte le nombre de jetons sur le plus court chemin entre les deux extrémités
//   Barème : longueur 1=2pts, 2=4, 3=6, 4=8, 5=11, 6=15, puis +4 pts par jeton 
//NB: j'utilise ici l'algo BFS

int PlateauPersonnel::calculerPointsRiviereFaceA(bool getLongueur) const {

    static const std::vector<int> table = {0, 2, 4, 6, 8, 11, 15};// le bareme des pts

    std::vector<Coordonnee> cellulesBleu;// pour totaliser les cases de jetton bleu
    for (const auto& [coord, cas] : grille) {
        const auto& pile = cas.getJetons();
        if (!pile.empty() && pile.back().getCouleur() == CouleurJeton::BLEU) {
            cellulesBleu.push_back(coord);
        }
    }

    if (cellulesBleu.empty()) return 0;
    // Ce dictionnaire associer une coordonnée à un booléen pour vérifier les cases déja visitées lors du comptage
    std::map<Coordonnee, bool> visite;
    for (const Coordonnee& c : cellulesBleu) visite[c] = false;

    int meilleureLongueur = 0;

    for (const Coordonnee& depart : cellulesBleu) {
        if (visite.at(depart)) continue;  // déjà traitée dans une composante précédente

        //  pour trouver toutes les cases de cette composante connexe bleue 
        std::vector<Coordonnee> composante;
        {
            std::queue<Coordonnee> file;
            file.push(depart);
            visite[depart] = true;

            while (!file.empty()) {
                Coordonnee courant = file.front();
                file.pop();
                composante.push_back(courant);

                for (const Coordonnee& v : getVoisins(courant)) {
                    if (visite.count(v) && !visite.at(v)) {
                        visite[v] = true;
                        file.push(v);
                    }
                }
            }
        }

        auto bfsDepuis = [&composante, this](const Coordonnee& src) -> std::pair<Coordonnee, int> {

            std::map<Coordonnee, int> dist;
            for (const Coordonnee& c : composante) dist[c] = -1;
            dist[src] = 0;

            std::queue<Coordonnee> q;
            q.push(src);

            Coordonnee laPlusLoin = src;
            int distMax = 0;

            while (!q.empty()) {
                Coordonnee cur = q.front();
                q.pop();

                for (const Coordonnee& v : getVoisins(cur)) {
                    // Ici je ne visite que les voisins présents dans "dist"
                    // (donc dans la composante) et pas encore atteints (dist == -1).
                    if (dist.count(v) && dist.at(v) == -1) {
                        dist[v] = dist.at(cur) + 1;
                        q.push(v);

                        // Ici je mets à jour le nœud le plus loin vu jusqu'ici
                        // parce qu'à la fin du BFS ce sera l'extrémité de la rivière.
                        if (dist.at(v) > distMax) {
                            distMax = dist.at(v);
                            laPlusLoin = v;
                        }
                    }
                }
            }
            return {laPlusLoin, distMax};
        };

        Coordonnee u = bfsDepuis(composante[0]).first;

        auto [extremite, distAretes] = bfsDepuis(u);
        (void)extremite;  // non utilisée, on ne veut que la distance

        int longueur = distAretes + 1;
        if (longueur > meilleureLongueur) meilleureLongueur = longueur;
    }

    // Pour vérifications
    if (getLongueur) return meilleureLongueur;

    // --- application du barème ---
    if (meilleureLongueur == 0) return 0;

    if (meilleureLongueur <= 6) {
        return table[meilleureLongueur];// d'apres le tableau de bareme fait plus haut
    }

    // Ici j'ajoute 4 points par jeton au-delà de 6 parce que c'est la règle officielle
    return table[6] + (meilleureLongueur - 6) * 4;
}

int PlateauPersonnel::calculerPointsRiviere(bool getLongueur) const {
    if (facePlateau == 'A' || facePlateau == 'a') {
        return calculerPointsRiviereFaceA(getLongueur);
    } else if (facePlateau == 'B' || facePlateau == 'b') {
        // TODO: Implémenter calculerPointsRiviereFaceB()
        return 0;
    }
    return 0;
}

} // namespace Harmonies
