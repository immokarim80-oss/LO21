#include "Harmonies/Motif.h"
#include "Harmonies/PlateauPersonnel.h"

namespace Harmonies {

// Motif
Motif& Motif::ajouterElement(int dx, int dy, const std::vector<std::vector<CouleurJeton>>& empilement) {
    elements.emplace_back(dx, dy, empilement);
    return *this;
}

bool Motif::estPresent(const PlateauPersonnel& p, const Coordonnee& origine) const {
    /*
     * Les motifs sont représentés par des élémentsMotifs (empilements de jetons)
     * avec des coordonnées x,y qui correspondent aux distances relatives par rapport à
     * l'élémentsMotifs (l'empilement) avec le cube qui sera en (dx,dy) = (0,0)
     * Les coordonnées axiales permettent alors de faire des rotations de 60 degrés avec x' = y, y' = y - x
    */

    // On teste toutes les rotations possibles
    for (int rot = 0; rot < 6; ++rot) {
        bool match = true; // Gère la vérification du motif

        // On récupère les elementsMotifs du Motif courant puis on applique les rotations sur leurs coordonnées dx,dy
        for (const auto& elem : elements) {
            int dx = elem.getDx();
            int dy = elem.getDy();
            
            // Appliquer la rotation 'rot' fois (horaire: x' = y, y' = y - x)
            for (int r = 0; r < rot; ++r) {
                int temp_dx = dy;
                int temp_dy = dy - dx;
                dx = temp_dx;
                dy = temp_dy;
            }

            // On récupère la coordonnée cible à vérifier pour l'elementMotif courant à partir du nouveau décalage
            Coordonnee cible = {origine.x + dx, origine.y + dy};
            
            // Coordonnées de case n'existe pas
            if (!p.contientCase(cible)) {
                match = false;
                break;
            }
            
            const Case& c = p.getCase(cible);
            const auto& jetons = c.getJetons();
            const auto& empilementRequis = elem.getEmpilementRequis();
            
            if (jetons.size() != empilementRequis.size()) {
                match = false;
                break;
            }
            
            bool stackMatch = true;
            for (size_t i = 0; i < jetons.size(); ++i) {
                CouleurJeton couleurCourante = jetons[i].getCouleur();
                const auto& couleursPermises = empilementRequis[i];
                
                bool trouve = false;
                for (CouleurJeton cp : couleursPermises) {
                    if (cp == couleurCourante) {
                        trouve = true;
                        break;
                    }
                }
                if (!trouve) {
                    stackMatch = false;
                    break;
                }
            }
            
            if (!stackMatch) {
                match = false;
                break;
            }
        }
        
        if (match) {
            return true;
        }
    }
    return false;
}

std::vector<Coordonnee> Motif::trouverToutesOccurrences(const PlateauPersonnel& p) const {
    std::vector<Coordonnee> resultats;
    for (const auto& pair : p.getGrille()) {
        if (estPresent(p, pair.first)) {
            resultats.push_back(pair.first);
        }
    }
    return resultats;
}

void Motif::afficher(std::ostream& os, bool avecCube) const {
    if (elements.empty()) return;

    int min_x = 1000, max_x = -1000;
    int min_vRow = 1000, max_vRow = -1000;

    for (const auto& elem : elements) {
        int x = elem.getDx();
        int y = elem.getDy();
        if (x < min_x) min_x = x;
        if (x > max_x) max_x = x;
        int vRow = 2 * y - x;
        if (vRow < min_vRow) min_vRow = vRow;
        if (vRow > max_vRow) max_vRow = vRow;
    }

    for (int vRow = max_vRow; vRow >= min_vRow; --vRow) {
        int max_len = (max_x - min_x) * 5 + 10;
        std::string ligne(max_len, ' ');
        bool ligneVide = true;

        for (int x = min_x; x <= max_x; ++x) {
            int y_num = vRow + x;
            if (y_num % 2 == 0) {
                int y = y_num / 2;
                
                const ElementMotif* trouve = nullptr;
                for (const auto& elem : elements) {
                    if (elem.getDx() == x && elem.getDy() == y) {
                        trouve = &elem;
                        break;
                    }
                }

                if (trouve) {
                    ligneVide = false;
                    int pos = (x - min_x) * 5;
                    
                    std::string stackStr = "";
                    const auto& req = trouve->getEmpilementRequis();
                    for (size_t k = 0; k < req.size(); ++k) {
                        for (CouleurJeton c : req[k]) {
                            stackStr += couleurToChar(c);
                        }
                        if (k + 1 < req.size()) {
                            stackStr += "/";
                        }
                    }
                    
                    // Centrage dans un espace de 5 caractères pour que la cellule fasse au moins 7 caractères
                    if (stackStr.length() < 5) {
                        int pad = 5 - stackStr.length();
                        std::string leftPad(pad / 2, ' ');
                        std::string rightPad(pad - pad / 2, ' ');
                        stackStr = leftPad + stackStr + rightPad;
                    }
                    
                    std::string cell;
                    if (avecCube && trouve->getDx() == 0 && trouve->getDy() == 0) {
                        cell = "[" + stackStr + "C]";
                    } else {
                        cell = "[" + stackStr + "]";
                    }

                    for (size_t i = 0; i < cell.length() && (pos + i) < ligne.length(); ++i) {
                        ligne[pos + i] = cell[i];
                    }
                }
            }
        }
        if (!ligneVide) {
            ligne.erase(ligne.find_last_not_of(" ") + 1);
            os << ligne << "\n";
        }
    }
}

std::ostream& operator<<(std::ostream& os, const Motif& m) {
    m.afficher(os, true);
    return os;
}

// ElementMotif & ConditionScoring: mostly inline or simple constructors already in header

} // namespace Harmonies
