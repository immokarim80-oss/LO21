#include "Harmonies/ui/ControleurGraphique.h"
#include "Harmonies/HarmoniesException.h"
#include <QApplication>

namespace Harmonies {
namespace UI {

ControleurGraphique::ControleurGraphique(Harmonies::Partie* partieModele, Harmonies::UI::VuePartie* vuePartieObj, QObject* parent)
    : QObject(parent), partie(partieModele), vuePartie(vuePartieObj), 
      mode(ModeSelection::AUCUNE), indexJetonSelectionne(-1), carteSelectionnee(nullptr) 
{
    // Connexions des signaux de la vue
    connect(vuePartie, &VuePartie::casePlateauJoueurCliquee, this, &ControleurGraphique::onCasePlateauJoueurCliquee);
    connect(vuePartie, &VuePartie::carteJoueurCliquee, this, &ControleurGraphique::onCarteJoueurCliquee);
    connect(vuePartie, &VuePartie::emplacementPlateauCentralClique, this, &ControleurGraphique::onEmplacementPlateauCentralClique);
    connect(vuePartie, &VuePartie::carteCentraleCliquee, this, &ControleurGraphique::onCarteCentraleCliquee);
    connect(vuePartie, &VuePartie::jetonMainClique, this, &ControleurGraphique::onJetonMainClique);
    connect(vuePartie, &VuePartie::choixEspritClique, this, &ControleurGraphique::onChoixEspritClique);
    connect(vuePartie, &VuePartie::jetonTricheClique, this, &ControleurGraphique::onJetonTricheClique);
}

void ControleurGraphique::annulerSelection(bool silencieux) {
    mode = ModeSelection::AUCUNE;
    indexJetonSelectionne = -1;
    carteSelectionnee = nullptr;
    if (!silencieux) {
        emit messageInfoChange("Sélection annulée.");
    }
    emit miseAJourDemandee();
}

void ControleurGraphique::verifierEtatFinDeTour() {
    // Peut-être utile plus tard pour des vérifications
}

void ControleurGraphique::onCasePlateauJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Coordonnee coord) {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    // Si c'est pas le joueur actif, on ignore
    if (joueur != &partie->getJoueurActif()) {
        emit messageInfoChange("Ce n'est pas le tour de ce joueur.");
        return;
    }

    if (joueur->getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    try {
        if (mode == ModeSelection::JETON_MAIN && indexJetonSelectionne != -1) {
            auto& jetons = joueur->getJetonsAPlacer();
            if (indexJetonSelectionne >= 0 && indexJetonSelectionne < static_cast<int>(jetons.size())) {
                Harmonies::Jeton jeton = jetons[indexJetonSelectionne];
                
                if (partie->placerJetonUnParUn(coord, jeton)) {
                    emit messageInfoChange("Jeton placé.");
                    if (joueur->getJetonsAPlacer().empty()) {
                        mode = ModeSelection::AUCUNE;
                        indexJetonSelectionne = -1;
                        emit messageInfoChange("Tous les jetons sont placés. Vous pouvez placer un cube ou terminer votre tour.");
                    } else {
                        mode = ModeSelection::AUCUNE; // On oblige à recliquer sur un autre jeton, ou on reste en JETON_MAIN ?
                        indexJetonSelectionne = -1;
                    }
                    emit miseAJourDemandee();
                } else {
                    emit messageInfoChange("Impossible de placer ce jeton ici.");
                }
            }
        } 
        else if (mode == ModeSelection::JETON_TRICHE) {
            Harmonies::Jeton jeton(couleurTricheSelectionnee);
            if (joueur->getPlateauModifiable().contientCase(coord)) {
                Harmonies::Case& c = joueur->getPlateauModifiable().getCase(coord);
                if (c.ajouterJeton(jeton)) {
                    emit messageInfoChange("Jeton de triche placé.");
                    // Ne pas annuler la sélection pour permettre d'en placer plusieurs à la suite
                    emit miseAJourDemandee();
                } else {
                    emit messageInfoChange("Impossible de placer le jeton de triche ici (règles de pose).");
                }
            }
        }
        else if (mode == ModeSelection::CARTE_JOUEUR && carteSelectionnee != nullptr) {
            // Trouver l'index de la carte active
            auto& cartes = joueur->getCartesAnimalActives();
            int index = -1;
            for (size_t i = 0; i < cartes.size(); ++i) {
                if (cartes[i].get() == carteSelectionnee) {
                    index = static_cast<int>(i);
                    break;
                }
            }
            if (index != -1) {
                if (partie->placerCubeAnimalJoueurActif(index, coord)) {
                    emit messageInfoChange("Cube animal placé.");
                    annulerSelection(true);
                    emit miseAJourDemandee();
                } else {
                    emit messageInfoChange("Impossible de placer le cube animal ici (motif invalide).");
                }
            } else {
                annulerSelection(); // Carte non trouvée
            }
        }
        else if (mode == ModeSelection::CARTE_ESPRIT) {
            if (partie->placerCubeEspritJoueurActif(coord)) {
                emit messageInfoChange("Cube esprit placé.");
                annulerSelection(true);
                emit miseAJourDemandee();
            } else {
                emit messageInfoChange("Impossible de placer le cube esprit ici (motif invalide).");
            }
        }
        else {
            annulerSelection();
        }
    } catch (const HarmoniesException& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.getInfo()));
    } catch (const std::exception& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.what()));
    }
}

