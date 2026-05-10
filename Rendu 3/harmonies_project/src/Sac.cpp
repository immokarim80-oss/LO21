#include "Harmonies/Sac.h"
#include <algorithm>
#include <random>

namespace Harmonies {

std::vector<Jeton> Sac::piocher(int n) {
    std::vector<Jeton> pioche;
    for (int i = 0; i < n && !jetons.empty(); ++i) {
        pioche.push_back(jetons.back());
        jetons.pop_back();
    }
    return pioche;
}

void Sac::melanger() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(jetons.begin(), jetons.end(), g);
}

void Sac::ajouterJetons(const std::vector<Jeton>& j) {
    jetons.insert(jetons.end(), j.begin(), j.end());
}

} // namespace Harmonies
