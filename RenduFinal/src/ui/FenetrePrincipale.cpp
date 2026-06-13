#include "Harmonies/ui/FenetrePrincipale.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsScene>
#include <QApplication>
// ££££££ SAUVEGARDE ££££££
#include <QFileDialog>
#include <QMessageBox>
#include "Harmonies/Jeu.h"
// ££££££ SAUVEGARDE ££££££

namespace Harmonies {
namespace UI {

FenetrePrincipale::FenetrePrincipale(Harmonies::Partie* partieModele, QWidget* parent)
    : QMainWindow(parent), partie(partieModele)
{
    setWindowTitle("Harmonies - Jeu de plateau");
    resize(1280, 800);

    // Initialisation de la vue principale (QGraphicsView)
    vueTable = new VueTableDeJeu(this);
    setCentralWidget(vueTable);

    // Initialisation de VuePartie (qui contient tout le plateau central et les espaces joueurs)
    vuePartie = new VuePartie(partie);
    vueTable->getScene()->addItem(vuePartie);

    // Initialisation du contrôleur
    controleur = new ControleurGraphique(partie, vuePartie, this);

    // Création du HUD
    creerHUD();

    // Connexions des signaux
    connecterSignaux();

    // Ajustement de la vue (zoom initial si nécessaire)
    vueTable->scale(0.3, 0.3); // ajustement pour voir tout le jeu

    // Mettre à jour l'état initial
    onJoueurActifChange(QString::fromStdString(partie->getJoueurActif().getNom()));
    if (partie->getJoueurActif().getChoixEspritsInitiaux().size() > 0) onMessageInfoChange(QString("C'est au tour de %1, choisissez tout d'abord votre carte Esprit").arg(QString::fromStdString(partie->getJoueurActif().getNom())));
    else onMessageInfoChange(QString("C'est au tour de %1").arg(QString::fromStdString(partie->getJoueurActif().getNom())));

    actualiserHUD();
}

FenetrePrincipale::~FenetrePrincipale() {
    // Les enfants QObject (comme vueTable, controleur) sont détruits automatiquement
    // vuePartie est détruit par la QGraphicsScene
}

void FenetrePrincipale::creerHUD() {
    // Panneau principal du HUD
    panneauHUD = new QWidget(this);
    panneauHUD->setObjectName("panneauHUD");
    
    // Labels
    labelJoueurActif = new QLabel("Joueur Actif", panneauHUD);
    labelJoueurActif->setObjectName("labelJoueurActif");
    
    labelInstructions = new QLabel("", panneauHUD);
    labelInstructions->setObjectName("labelInstructions");
    labelInstructions->setWordWrap(true);
    
    labelMessage = new QLabel("Messages du jeu...", panneauHUD);
    labelMessage->setObjectName("labelMessage");
    labelMessage->setWordWrap(true);

    // Boutons
    btnTerminerTour = new QPushButton("Terminer Tour", panneauHUD);
    btnTerminerTour->setObjectName("btnTerminerTour");
    btnTerminerTour->setCursor(Qt::PointingHandCursor);

    btnQuitter = new QPushButton("Quitter", panneauHUD);
    btnQuitter->setObjectName("btnQuitter");
    btnQuitter->setCursor(Qt::PointingHandCursor);

    btnNouvellePartie = new QPushButton("Nouv. Partie", panneauHUD);
    btnNouvellePartie->setObjectName("btnNouvellePartie");
    btnNouvellePartie->setCursor(Qt::PointingHandCursor);

    btnRejouer = new QPushButton("Rejouer", panneauHUD);
    btnRejouer->setObjectName("btnRejouer");
    btnRejouer->setCursor(Qt::PointingHandCursor);

    btnDefausserCarte = new QPushButton("Défausser carte", panneauHUD);
    btnDefausserCarte->setObjectName("btnDefausserCarte");
    btnDefausserCarte->setCursor(Qt::PointingHandCursor);
    btnDefausserCarte->setVisible(partie->estModeSolo());

    // ££££££ SAUVEGARDE ££££££
    btnSauvegarder = new QPushButton("Sauvegarder", panneauHUD);
    btnSauvegarder->setObjectName("btnSauvegarder");
    btnSauvegarder->setCursor(Qt::PointingHandCursor);

    btnCharger = new QPushButton("Charger", panneauHUD);
    btnCharger->setObjectName("btnCharger");
    btnCharger->setCursor(Qt::PointingHandCursor);
    // ££££££ SAUVEGARDE ££££££

    // Layout du HUD
    QVBoxLayout* layoutHUD = new QVBoxLayout(panneauHUD);
    layoutHUD->addWidget(labelJoueurActif);
    layoutHUD->addWidget(labelInstructions);
    layoutHUD->addSpacing(5);
    layoutHUD->addWidget(labelMessage);
    layoutHUD->addSpacing(10);
    layoutHUD->addWidget(btnDefausserCarte);
    layoutHUD->addWidget(btnTerminerTour);

    QHBoxLayout* layoutRejouer = new QHBoxLayout();
    layoutRejouer->addWidget(btnNouvellePartie);
    layoutRejouer->addWidget(btnRejouer);
    layoutHUD->addLayout(layoutRejouer);

    // ££££££ SAUVEGARDE ££££££
    QHBoxLayout* layoutSauvegarde = new QHBoxLayout();
    layoutSauvegarde->addWidget(btnSauvegarder);
    layoutSauvegarde->addWidget(btnCharger);
    layoutHUD->addLayout(layoutSauvegarde);
    // ££££££ SAUVEGARDE ££££££

    layoutHUD->addWidget(btnQuitter);
    
    // Application de la charte graphique CSS
    panneauHUD->setStyleSheet(R"(
        QWidget#panneauHUD {
            background: rgba(237,232,208, 200);
            border: 2px solid #5c4033;
            border-radius: 12px;
            min-width: 350px;
        }

        QLabel#labelJoueurActif {
            color: #5c4033;
            font-size: 22px;
            font-weight: bold;
            background: transparent;
        }

