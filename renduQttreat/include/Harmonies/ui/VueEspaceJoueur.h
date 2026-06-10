#pragma once
#include <QGraphicsObject>
#include <QGraphicsTextItem>
#include <vector>
#include "Harmonies/Joueur.h"
#include "Harmonies/ui/VuePlateauPersonnel.h"
#include "Harmonies/ui/CarteItem.h"
#include "Harmonies/ui/JetonItem.h"

namespace Harmonies {
namespace UI {

class VueEspaceJoueur : public QGraphicsObject {
    Q_OBJECT
public:
    explicit VueEspaceJoueur(Joueur* joueur, QGraphicsItem* parent = nullptr);
    ~VueEspaceJoueur() = default;

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    void mettreAJour();

private:
    Joueur* joueurModele;
    VuePlateauPersonnel* vuePlateau;
    std::vector<CarteItem*> vuesCartes;
    std::vector<JetonItem*> vuesJetonsMain;
    std::vector<CarteItem*> vuesChoixEsprit;
    std::vector<CarteItem*> vuesCartesTerminees;
    QGraphicsTextItem* texteInfos;
    std::vector<JetonItem*> vuesJetonsTriche;

signals:
    void casePlateauJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Coordonnee coord);
    void carteJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Carte* carte);
    void jetonMainClique(Harmonies::Joueur* joueur, int index);
    void choixEspritClique(Harmonies::Joueur* joueur, int index);
    void jetonTricheClique(Harmonies::CouleurJeton couleur);
};

}
}
