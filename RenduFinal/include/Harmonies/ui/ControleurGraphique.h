#pragma once

#include <QObject>
#include <QString>
#include "Harmonies/Partie.h"
#include "Harmonies/ui/VuePartie.h"

namespace Harmonies {
namespace UI {

enum class ModeSelection {
    AUCUNE,              // Rien de sélectionné
    JETON_MAIN,          // Un jeton de la main est sélectionné -> attente clic case
    CARTE_JOUEUR,        // Une carte animal active du joueur est sélectionnée -> attente clic case
    CARTE_ESPRIT,        // La carte esprit du joueur est sélectionnée -> attente clic case
    JETON_TRICHE,        // Mode debug : un jeton infini est sélectionné
    DEFAUSSE_CENTRALE    // Solo : sélectionner une carte centrale à défausser et remplacer
};

class ControleurGraphique : public QObject {
    Q_OBJECT
public:
    explicit ControleurGraphique(Harmonies::Partie* partie, Harmonies::UI::VuePartie* vuePartie, QObject* parent = nullptr);

    ModeSelection getModeSelection() const { return mode; }

private:
    Harmonies::Partie* partie;
    Harmonies::UI::VuePartie* vuePartie;
    
    ModeSelection mode;
    int indexJetonSelectionne;     // Index du jeton sélectionné dans la main (0, 1 ou 2)
    Harmonies::Carte* carteSelectionnee;      // Pointeur vers la carte sélectionnée
    Harmonies::CouleurJeton couleurTricheSelectionnee; // Couleur du jeton de triche
    
    void annulerSelection(bool silencieux = false);
    void verifierEtatFinDeTour();

public slots:
    // Slots recevant les signaux de VuePartie
    void onCasePlateauJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Coordonnee coord);
    void onCarteJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Carte* carte);
    void onEmplacementPlateauCentralClique(size_t index);
    void onCarteCentraleCliquee(Harmonies::Carte* carte);
    void onJetonMainClique(Harmonies::Joueur* joueur, int index);
    void onChoixEspritClique(Harmonies::Joueur* joueur, int index);
    void onJetonTricheClique(Harmonies::CouleurJeton couleur);
    
    // Slots des boutons HUD
    void onTerminerTour();
    void onQuitter();
    void onDefausseCentraleDemandee();

signals:
    void miseAJourDemandee();            // Demande à redessiner tout (ex: update)
    void messageInfoChange(const QString& message); // Change le texte du HUD
    void joueurActifChange(const QString& nomJoueur); // Mise à jour du HUD quand le joueur actif change
    void partieTerminee();               // Signal de fin de partie
    void quitterDemande();               // Pour quitter l'application
};

} // namespace UI
} // namespace Harmonies