        QLabel#labelInstructions {
            color: #5c4033;
            font-size: 16px;
            font-style: italic;
            margin-top: 5px;
            margin-bottom: 5px;
            background: transparent;
        }

        QLabel#labelMessage {
            color: #5c4033;
            font-size: 16px;
            background: transparent;
            padding: 8px;
            border-radius: 4px;
        }

        /* Style commun pour TOUS les boutons du HUD */
        QPushButton#btnTerminerTour,
        QPushButton#btnNouvellePartie,
        QPushButton#btnRejouer,
        QPushButton#btnQuitter,
        QPushButton#btnPiocherCarte,
        QPushButton#btnDefausserCarte,
        QPushButton#btnSauvegarder,
        QPushButton#btnCharger {
            background: rgba(255, 252, 245, 220);
            color: #5c4033;
            border: 2px solid #5c4033;
            border-radius: 6px;
            padding: 15px;
            font-size: 16px;
            font-weight: bold;
        }

        /* Effet au survol commun pour TOUS les boutons (Inversion de couleur) */
        QPushButton#btnTerminerTour:hover,
        QPushButton#btnNouvellePartie:hover,
        QPushButton#btnRejouer:hover,
        QPushButton#btnQuitter:hover,
        QPushButton#btnPiocherCarte:hover,
        QPushButton#btnDefausserCarte:hover,
        QPushButton#btnSauvegarder:hover,
        QPushButton#btnCharger:hover {
            background: #5c4033;
            color: #fffcf5;
        }
    )");

    panneauHUD->adjustSize();

    // Positionnement du HUD en bas à droite
    // On met à jour la position au redimensionnement via event filter ou directement ici au début
    // On peut utiliser la fonction de redimensionnement de QMainWindow mais pour l'instant :
    int padding = 20;
    panneauHUD->move(width() - panneauHUD->width() - padding, height() - panneauHUD->height() - padding);
}

void FenetrePrincipale::connecterSignaux() {
    connect(controleur, &ControleurGraphique::miseAJourDemandee, this, &FenetrePrincipale::onMiseAJourDemandee);
    connect(controleur, &ControleurGraphique::messageInfoChange, this, &FenetrePrincipale::onMessageInfoChange);
    connect(controleur, &ControleurGraphique::joueurActifChange, this, &FenetrePrincipale::onJoueurActifChange);
    connect(controleur, &ControleurGraphique::partieTerminee, this, &FenetrePrincipale::onPartieTerminee);
    connect(controleur, &ControleurGraphique::quitterDemande, this, &FenetrePrincipale::onQuitterDemande);

    connect(btnTerminerTour, &QPushButton::clicked, controleur, &ControleurGraphique::onTerminerTour);
    connect(btnDefausserCarte, &QPushButton::clicked, controleur, &ControleurGraphique::onDefausseCentraleDemandee);
    connect(btnNouvellePartie, &QPushButton::clicked, this, &FenetrePrincipale::onNouvellePartieDemande);
    connect(btnRejouer, &QPushButton::clicked, this, &FenetrePrincipale::onRejouerDemande);
    connect(btnQuitter, &QPushButton::clicked, controleur, &ControleurGraphique::onQuitter);
    // ££££££ SAUVEGARDE ££££££
    connect(btnSauvegarder, &QPushButton::clicked, this, &FenetrePrincipale::onSauvegarderDemande);
    connect(btnCharger,     &QPushButton::clicked, this, &FenetrePrincipale::onChargerDemande);
    // ££££££ SAUVEGARDE ££££££
}

