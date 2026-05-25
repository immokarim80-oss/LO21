#include <iostream>
#include "Harmonies/Jeu.h"
#include "Harmonies/HarmoniesException.h"

int main() {
    std::cout << "Initialisation du jeu Harmonies..." << std::endl;
    
    try {
        Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();
        jeu.lancerPartie("Standard");
        
        if (jeu.getPartieEnCours()) {
            std::cout << "La partie est lancée" << std::endl;
        } else {
            std::cerr << "Erreur lors du lancement de la partie." << std::endl;
            return 1;
        }
    } catch (const HarmoniesException& e) {
        std::cerr << "Erreur Critique de Jeu : " << e.getInfo() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Erreur standard : " << e.what() << std::endl;
        return 1;
    }

    std::cout << "Fin du programme." << std::endl;
    Harmonies::Jeu::libererInstance();
    return 0;
}