void ControleurGraphique::onCarteJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Carte* carte) {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    if (joueur != &partie->getJoueurActif()) {
        emit messageInfoChange("Ce n'est pas le tour de ce joueur.");
        return;
    }

    if (joueur->getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    // Est-ce une carte animal active ?
    auto& actives = joueur->getCartesAnimalActives();
    bool trouve = false;
    for (auto& c : actives) {
        if (c.get() == carte) {
            trouve = true;
            break;
        }
    }

    if (trouve) {
        mode = ModeSelection::CARTE_JOUEUR;
        carteSelectionnee = carte;
        emit messageInfoChange("Carte animal sélectionnée. Cliquez sur une case pour poser un cube.");
        emit miseAJourDemandee();
    } else if (joueur->getCarteEsprit() == carte) {
        mode = ModeSelection::CARTE_ESPRIT;
        carteSelectionnee = carte;
        emit messageInfoChange("Carte esprit sélectionnée. Cliquez sur une case pour poser un cube.");
        emit miseAJourDemandee();
    } else {
        annulerSelection();
    }
}

void ControleurGraphique::onEmplacementPlateauCentralClique(size_t index) {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    if (partie->getJoueurActif().getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    try {
        if (partie->choisirEmplacement(static_cast<int>(index))) {
            emit messageInfoChange("Emplacement choisi ! Sélectionnez un jeton de votre main à placer.");
            mode = ModeSelection::AUCUNE; // Attente d'un clic sur jetonMainClique
            indexJetonSelectionne = -1;
            emit miseAJourDemandee();
        } else {
            if (partie->aChoisiEmplacementCentral()) {
                emit messageInfoChange("Erreur : Vous avez déjà choisi un emplacement ce tour-ci ! Placez vos jetons actuels.");
            } else {
                emit messageInfoChange("Erreur : Cet emplacement est invalide ou vide.");
            }
            mode = ModeSelection::AUCUNE;
            indexJetonSelectionne = -1;
            carteSelectionnee = nullptr;
            emit miseAJourDemandee();
        }
    } catch (const HarmoniesException& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.getInfo()));
    }
}

void ControleurGraphique::onCarteCentraleCliquee(Harmonies::Carte* carte) {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    if (partie->getJoueurActif().getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    try {
        const auto& visibles = partie->getPlateauCentral().getCartesAnimalVisibles();
        int index = -1;
        for (size_t i = 0; i < visibles.size(); ++i) {
            if (visibles[i].get() == carte) {
                index = static_cast<int>(i);
                break;
            }
        }
        if (index == -1) return;

        // Mode défausse solo : on remplace la carte par une nouvelle de la pioche
        if (mode == ModeSelection::DEFAUSSE_CENTRALE) {
            if (partie->defausserCarteAnimalCentrale(index)) {
                emit messageInfoChange("Carte défaussée et remplacée.");
                annulerSelection(true);
                emit miseAJourDemandee();
            } else {
                emit messageInfoChange("Impossible de défausser cette carte.");
            }
            return;
        }

        // Mode normal : piocher la carte pour soi (piocherCarteAnimalJoueurActif attend index 1-based)
        if (partie->piocherCarteAnimalJoueurActif(index + 1)) {
            emit messageInfoChange("Carte animale piochée !");
            emit miseAJourDemandee();
        } else {
            if (partie->estModeSolo() && partie->aDejaDefausseCarteCentrale()) {
                emit messageInfoChange("Impossible : vous avez déjà défaussé une carte ce tour (actions exclusives).");
            } else {
                emit messageInfoChange("Vous ne pouvez pas piocher cette carte (limite atteinte ou déjà pioché).");
            }
        }
    } catch (const HarmoniesException& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.getInfo()));
    }
}

