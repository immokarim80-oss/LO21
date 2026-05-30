#include <iostream>
#include "Harmonies/Jeu.h"
#include "Harmonies/HarmoniesException.h"

#include <thread>
#include <chrono>

using namespace std;

void lancerBoucleConsole(Harmonies::Partie* partie, bool peutActiverTriche=false);

int main() {
    cout << "Initialisation du jeu Harmonies..." << endl;

    try {
        Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();

        cout << "--- Configuration de la partie ---\n";

        int nbJoueurs = 0;
        while (nbJoueurs < 1 || nbJoueurs > 4) {
            cout << "Combien de joueurs (1 a 4) ? ";
            cin >> nbJoueurs;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }

        vector<string> noms;
        for (int i = 0; i < nbJoueurs; ++i) {
            cout << "Nom du joueur " << i+1 << " : ";
            string nom;
            cin >> nom;
            noms.push_back(nom);
        }

        char face = ' ';
        while (face != 'A' && face != 'a' && face != 'B' && face != 'b') {
            cout << "Face du plateau (A ou B) ? ";
            cin >> face;
        }

        int choixEsprit = -1;
        while (choixEsprit != 0 && choixEsprit != 1) {
            cout << "Activer les cartes Esprit (1 = Oui, 0 = Non) ? ";
            cin >> choixEsprit;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }

        jeu.lancerPartie(nbJoueurs, noms, face, (choixEsprit == 1));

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

void lancerBoucleConsole(Harmonies::Partie* partie, bool peutActiverTriche) {
    bool triche;

    if(peutActiverTriche) {
        cout << "Activer la triche?  (ajouter tous les jetons que l'on veut) \n1 pour activer 0 pour ne pas l'activer:";
        cin >> triche;
    }

    bool partieFinie = false;
    while (!partieFinie) {
        if (partie->verifierFinPartie() && partie->getIndexJoueurActif() != 0) {
            cout << "\n======= La fin de partie a été déclenchée mais il faut encore finir le tour de table ============\n\n";
            break;
        }

        if (partie->verifierFinPartie() && partie->getIndexJoueurActif() == 0) {
            cout << "\n=======================================================\n";
            cout << "        FIN DE LA PARTIE (Dernier tour terminé) !\n";
            cout << "=======================================================\n";
            partie->calculerScores();
            
            cout << "\n========================================\n";
            cout << "           COMPTAGE DES POINTS           \n";
            cout << "========================================\n";

            std::vector<const Harmonies::Joueur*> gagnants;
            int scoreMax = -1;
            int cubesMax = -1;

            for (const auto& joueur : partie->getJoueurs()) {
                int scoreTotal = joueur.getScore();
                int cubesPlaces = joueur.getNbCubesAnimalPlaces();
                
                cout << "Joueur : " << joueur.getNom() << "\n";
                cout << "  -> TOTAL : " << scoreTotal << " pts (avec " << cubesPlaces << " cubes Animal places)\n";
                cout << "----------------------------------------\n";
                
                if (scoreTotal > scoreMax) {
                    gagnants.clear();
                    gagnants.push_back(&joueur);
                    scoreMax = scoreTotal;
                    cubesMax = cubesPlaces;
                } else if (scoreTotal == scoreMax) {
                    if (cubesPlaces > cubesMax) {
                        gagnants.clear();
                        gagnants.push_back(&joueur);
                        cubesMax = cubesPlaces;
                    } else if (cubesPlaces == cubesMax) {
                        gagnants.push_back(&joueur);
                    }
                }
            }

            cout << "\n========================================\n";
            if (gagnants.size() == 1) {
                cout << "Le Gagnant est : " << gagnants[0]->getNom() << " avec " << scoreMax << " points !\n";
            } else if (gagnants.size() > 1) {
                cout << "Égalité ! Les gagnants sont :\n";
                for (const auto& g : gagnants) {
                    cout << " - " << g->getNom() << " avec " << scoreMax << " points\n";
                }
            }
            cout << "========================================\n\n";

            break;
        }

        cout << "\n" << *partie << "\n";
        cout << "=== TOUR DE " << partie->getJoueurActif().getNom() << " ===\n";
        if (triche) cout << "0. [TRICHE] Poser un jeton sur mesure\n";
        cout << "1. Piocher une Carte Animal\n";
        cout << "2. Prendre et poser 3 Jetons\n";
        if (partie->getModeEspritActif()) cout << "3. Placer un Cube (Animal ou Esprit)\n"; else cout << "3. Placer un Cube Animal\n";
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

                cout << "Voila le système de coordonnées pour référence \n";
                partie->getJoueurActif().getPlateau().afficher(cout, true);
                cout << endl;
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
                const Harmonies::CarteEsprit* carteEsprit = partie->getJoueurActif().getCarteEsprit();
                
                bool peutJouerAnimal = !cartesActives.empty();
                bool peutJouerEsprit = (carteEsprit != nullptr && carteEsprit->peutPlacerCube());

                if (!peutJouerAnimal && !peutJouerEsprit) {
                    cout << "Vous n'avez aucune carte (Animal ou Esprit) sur laquelle placer un cube.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                } else {
                    int typeChoix = 1;
                    if (peutJouerAnimal && peutJouerEsprit) {
                        cout << "Placer depuis une carte Animal (1) ou Esprit (2) ? ";
                        cin >> typeChoix;
                    } else if (peutJouerEsprit) {
                        typeChoix = 2;
                    }

                    if (typeChoix == 1 && peutJouerAnimal) {
                        cout << "\n--- Vos Cartes Actives ---\n";
                        for(size_t i=0; i<cartesActives.size(); ++i) {
                            cout << "[" << i+1 << "] " << *(cartesActives[i]);
                        }
                        cout << "Index de votre carte active (1 a " << cartesActives.size() << ") ? ";
                        int indexCarte;
                        cin >> indexCarte;

                        cout << "Voila le système de coordonnées pour référence \n";
                        partie->getJoueurActif().getPlateau().afficher(cout, true);
                        cout << endl;
                        cout << "Coordonnees cibles (x y) ? ";
                        int x, y;
                        cin >> x >> y;

                        if (partie->placerCubeAnimalJoueurActif(indexCarte - 1, {x, y})) {
                            cout << "Cube place avec succes !\n";
                            this_thread::sleep_for(chrono::seconds(1));
                        } else {
                            cout << "Erreur : Le motif ne correspond pas à la disposition sur le plateau.\n";
                            this_thread::sleep_for(chrono::seconds(2));
                        }
                    } else if (typeChoix == 2 && peutJouerEsprit) {
                        cout << "\n--- Votre Carte Esprit ---\n";
                        cout << *carteEsprit;

                        cout << "Voila le système de coordonnées pour référence \n";
                        partie->getJoueurActif().getPlateau().afficher(cout, true);
                        cout << endl;
                        cout << "Coordonnees cibles (x y) ? ";
                        int x, y;
                        cin >> x >> y;

                        if (partie->placerCubeEspritJoueurActif({x, y})) {
                            cout << "Cube Esprit place avec succes !\n";
                            this_thread::sleep_for(chrono::seconds(1));
                        } else {
                            cout << "Erreur : Le motif ne correspond pas à la disposition sur le plateau.\n";
                            this_thread::sleep_for(chrono::seconds(2));
                        }
                    } else {
                        cout << "Choix invalide.\n";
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
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}
