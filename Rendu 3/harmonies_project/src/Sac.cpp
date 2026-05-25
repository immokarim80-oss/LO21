#include "Harmonies/Sac.h"
#include <algorithm>
#include <random>

namespace Harmonies {

Sac::Sac() {
    ajouterJetons(std::vector<Jeton> (23, Jeton (CouleurJeton::BLEU)));
    ajouterJetons(std::vector<Jeton> (23, Jeton (CouleurJeton::GRIS)));
    ajouterJetons(std::vector<Jeton> (21, Jeton (CouleurJeton::MARRON)));
    ajouterJetons(std::vector<Jeton> (19, Jeton (CouleurJeton::VERT)));
    ajouterJetons(std::vector<Jeton> (19, Jeton (CouleurJeton::JAUNE)));
    ajouterJetons(std::vector<Jeton> (15, Jeton (CouleurJeton::ROUGE)));

    melanger();
}

std::vector<Jeton> Sac::piocher(int n) {
    std::vector<Jeton> pioche;
    for (int i = 0; i < n && !jetons.empty(); ++i) {
        pioche.push_back(jetons.back());
        jetons.pop_back();
    }
    return pioche;
}

void Sac::melanger() {
    // On prend un nombre aléatoire initial
    std::random_device rd;

    // On prend une fonction de hasard à laquelle on donne ce nombre initial
    std::mt19937 g(rd());

    // On mélange le sac avec cette fonction
    std::shuffle(jetons.begin(), jetons.end(), g);
}

void Sac::ajouterJetons(const std::vector<Jeton>& j) {
    for (size_t i = 0; i<j.size(); i++) jetons.push_back(j[i]);
}

std::ostream& operator<<(std::ostream& os, const Sac& s){
    os << "Sac {";
    if (s.jetons.empty()) {
        os << "vide}";
        return os;
    }

    for (size_t i = 0; i < s.jetons.size(); ++i) {
        os << s.jetons[i];
        if (i < s.jetons.size() - 1) os << ", "; // On n'ajoute la virgule que s'il y a un élément après
    }

    os << "}";
    return os;
}

} // namespace Harmonies
