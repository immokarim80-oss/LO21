#include <iostream>
#include "Harmonies/Jeu.h"
#include "Harmonies/HarmoniesException.h"

int main();

void lancerBoucleConsole(Harmonies::Partie* partie, bool triche=false) {
    bool partieFinie = false;
    while (!partieFinie) {
        std::cout << "\n" << *partie << "\n";
        std::cout << "=== TOUR DE " << partie->getJoueurActif().getNom() << " ===\n";
        if (triche) std::cout << "0. [TRICHE] Poser un jeton sur mesure\n";
        std::cout << "1. Piocher une Carte Animal\n";
        std::cout << "2. Prendre et poser 3 Jetons\n";
        std::cout << "3. Placer un Cube Animal\n";
        std::cout << "4. Terminer le tour\n";
        std::cout << "5. Quitter le jeu\n";
        std::cout << "Choix : ";
        
        int choix;
        if (!(std::cin >> choix)) {
            std::cout << "\n[Fin du flux d'entree - Sortie de la boucle]\n";
            break; // Quitter si erreur d'entrée ou EOF
        }

        try {
            if (choix == 0 && triche) {
                std::cout << "Couleur du jeton (0=GRIS, 1=ROUGE, 2=MARRON, 3=VERT, 4=BLEU, 5=JAUNE) ? ";
                int colorIndex;
                std::cin >> colorIndex;
                std::cout << "Coordonnees cibles (x y) ? ";
                int x, y;
                std::cin >> x >> y;

                if (colorIndex >= 0 && colorIndex <= 5) {
                    Harmonies::CouleurJeton couleur = static_cast<Harmonies::CouleurJeton>(colorIndex);
                    Harmonies::PlateauPersonnel& plateau = partie->getJoueurActif().getPlateauModifiable();
                    if (plateau.contientCase({x, y})) {
                        try {
                            plateau.getCase({x, y}).ajouterJeton(Harmonies::Jeton(couleur));
                            std::cout << "Jeton de triche place avec succes !\n";
                        } catch (const std::exception& e) {
                            std::cout << "Erreur de placement : la case est-elle libre ?\n";
                        }
                    } else {
                        std::cout << "Erreur : Coordonnees invalides.\n";
                    }
                } else {
                    std::cout << "Erreur : Couleur inconnue.\n";
                }
            }
            else if (choix == 1) {
                const auto& cartesVisibles = partie->getPlateauCentral().getCartesAnimalVisibles();
                std::cout << "\n--- Cartes Animal Visibles ---\n";
                for(size_t i=0; i<cartesVisibles.size(); ++i) {
                    std::cout << "[" << i+1 << "] " << *(cartesVisibles[i]);
                }
                std::cout << "Quelle carte visible (1 a " << cartesVisibles.size() << ") ? ";
                int indexCarte;
                std::cin >> indexCarte;
                // On garde l'appel tel quel, car piocherCarteAnimalJoueurActif attend un index de 1 a 5
                if (partie->piocherCarteAnimalJoueurActif(indexCarte)) {
                    std::cout << "Carte piochee avec succes !\n";
                } else {
                    std::cout << "Erreur : Impossible de piocher cette carte (limite atteinte ou carte inexistante).\n";
                }
            }
            else if (choix == 2) {
                const auto& emplacements = partie->getPlateauCentral().getEmplacements();
                std::cout << "\n--- Emplacements Centraux ---\n";
                for(size_t i=0; i<emplacements.size(); ++i) {
                    std::cout << "[" << i+1 << "] : ";
                    const auto& jetons = emplacements[i].getJetons();
                    if (jetons.empty()) std::cout << "(Vide)";
                    for(size_t j=0; j<jetons.size(); ++j) {
                        std::cout << jetons[j] << (j < jetons.size()-1 ? ", " : "");
                    }
                    std::cout << "\n";
                }
                
                std::cout << "Quel emplacement central (1 a 5) ? ";
                int indexEmp;
                std::cin >> indexEmp;

                if (indexEmp >= 1 && indexEmp <= 5 && !emplacements[indexEmp - 1].estVide()) {
                    std::vector<Harmonies::Coordonnee> mes3Cibles;
                    const auto& jetons = emplacements[indexEmp - 1].getJetons();
                    for (int i = 0; i < 3; i++) {
                        int x, y;
                        std::cout << "Coordonnees (x y) pour le jeton " << i + 1 << " (" << jetons[i] << ") : ";
                        std::cin >> x >> y;
                        mes3Cibles.push_back({x, y});
                    }

                    if (partie->prendreEtPoserJetonsJoueurActif(indexEmp - 1, mes3Cibles)) {
                        std::cout << "Jetons places avec succes !\n";
                    } else {
                        std::cout << "Erreur : Action refusee (deja fait ce tour-ci ?).\n";
                    }
                } else {
                    std::cout << "Erreur : Emplacement invalide ou vide.\n";
                }
            }
            else if (choix == 3) {
                const auto& cartesActives = partie->getJoueurActif().getCartesAnimalActives();
                if (cartesActives.empty()) {
                    std::cout << "Vous n'avez aucune carte active sur laquelle placer un cube.\n";
                } else {
                    std::cout << "\n--- Vos Cartes Actives ---\n";
                    for(size_t i=0; i<cartesActives.size(); ++i) {
                        std::cout << "[" << i+1 << "] " << *(cartesActives[i]);
                    }
                    std::cout << "Index de votre carte active (1 a " << cartesActives.size() << ") ? ";
                    int indexCarte;
                    std::cin >> indexCarte;
                    std::cout << "Coordonnees cibles (x y) ? ";
                    int x, y;
                    std::cin >> x >> y;

                    if (partie->placerCubeAnimalJoueurActif(indexCarte - 1, {x, y})) {
                        std::cout << "Cube place avec succes !\n";
                    } else {
                        std::cout << "Erreur : Motif invalide ou case bloquee.\n";
                    }
                }
            }
            else if (choix == 4) {
                if (partie->terminerTour()) {
                    std::cout << "\nFin de tour. Le plateau a ete mis a jour !\n";
                } else {
                    std::cout << "Erreur : Action refusee. Vous DEVEZ prendre et poser 3 jetons avant de terminer votre tour !\n";
                }
            }
            else if (choix == 5) {
                partieFinie = true;
            }
        } catch (const HarmoniesException& e) {
            std::cout << "Erreur de regle (Exception) : " << e.getInfo() << "\n";
        }
    }
}

int main() {
    std::cout << "Initialisation du jeu Harmonies..." << std::endl;
    
    try {
        Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();
        jeu.lancerPartie();
        
        if (jeu.getPartieEnCours()) {
            std::cout << "La partie est lancée" << std::endl;
            Harmonies::Partie* partie = const_cast<Harmonies::Partie*>(jeu.getPartieEnCours());
            partie->demarrerPartie();

            lancerBoucleConsole(partie, true);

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