void FenetrePrincipale::onMiseAJourDemandee() {
    vuePartie->mettreAJour();
    actualiserHUD();
}

void FenetrePrincipale::onMessageInfoChange(const QString& message) {
    labelMessage->setText(message);
}

void FenetrePrincipale::onJoueurActifChange(const QString& nom) {
    labelJoueurActif->setText(QString("Joueur : %1").arg(nom));
    actualiserHUD();
}

void FenetrePrincipale::onPartieTerminee() {
    btnTerminerTour->setEnabled(false);
    labelJoueurActif->setText("Partie Terminée !");

    // Raison de la fin
    QString raison;
    if (partie->verifierFinPartie() == Harmonies::RaisonFinPartie::PLUS_DE_JETONS) {
        raison = "Le sac de jetons est épuisé.";
    } else {
        raison = "Un joueur a 2 cases libres ou moins sur son plateau.";
    }

    // Construction du message scores + gagnant
    const auto& joueurs = partie->getJoueurs();
    int scoreMax = -1;
    bool egalite = false;
    const Harmonies::Joueur* gagnant = nullptr;

    QString scores;
    for (const auto& j : joueurs) {
        scores += QString("• %1 : %2 pts\n")
            .arg(QString::fromStdString(j.getNom()))
            .arg(j.getScore());
        if (j.getScore() > scoreMax) {
            scoreMax = j.getScore();
            gagnant = &j;
            egalite = false;
        } else if (j.getScore() == scoreMax) {
            egalite = true;
        }
    }

    QString conclusion;
    if (joueurs.size() > 1) {
        if (egalite) {
            conclusion = "Égalité !";
        } else if (gagnant) {
            conclusion = QString("Gagnant : %1 avec %2 pts !")
                .arg(QString::fromStdString(gagnant->getNom()))
                .arg(scoreMax);
        }
    }

    QString scoreSoleil;
    if (partie->estModeSolo()) {
        int soleils = partie->calculerScoreSoleil();
        const Joueur& j = partie->getJoueurs()[0];
        QString bonusFace  = (j.getPlateau().getFacePlateau() == 'A' || j.getPlateau().getFacePlateau() == 'a')
                             ? "+1 (Face A)" : "+0 (Face B)";
        QString bonusEsprit;
        const auto* esprit = j.getCarteEsprit();
        if (!esprit)                                            bonusEsprit = "+2 (sans carte Esprit)";
        else if (dynamic_cast<const Harmonies::CartePaysage*>(esprit)) bonusEsprit = "+1 (carte Paysage)";
        else                                                    bonusEsprit = "+0 (carte Quantité)";

        scoreSoleil = QString("\n--- Score Soleil (Solo) ---\n"
                              "Points : %1  →  %2 soleil(s) de base\n"
                              "Bonus face    : %3\n"
                              "Bonus esprit  : %4\n"
                              "Total : %5 soleil(s)")
            .arg(j.getScore()).arg(soleils -
                ((j.getPlateau().getFacePlateau()=='A'||j.getPlateau().getFacePlateau()=='a') ? 1 : 0) -
                (!esprit ? 2 : (dynamic_cast<const Harmonies::CartePaysage*>(esprit) ? 1 : 0)))
            .arg(bonusFace).arg(bonusEsprit).arg(soleils);
    }

    QString message = QString("Fin de partie — %1\n\nScores :\n%2\n%3%4")
        .arg(raison).arg(scores).arg(conclusion).arg(scoreSoleil);

    labelMessage->setText(message);
    actualiserHUD();
    QMessageBox::information(this, "Fin de partie", message);
}

