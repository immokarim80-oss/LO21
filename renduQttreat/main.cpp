#include <iostream>
#include "Harmonies/Jeu.h"
#include "Harmonies/HarmoniesException.h"

#include <thread>
#include <chrono>

using namespace std;

void lancerBoucleConsole(Harmonies::Partie* partie, bool peutActiverTriche=false);

#include <QApplication>
#include "Harmonies/ui/MenuConfiguration.h"
#include "Harmonies/ui/FenetrePrincipale.h"

int main(int argc, char* argv[]) {
    cout << "Initialisation du jeu Harmonies..." << endl;

    int choixMode = 0;
    while (choixMode != 1 && choixMode != 2) {
        cout << "Choisissez le mode de jeu :\n1. Mode Console\n2. Mode Graphique\nChoix : ";
        if (!(cin >> choixMode)) {
            if (cin.eof()) { cerr << "\nFin du flux d'entree. Arret.\n"; return 1; }
            cin.clear();
            cin.ignore(10000, '\n');
            choixMode = 0;
        }
    }

    try {
        Harmonies::Jeu& jeu = Harmonies::Jeu::getInstance();

        if (choixMode == 1) {
            bool rejouerConsole = true;
            bool memesJoueurs = false;

            int nbJoueurs = 0;
            vector<string> noms;
            char face = ' ';
            int choixEsprit = -1;

            while (rejouerConsole) {
                if (!memesJoueurs) {
                    cout << "--- Configuration de la partie ---\n";

                    nbJoueurs = 0;
                    while (nbJoueurs < 1 || nbJoueurs > 4) {
                        cout << "Combien de joueurs (1 a 4) ? ";
                        if (!(cin >> nbJoueurs)) {
                            if (cin.eof()) { cerr << "\nFin du flux d'entree. Arret.\n"; return 1; }
                            cin.clear();
                            cin.ignore(10000, '\n');
                            nbJoueurs = 0;
                        }
                    }

                    noms.clear();
                    for (int i = 0; i < nbJoueurs; ++i) {
                        cout << "Nom du joueur " << i+1 << " : ";
                        string nom;
                        cin >> nom;
                        noms.push_back(nom);
                    }

                    face = ' ';
                    while (face != 'A' && face != 'a' && face != 'B' && face != 'b') {
                        cout << "Face du plateau (A ou B) ? ";
                        cin >> face;
                    }

                    choixEsprit = -1;
                    while (choixEsprit != 0 && choixEsprit != 1) {
                        cout << "Activer les cartes Esprit (1 = Oui, 0 = Non) ? ";
                        if (!(cin >> choixEsprit)) {
                            if (cin.eof()) { cerr << "\nFin du flux d'entree. Arret.\n"; return 1; }
                            cin.clear();
                            cin.ignore(10000, '\n');
                            choixEsprit = -1;
                        }
                    }
                } else {
                    cout << "\n--- Lancement d'une nouvelle partie avec les memes joueurs ! ---\n";
                }

                jeu.lancerPartie(nbJoueurs, noms, face, (choixEsprit == 1));

                if (jeu.getPartieEnCours()) {
                    cout << "La partie est lancee" << endl;
                    Harmonies::Partie* partie = const_cast<Harmonies::Partie*>(jeu.getPartieEnCours());
                    partie->demarrerPartie();

                    if (choixEsprit == 1) {
                        auto& joueursModifiables = partie->getJoueursModifiables();
                        for (auto& joueur : joueursModifiables) {
                            const auto& choix = joueur.getChoixEspritsInitiaux();
                            if (choix.size() == 2) {
                                cout << "\n--- Choix de la carte Esprit pour " << joueur.getNom() << " ---\n";
                                cout << "[1] " << *choix[0];
                                cout << "[2] " << *choix[1];
                                cout << "Quelle carte choisis-tu (1 ou 2) ? ";
                                int indexChoix;
                                cin >> indexChoix;
                                if (indexChoix == 2) {
                                    joueur.choisirEspritInitial(1);
                                } else {
                                    joueur.choisirEspritInitial(0);
                                }
                            }
                        }
                    }

                    lancerBoucleConsole(partie);

                    cout << "\nQue voulez-vous faire ?\n";
                    cout << "1. Rejouer avec les memes joueurs et parametres\n";
                    cout << "2. Rejouer avec de nouveaux joueurs/parametres\n";
                    cout << "3. Quitter le jeu\n";
                    cout << "Choix : ";
                    
                    int choixFin = 0;
                    if (!(cin >> choixFin)) {
                        if (cin.eof()) { cerr << "\nFin du flux d'entree. Arret.\n"; return 1; }
                        cin.clear();
                        cin.ignore(10000, '\n');
                        choixFin = 3;
                    }
                    
                    if (choixFin == 1) {
                        memesJoueurs = true;
                    } else if (choixFin == 2) {
                        memesJoueurs = false;
                    } else {
                        rejouerConsole = false;
                    }

                } else {
                    cerr << "Erreur lors du lancement de la partie." << endl;
                    return 1;
                }
            }
        } else if (choixMode == 2) {
            QApplication app(argc, argv);
            bool continuerJeuGraphique = true;

            int lastNbJoueurs = 2;
            std::vector<std::string> lastNoms;
            char lastFace = 'A';
            bool lastEsprit = false;
            bool premierePartie = true;
            // ££££££ SAUVEGARDE ££££££
            std::string cheminChargement = "";
            // ££££££ SAUVEGARDE ££££££

            while (continuerJeuGraphique) {
                Harmonies::Partie* partie = nullptr;

                // ££££££ SAUVEGARDE ££££££
                if (!cheminChargement.empty()) {
                    // Charger depuis un fichier JSON (pas de menu, pas de demarrerPartie)
                    try {
                        jeu.chargerPartie(cheminChargement);
                        partie = const_cast<Harmonies::Partie*>(jeu.getPartieEnCours());
                    } catch (const std::exception& e) {
                        cerr << "Erreur de chargement : " << e.what() << endl;
                        cheminChargement = "";
                        continue;
                    }
                    cheminChargement = "";
                } else {
                // ££££££ SAUVEGARDE ££££££
                    Harmonies::UI::MenuConfiguration menu;
                    if (!premierePartie) {
                        menu.setValeursInitiales(lastNbJoueurs, lastNoms, lastFace, lastEsprit);
                    }
                    if (menu.exec() != QDialog::Accepted) {
                        continuerJeuGraphique = false;
                        continue;
                    }
                    lastNbJoueurs = menu.getNbJoueurs();
                    lastNoms = menu.getNomsJoueurs();
                    lastFace = menu.getFacePlateau();
                    lastEsprit = menu.getCartesEsprit();
                    premierePartie = false;
                    jeu.lancerPartie(lastNbJoueurs, lastNoms, lastFace, lastEsprit);
                    partie = const_cast<Harmonies::Partie*>(jeu.getPartieEnCours());
                    partie->demarrerPartie();
                // ££££££ SAUVEGARDE ££££££
                }
                // ££££££ SAUVEGARDE ££££££

                Harmonies::UI::FenetrePrincipale* fenetre = new Harmonies::UI::FenetrePrincipale(partie);

                bool rejouer = false;
                bool garderParams = false;
                QObject::connect(fenetre, &Harmonies::UI::FenetrePrincipale::nouvellePartieDemandee, [&](bool garder) {
                    rejouer = true;
                    garderParams = garder;
                    fenetre->close();
                });
                // ££££££ SAUVEGARDE ££££££
                QObject::connect(fenetre, &Harmonies::UI::FenetrePrincipale::partieChargeeSignal,
                    [&](const QString& chemin) {
                        cheminChargement = chemin.toStdString();
                        fenetre->close();
                    });
                // ££££££ SAUVEGARDE ££££££

                fenetre->setAttribute(Qt::WA_DeleteOnClose);
                fenetre->showMaximized();
                app.exec();

                if (!rejouer && cheminChargement.empty()) {
                    continuerJeuGraphique = false;
                } else if (rejouer && !garderParams) {
                    premierePartie = true;
                }
            }
            return 0;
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
        if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
            cout << "\n=======================================================\n";
            cout << "              FIN DE LA PARTIE !\n";
            cout << "=======================================================\n";
            
            switch(partie->verifierFinPartie()) {
                case Harmonies::RaisonFinPartie::PLUS_DE_JETONS:
                    cout << "Raison : La partie s'est terminée car le sac ne contenait plus assez de jetons.\n";
                    break;
                case Harmonies::RaisonFinPartie::PLATEAU_REMPLI:
                    cout << "Raison : La partie s'est terminée car un joueur a 2 cases libres ou moins sur son plateau.\n";
                    break;
                default:
                    break;
            }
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

            if (partie->estModeSolo()) {
                int soleils = partie->calculerScoreSoleil();
                const Harmonies::Joueur& j = partie->getJoueurs()[0];
                const Harmonies::CarteEsprit* esprit = j.getCarteEsprit();
                char face = j.getPlateau().getFacePlateau();

                cout << "========================================\n";
                cout << "        SCORE SOLEIL (Mode Solo)        \n";
                cout << "========================================\n";
                cout << "Points : " << j.getScore() << "\n";
                cout << "Bonus face    : " << ((face=='A'||face=='a') ? "+1 (Face A)" : "+0 (Face B)") << "\n";
                if (!esprit)
                    cout << "Bonus esprit  : +2 (sans carte Esprit)\n";
                else if (dynamic_cast<const Harmonies::CartePaysage*>(esprit))
                    cout << "Bonus esprit  : +1 (carte Paysage)\n";
                else
                    cout << "Bonus esprit  : +0 (carte Quantité)\n";
                cout << "=> Score final : " << soleils << " soleil(s)\n";
                cout << "========================================\n\n";
            }

            break;
        }

        cout << "\n" << *partie << "\n";
        cout << "=== TOUR DE " << partie->getJoueurActif().getNom() << " ===\n";
        if (triche) cout << "0. [TRICHE] Poser un jeton sur mesure\n";
        if (!partie->estModeSolo() || !partie->aDejaDefausseCarteCentrale())
            cout << "1. Piocher une Carte Animal\n";
        cout << "2. Prendre et poser 3 Jetons\n";
        if (partie->getModeEspritActif()) cout << "3. Placer un Cube (Animal ou Esprit)\n"; else cout << "3. Placer un Cube Animal\n";
        cout << "4. Terminer le tour\n";
        if (partie->estModeSolo() && !partie->aDejaDefausseCarteCentrale() && !partie->aDejaPiocheCarte())
            cout << "6. [SOLO] Défausser une carte du plateau central (exclusif avec piocher)\n";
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
                if (partie->aChoisiEmplacementCentral() && partie->getJoueurActif().getJetonsAPlacer().empty()) {
                    cout << "Vous avez deja place tous vos jetons pour ce tour !\n";
                    this_thread::sleep_for(chrono::seconds(2));
                    continue;
                }

                if (!partie->aChoisiEmplacementCentral()) {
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

                    if (!partie->choisirEmplacement(indexEmp - 1)) {
                        cout << "Erreur : Emplacement invalide, vide ou action deja effectuee.\n";
                        this_thread::sleep_for(chrono::seconds(2));
                        continue;
                    }
                    cout << "Emplacement choisi avec succes !\n";
                }

                while (!partie->getJoueurActif().getJetonsAPlacer().empty()) {
                    auto& jetonsAPlacer = partie->getJoueurActif().getJetonsAPlacer();
                    cout << "\n--- Jetons a placer ---\n";
                    for(size_t i=0; i<jetonsAPlacer.size(); ++i) {
                        cout << "[" << i+1 << "] " << jetonsAPlacer[i] << "\n";
                    }
                    
                    cout << "Quel jeton voulez-vous placer (1 a " << jetonsAPlacer.size() << ") ? ";
                    int indexJeton;
                    cin >> indexJeton;
                    
                    if (indexJeton >= 1 && indexJeton <= static_cast<int>(jetonsAPlacer.size())) {
                        Harmonies::Jeton jetonChoisi = jetonsAPlacer[indexJeton - 1];
                        
                        cout << "Voila le systeme de coordonnees pour reference \n";
                        partie->getJoueurActif().getPlateau().afficher(cout, true);
                        cout << endl;
                        
                        int x, y;
                        cout << "Coordonnees (x y) pour le jeton " << jetonChoisi << " : ";
                        cin >> x >> y;
                        
                        if (partie->placerJetonUnParUn({x, y}, jetonChoisi)) {
                            cout << "Jeton place avec succes !\n";
                        } else {
                            cout << "Erreur : Placement invalide (regles d'empilement ou coordonnees).\n";
                        }
                    } else {
                        cout << "Index de jeton invalide.\n";
                    }
                }
                
                cout << "Tous les jetons ont ete places !\n";
                this_thread::sleep_for(chrono::seconds(1));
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
            else if (choix == 6 && partie->estModeSolo()) {
                if (partie->aDejaDefausseCarteCentrale()) {
                    cout << "Vous avez déjà défaussé une carte ce tour.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                } else {
                    const auto& visibles = partie->getPlateauCentral().getCartesAnimalVisibles();
                    if (visibles.empty()) {
                        cout << "Aucune carte visible sur le plateau central.\n";
                        this_thread::sleep_for(chrono::seconds(2));
                    } else {
                        cout << "\n--- Cartes Animal Visibles ---\n";
                        for (size_t i = 0; i < visibles.size(); ++i) {
                            cout << "[" << i+1 << "] " << *(visibles[i]) << "\n";
                        }
                        cout << "Quelle carte défausser (1 à " << visibles.size() << ") ? ";
                        int indexCarte;
                        cin >> indexCarte;
                        if (partie->defausserCarteAnimalCentrale(indexCarte - 1)) {
                            cout << "Carte défaussée et remplacée avec succès !\n";
                            this_thread::sleep_for(chrono::seconds(1));
                        } else {
                            cout << "Erreur : action refusée.\n";
                            this_thread::sleep_for(chrono::seconds(2));
                        }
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
