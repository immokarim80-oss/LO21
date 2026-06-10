#ifndef HARMONIES_SAC_HPP
#define HARMONIES_SAC_HPP

#include <vector>
#include "Jeton.h"

namespace Harmonies {

class Sac {
private:
    friend class Sauvegarde;
    std::vector<Jeton> jetons;

public:
    Sac();
    ~Sac() = default;

    // Delete copy (Sac(const Sac&) = delete)
    Sac(const Sac&) = delete;
    Sac& operator=(const Sac&) = delete;
    bool operator==(const Sac& autre) const { return jetons == autre.jetons; } // Compare les vector de jetons donc l'égalité des contenus

    std::vector<Jeton> piocher(int n);
    void melanger();
    bool estVide() const { return jetons.empty(); }
    int getNbJetonsRestants() const { return static_cast<int>(jetons.size()); }
    void ajouterJetons(const std::vector<Jeton>& j);

    friend std::ostream& operator<<(std::ostream& os, const Sac& sac);
};

} // namespace Harmonies

#endif // HARMONIES_SAC_HPP
