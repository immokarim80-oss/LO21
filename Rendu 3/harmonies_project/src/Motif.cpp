#include "Harmonies/Motif.h"
#include "Harmonies/PlateauPersonnel.h"

namespace Harmonies {

// Motif
Motif& Motif::ajouterElement(int dx, int dy, const std::vector<std::vector<CouleurJeton>>& empilement) {
    elements.emplace_back(dx, dy, empilement);
    return *this;
}

bool Motif::estPresent(const PlateauPersonnel& p, const Coordonnee& origine) const {
    // TODO: Implementation logic
    return false;
}

std::ostream& operator<<(std::ostream& os, const Motif& m) {
    if (m.getElements().empty()) return os;

    int min_x = 1000, max_x = -1000;
    int min_vRow = 1000, max_vRow = -1000;

    for (const auto& elem : m.getElements()) {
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
                for (const auto& elem : m.getElements()) {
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
                    
                    std::string cell = "[" + stackStr + "]";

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
    return os;
}

// ElementMotif & ConditionScoring: mostly inline or simple constructors already in header

} // namespace Harmonies