void ControleurGraphique::onDefausseCentraleDemandee() {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    if (!partie->estModeSolo()) return;
    if (partie->aDejaDefausseCarteCentrale()) {
        emit messageInfoChange("Vous avez déjà défaussé une carte ce tour.");
        return;
    }
    if (partie->aDejaPiocheCarte()) {
        emit messageInfoChange("Impossible : vous avez déjà pioché une carte ce tour (actions exclusives).");
        return;
    }
    mode = ModeSelection::DEFAUSSE_CENTRALE;
    emit messageInfoChange("Cliquez sur une carte du plateau central pour la défausser et la remplacer.");
    emit miseAJourDemandee();
}

void ControleurGraphique::onJetonMainClique(Harmonies::Joueur* joueur, int index) {
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        emit messageInfoChange("La partie est terminée. Aucune action n'est plus possible.");
        return;
    }
    if (joueur != &partie->getJoueurActif()) {
        emit messageInfoChange("Ce n'est pas le tour de ce joueur.");
        return;
    }

    if (joueur->getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    mode = ModeSelection::JETON_MAIN;
    indexJetonSelectionne = index;

    QString nomCouleur = "inconnu";
    auto& jetons = joueur->getJetonsAPlacer();
    if (index >= 0 && index < static_cast<int>(jetons.size())) {
        nomCouleur = Harmonies::couleurToString(jetons[index].getCouleur());
    }

    emit messageInfoChange(QString("Jeton %1 sélectionné. Cliquez sur une case pour le placer.").arg(nomCouleur));
    emit miseAJourDemandee(); // Peut-être utile pour le highlight futur
}

void ControleurGraphique::onChoixEspritClique(Harmonies::Joueur* joueur, int index) {
    if (joueur != &partie->getJoueurActif()) {
        emit messageInfoChange("Ce n'est pas le tour de ce joueur.");
        return;
    }

    try {
        if (joueur->getChoixEspritsInitiaux().size() == 2) {
            joueur->choisirEspritInitial(index);
            emit messageInfoChange(QString("Esprit choisi ! %1, vous pouvez commencer votre tour.").arg(QString::fromStdString(joueur->getNom())));
            emit miseAJourDemandee();
        }
    } catch (const std::exception& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.what()));
    }
}

void ControleurGraphique::onJetonTricheClique(Harmonies::CouleurJeton couleur) {
    mode = ModeSelection::JETON_TRICHE;
    couleurTricheSelectionnee = couleur;
    emit messageInfoChange(QString("Mode Triche : Jeton %1 sélectionné. Cliquez sur une case pour le placer.")
                           .arg(Harmonies::couleurToString(couleur)));
    emit miseAJourDemandee();
}

void ControleurGraphique::onTerminerTour() {
    if (partie->getJoueurActif().getChoixEspritsInitiaux().size() > 0) {
        emit messageInfoChange("Vous devez d'abord choisir votre carte Esprit initiale ! Cliquez sur l'une des deux cartes au-dessus de votre plateau.");
        return;
    }

    try {
        if (partie->terminerTour()) {
            if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
                partie->calculerScores();
                emit partieTerminee();
            } else {
                emit joueurActifChange(QString::fromStdString(partie->getJoueurActif().getNom()));
                emit messageInfoChange(QString("Tour de %1").arg(QString::fromStdString(partie->getJoueurActif().getNom())));
            }
            annulerSelection(true);
            emit miseAJourDemandee();
        } else {
            emit messageInfoChange("Vous DEVEZ prendre et poser 3 jetons avant de terminer votre tour !");
        }
    } catch (const HarmoniesException& e) {
        emit messageInfoChange(QString("Erreur : %1").arg(e.getInfo()));
    }
}

void ControleurGraphique::onQuitter() {
    emit quitterDemande();
}

} // namespace UI
} // namespace Harmonies
