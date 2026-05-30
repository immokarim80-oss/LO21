#include <iostream>
#include "Harmonies/Jeu.h"
#include "Harmonies/HarmoniesException.h"

#include <thread>
#include <chrono>

using namespace std;

int main();

void lancerBoucleConsole(Harmonies::Partie* partie, bool triche=false) {
    bool partieFinie = false;
    while (!partieFinie) {
        cout << "\n" << *partie << "\n";
        cout << "=== TOUR DE " << partie->getJoueurActif().getNom() << " ===\n";
        if (triche) cout << "0. [TRICHE] Poser un jeton sur mesure\n";
        cout << "1. Piocher une Carte Animal\n";
        cout << "2. Prendre et poser 3 Jetons\n";
        cout << "3. Placer un Cube Animal\n";
        cout << "4. Terminer le tour\n";
        cout << "5. Quitter le jeu\n";
        cout << "Choix : ";
        
        int choix;
        if (!(cin >> choix)) {
            cout << "\n[Fin du flux d'entree - Sortie de la boucle]\n";
            break; // Quitter si erreur d'entrée ou EOF
        }

        try {
            if (choix == 0 && triche) {
                cout << "Couleur du jeton (0=GRIS, 1=ROUGE, 2=MARRON, 3=VERT, 4=BLEU, 5=JAUNE) ? ";
                int colorIndex;
                cin >> colorIndex;
                cout << "Coordonnees cibles (x y) ? ";
                int x, y;
                cin >> x >> y;

                if (colorIndex >= 0 && colorIndex <= 5) {
                    Harmonies::CouleurJeton couleur = static_cast<Harmonies::CouleurJeton>(colorIndex);
                    Harmonies::PlateauPersonnel& plateau = partie->getJoueurActif().getPlateauModifiable();
                    if (plateau.contientCase({x, y})) {
                        try {
                            plateau.getCase({x, y}).ajouterJeton(Harmonies::Jeton(couleur));
                            cout << "Jeton de triche place avec succes !\n";
                            this_thread::sleep_for(chrono::seconds(1));
                        } catch (const exception& e) {
                            cout << "Erreur de placement : la case est-elle libre ?\n";
                            this_thread::sleep_for(chrono::seconds(2));
                        }
                    } else {
                        cout << "Erreur : Coordonnees invalides.\n";
                        this_thread::sleep_for(chrono::seconds(2));
                    }
                } else {
                    cout << "Erreur : Couleur inconnue.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                }
            }
            else if (choix == 1) {
                const auto& cartesVisibles = partie->getPlateauCentral().getCartesAnimalVisibles();
                cout << "\n--- Cartes Animal Visibles ---\n";
                for(size_t i=0; i<cartesVisibles.size(); ++i) {
                    cout << "[" << i+1 << "] " << *(cartesVisibles[i]) << "\n";
                }
                cout << "Quelle carte visible (1 a " << cartesVisibles.size() << ") ? ";
                int indexCarte;
                cin >> indexCarte;
                // On garde l'appel tel quel, car piocherCarteAnimalJoueurActif attend un index de 1 a 5
                if (partie->piocherCarteAnimalJoueurActif(indexCarte)) {
                    cout << "Carte piochee avec succes !\n";
                } else {
                    cout << "Erreur : Action refusee (deja pioché ce tour-ci, limite de cartes atteinte, ou index invalide).\n";
                    this_thread::sleep_for(chrono::seconds(2));
                }
            }
            else if (choix == 2) {
                const auto& emplacements = partie->getPlateauCentral().getEmplacements();
                cout << "\n--- Emplacements Centraux ---\n";
                for(size_t i=0; i<emplacements.size(); ++i) {
                    cout << "[" << i+1 << "] : ";
                    const auto& jetons = emplacements[i].getJetons();
                    if (jetons.empty()) cout << "(Vide)";
                    for(size_t j=0; j<jetons.size(); ++j) {
                        cout << jetons[j] << (j < jetons.size()-1 ? ", " : "");
                    }
                    cout << "\n";
                }
                
                cout << "Quel emplacement central (1 a 5) ? ";
                int indexEmp;
                cin >> indexEmp;

                if (indexEmp >= 1 && indexEmp <= 5 && !emplacements[indexEmp - 1].estVide()) {
                    vector<Harmonies::Coordonnee> mes3Cibles;
                    const auto& jetons = emplacements[indexEmp - 1].getJetons();

                    cout << "Voila le système de coordonnées pour référence \n";
                    partie->getJoueurActif().getPlateau().afficher(cout, true);
                    cout << endl;
                    for (int i = 0; i < 3; i++) {
                        int x, y;
                        cout << "Coordonnees (x y) pour le jeton " << i + 1 << " (" << jetons[i] << ") : ";
                        cin >> x >> y;
                        mes3Cibles.push_back({x, y});
                    }

                    if (partie->prendreEtPoserJetonsJoueurActif(indexEmp - 1, mes3Cibles)) {
                        cout << "Jetons places avec succes !\n";
                        this_thread::sleep_for(chrono::seconds(1));
                    } else {
                        cout << "Erreur : Action refusee (deja fait ce tour-ci ?).\n";
                        this_thread::sleep_for(chrono::seconds(2));
                    }
                } else {
                    cout << "Erreur : Emplacement invalide ou vide.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                }
            }
            else if (choix == 3) {
                const auto& cartesActives = partie->getJoueurActif().getCartesAnimalActives();
                if (cartesActives.empty()) {
                    cout << "Vous n'avez aucune carte active sur laquelle placer un cube.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                } else {
                    cout << "\n--- Vos Cartes Actives ---\n";
                    for(size_t i=0; i<cartesActives.size(); ++i) {
                        cout << "[" << i+1 << "] " << *(cartesActives[i]);
                    }
                    cout << "Index de votre carte active (1 a " << cartesActives.size() << ") ? ";
                    int indexCarte;
                    cin >> indexCarte;
                    cout << "Coordonnees cibles (x y) ? ";
                    int x, y;
                    cin >> x >> y;

                    if (partie->placerCubeAnimalJoueurActif(indexCarte - 1, {x, y})) {
                        cout << "Cube place avec succes !\n";
                        this_thread::sleep_for(chrono::seconds(1));
                    } else {
                        cout << "Erreur : Motif invalide ou case bloquee.\n";
                        this_thread::sleep_for(chrono::seconds(2));
                    }
                }
            }
            else if (choix == 4) {
                if (partie->terminerTour()) {
                    cout << "\nFin de tour. Le plateau a ete mis a jour !\n";
                    this_thread::sleep_for(chrono::seconds(1));
                } else {
                    cout << "Erreur : Action refusee. Vous DEVEZ prendre et poser 3 jetons avant de terminer votre tour !\n";
                    this_thread::sleep_for(chrono::seconds(2));
                }
            }
            else if (choix == 5) {
                partieFinie = true;
            }
        } catch (const HarmoniesException& e) {
            cout << "Erreur de regle (Exception) : " << e.getInfo() << "\n";
        }
    }
}

int main() {
    cout << "Initialisation du jeu Harmonies..." << endl;
    
    try {
        Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();
        jeu.lancerPartie();
        
        if (jeu.getPartieEnCours()) {
            cout << "La partie est lancée" << endl;
            Harmonies::Partie* partie = const_cast<Harmonies::Partie*>(jeu.getPartieEnCours());
            partie->demarrerPartie();

            lancerBoucleConsole(partie, true);

        } else {
            cerr << "Erreur lors du lancement de la partie." << endl;
            return 1;
        }
    } catch (const HarmoniesException& e) {
        cerr << "Erreur Critique de Jeu : " << e.getInfo() << endl;
        return 1;
    } catch (const exception& e) {
        cerr << "Erreur standard : " << e.what() << endl;
        return 1;
    }

    cout << "Fin du programme." << endl;
    Harmonies::Jeu::libererInstance();
    return 0;
}
