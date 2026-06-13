#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include "Harmonies/Partie.h"
#include "Harmonies/ui/VueTableDeJeu.h"
#include "Harmonies/ui/VuePartie.h"
#include "Harmonies/ui/ControleurGraphique.h"

namespace Harmonies {
namespace UI {

class FenetrePrincipale : public QMainWindow {
    Q_OBJECT
public:
    explicit FenetrePrincipale(Harmonies::Partie* partieModele, QWidget* parent = nullptr);
    ~FenetrePrincipale();

private:
    Harmonies::Partie* partie;
    VueTableDeJeu* vueTable;
    VuePartie* vuePartie;
    ControleurGraphique* controleur;

    // Widgets du HUD
    QWidget* panneauHUD;
    QLabel* labelJoueurActif;
    QLabel* labelInstructions;
    QLabel* labelMessage;
    QPushButton* btnTerminerTour;
    QPushButton* btnNouvellePartie;
    QPushButton* btnRejouer;
    QPushButton* btnQuitter;

    QPushButton* btnDefausserCarte;

    QPushButton* btnSauvegarder;
    QPushButton* btnCharger;

    void creerHUD();
    void connecterSignaux();
    void actualiserHUD();

signals:
    void nouvellePartieDemandee(bool garderParametres);
    void partieChargeeSignal(const QString& chemin);

private slots:
    void onMiseAJourDemandee();
    void onMessageInfoChange(const QString& message);
    void onJoueurActifChange(const QString& nom);
    void onPartieTerminee();
    void onQuitterDemande();
    void onNouvellePartieDemande();
    void onRejouerDemande();

    void onSauvegarderDemande();
    void onChargerDemande();

protected:
    void resizeEvent(QResizeEvent* event) override;
};

} // namespace UI
} // namespace Harmonies
