#ifndef HARMONIES_JEU_H
#define HARMONIES_JEU_H

#include <string>
#include "Partie.h"

namespace Harmonies {

class Jeu {
private:
    static Jeu* instance;
    Partie* partieEnCours; // Composition via raw pointer

    Jeu();
    ~Jeu(); // Destructor to clean up partieEnCours

public:
    // Delete copy and assignment
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    static Jeu& getInstance();
    static void libererInstance(); // Added to clean up singleton

    void lancerPartie(int nbJoueurs = 2, const std::vector<std::string>& nomsJoueurs = {"Joueur1", "Joueur2"}, char facePlateau = 'A', bool espritActif = false);
    void chargerPartie(const std::string& cheminFichier);
    void sauvegarderPartie(const std::string& cheminFichier) const;

    const Partie* getPartieEnCours() const { return partieEnCours; }
};

} // namespace Harmonies

#endif // HARMONIES_JEU_H

