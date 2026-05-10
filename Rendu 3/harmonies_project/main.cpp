#include <iostream>
#include "Harmonies/Jeu.h"

int main() {
    std::cout << "Initialisation du jeu Harmonies..." << std::endl;
    
    Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();
    jeu.lancerPartie("Standard");
    
    if (jeu.getPartieEnCours()) {
        std::cout << "La partie est lancée" << std::endl;
    } else {
        std::cerr << "Erreur lors du lancement de la partie." << std::endl;
        return 1;
    }

    std::cout << "Fin du programme." << std::endl;
    Harmonies::Jeu::libererInstance();
    return 0;
}