void FenetrePrincipale::onQuitterDemande() {
    QApplication::quit();
}

void FenetrePrincipale::onNouvellePartieDemande() {
    emit nouvellePartieDemandee(false);
}

void FenetrePrincipale::onRejouerDemande() {
    emit nouvellePartieDemandee(true);
}

// Pour s'assurer que le HUD reste en bas à droite quand on redimensionne
void FenetrePrincipale::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    if (panneauHUD) {
        int padding = 20;
        panneauHUD->move(width() - panneauHUD->width() - padding, height() - panneauHUD->height() - padding);
    }
}

void FenetrePrincipale::actualiserHUD() {
    // En fin de partie, bloquer toutes les actions et ne pas recalculer les instructions
    if (partie->verifierFinPartie() != Harmonies::RaisonFinPartie::NON_TERMINEE) {
        labelInstructions->setText("La partie est terminée.");
        btnTerminerTour->setEnabled(false);
        btnDefausserCarte->setEnabled(false);
        if (panneauHUD) {
            panneauHUD->adjustSize();
            int padding = 20;
            panneauHUD->move(width() - panneauHUD->width() - padding, height() - panneauHUD->height() - padding);
        }
        return;
    }

    auto& joueurActif = partie->getJoueurActif();

    if (joueurActif.getChoixEspritsInitiaux().size() > 0) {
        labelInstructions->setText("Action requise : Choisissez votre carte Esprit initiale.");
        btnTerminerTour->setEnabled(false);
    } else {
        bool aChoisiEmplacement = partie->aChoisiEmplacementCentral();
        bool aDesJetonsAPlacer = !joueurActif.getJetonsAPlacer().empty();
        bool peutTerminer = aChoisiEmplacement && !aDesJetonsAPlacer;

        QString texteInstructions = "Actions possibles :\n";
        
        if (partie->estModeSolo()) {
            bool peutDefausser = !partie->aDejaDefausseCarteCentrale() && !partie->aDejaPiocheCarte();
            btnDefausserCarte->setEnabled(peutDefausser);
            if (peutDefausser) {
                texteInstructions += "- Défausser 1 carte centrale  ┐ (exclusif)\n";
            }
        }

        if (!partie->aDejaPiocheCarte()) {
            bool peutPiocher = !partie->estModeSolo() || !partie->aDejaDefausseCarteCentrale();
            if (peutPiocher) {
                if (partie->estModeSolo()) {
                    texteInstructions += "- Piocher 1 carte Animal      ┘ (exclusif)\n";
                } else {
                    texteInstructions += "- Piocher 1 carte Animal (optionnel)\n";
                }
            }
        }

        if (!aChoisiEmplacement) {
            texteInstructions += "- Prendre et placer 3 jetons (obligatoire)\n";
        } else if (aDesJetonsAPlacer) {
            texteInstructions += "- Placer les jetons restants (obligatoire)\n";
        }

        if (partie && partie->getModeEspritActif()) {
            texteInstructions += "- Placer 1 cube depuis une carte (optionnel)\n";
        } else {
            texteInstructions += "- Placer 1 cube depuis une carte Animal (optionnel)\n";
        }

        labelInstructions->setText(texteInstructions);
        btnTerminerTour->setEnabled(peutTerminer);
    }

    if (panneauHUD) {
        panneauHUD->adjustSize();
        int padding = 20;
        panneauHUD->move(width() - panneauHUD->width() - padding, height() - panneauHUD->height() - padding);
    }
}

// ££££££ SAUVEGARDE ££££££
void FenetrePrincipale::onSauvegarderDemande() {
    QString chemin = QFileDialog::getSaveFileName(
        this, "Sauvegarder la partie", "partie.json", "JSON (*.json)");
    if (chemin.isEmpty()) return;
    try {
        Harmonies::Jeu::getInstance().sauvegarderPartie(chemin.toStdString());
        QMessageBox::information(this, "Sauvegarde", "Partie sauvegardée avec succès !");
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erreur de sauvegarde", QString::fromStdString(e.what()));
    }
}

void FenetrePrincipale::onChargerDemande() {
    QString chemin = QFileDialog::getOpenFileName(
        this, "Charger une partie", "", "JSON (*.json)");
    if (chemin.isEmpty()) return;
    emit partieChargeeSignal(chemin);
}
// ££££££ SAUVEGARDE ££££££

} // namespace UI
} // namespace Harmonies
