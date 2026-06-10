#include "Harmonies/Emplacement.h"
#include "Harmonies/HarmoniesException.h"

namespace Harmonies {

void Emplacement::ajouterJeton(const Jeton& j) {
    if (jetons.size() >= 3)
        throw HarmoniesException("Emplacement plein : impossible d'ajouter un jeton.");
    jetons.push_back(j);
}

std::vector<Jeton> Emplacement::vider() {
    std::vector<Jeton> jetonsVidés = std::move(jetons);
    jetons.clear();
    return jetonsVidés;
}

std::ostream& operator<<(std::ostream& os, const Emplacement& emp) {
    os << "[";
    for (const auto& j : emp.getJetons()) {
        os << couleurToChar(j.getCouleur());
    }
    for (size_t i = emp.getJetons().size(); i < 3; ++i) {
        os << " ";
    }
    os << "]";
    return os;
}

} // namespace Harmonies
