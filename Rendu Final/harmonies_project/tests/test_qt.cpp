#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QPushButton>
#include <QHBoxLayout>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QWheelEvent>
#include <vector>
#include <memory>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QFormLayout>
#include <sstream>
#include "Harmonies/ui/VueTableDeJeu.h"
#include "Harmonies/ui/VuePlateauPersonnel.h"
#include "Harmonies/ui/VuePlateauCentral.h"
#include "Harmonies/ui/VuePartie.h"
#include "Harmonies/PlateauPersonnel.h"
#include "Harmonies/Pioche.h"
#include "Harmonies/Partie.h"
#include "Harmonies/ui/CarteItem.h"
#include "Harmonies/ui/RessourcesUI.h"
#include "Harmonies/ui/VueEspaceJoueur.h"
#include "Harmonies/ui/JetonItem.h"
#include "Harmonies/HarmoniesException.h"
#include "Harmonies/ui/ControleurGraphique.h"
#include "Harmonies/ui/FenetrePrincipale.h"

class ZoomableView : public QGraphicsView {
public:
    ZoomableView(QWidget* parent = nullptr) : QGraphicsView(parent) {
        setDragMode(QGraphicsView::ScrollHandDrag);
    }

protected:
    void wheelEvent(QWheelEvent* event) override {
        if (event->angleDelta().y() > 0) {
            scale(1.15, 1.15);
        } else {
            scale(1.0 / 1.15, 1.0 / 1.15);
        }
    }
};

void test_plateau_virtuel() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Table Virtuelle (MVC Propre)");
    window->resize(1200, 800);
    
    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    
    Harmonies::UI::VueTableDeJeu* table = new Harmonies::UI::VueTableDeJeu();
    layout->addWidget(table);
    
    Harmonies::PlateauPersonnel* modeleFaceA = new Harmonies::PlateauPersonnel('A');
    Harmonies::PlateauPersonnel* modeleFaceB = new Harmonies::PlateauPersonnel('B');
    
    Harmonies::Coordonnee cA{0, 0};
    modeleFaceA->getCase(cA).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    modeleFaceA->getCase(cA).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    modeleFaceA->getCase(cA).ajouterCube(Harmonies::Cube(Harmonies::TypeCube::ESPRIT));
    
    Harmonies::Coordonnee cB{1, 1};
    Harmonies::Coordonnee cB2{1, 2};
    modeleFaceB->getCase(cB).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::GRIS));
    modeleFaceB->getCase(cB).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::GRIS));
    modeleFaceB->getCase(cB).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::GRIS));
    modeleFaceB->getCase(cB).ajouterCube(Harmonies::Cube(Harmonies::TypeCube::ANIMAL));

    modeleFaceB->getCase(cB2).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    modeleFaceB->getCase(cB2).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    
    Harmonies::UI::VuePlateauPersonnel* vuePlateau = new Harmonies::UI::VuePlateauPersonnel(modeleFaceA);
    table->getScene()->addItem(vuePlateau);
    
    QHBoxLayout *btnLayout = new QHBoxLayout;
    QPushButton *btnA = new QPushButton("Afficher Modèle Face A");
    QPushButton *btnB = new QPushButton("Afficher Modèle Face B");
    
    btnLayout->addWidget(btnA);
    btnLayout->addWidget(btnB);
    layout->addLayout(btnLayout);
    
    window->setCentralWidget(central);
    
    QObject::connect(btnA, &QPushButton::clicked, [vuePlateau, modeleFaceA](){ 
        vuePlateau->setModele(modeleFaceA); 
    });
    QObject::connect(btnB, &QPushButton::clicked, [vuePlateau, modeleFaceB](){ 
        vuePlateau->setModele(modeleFaceB); 
    });
    
    QObject::connect(window, &QObject::destroyed, [modeleFaceA, modeleFaceB]() {
        delete modeleFaceA;
        delete modeleFaceB;
    });

    window->show();
}

void test_cartes() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Cartes");
    window->resize(1200, 800);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    
    Harmonies::PiocheAnimal piocheA;
    Harmonies::PiocheEsprit piocheE;
    
    int x = 0;
    int y = 0;
    int max_height = 0;
    int cols = 10;
    int count = 0;

    std::vector<std::unique_ptr<Harmonies::Carte>> toutesLesCartes;

    auto carteAnimal = piocheA.piocherAnimal();
    while (carteAnimal) {
        toutesLesCartes.push_back(std::move(carteAnimal));
        carteAnimal = piocheA.piocherAnimal();
    }

    auto carteEsprit = piocheE.piocherEsprit();
    while (carteEsprit) {
        toutesLesCartes.push_back(std::move(carteEsprit));
        carteEsprit = piocheE.piocherEsprit();
    }

    std::sort(toutesLesCartes.begin(), toutesLesCartes.end(), [](const std::unique_ptr<Harmonies::Carte>& a, const std::unique_ptr<Harmonies::Carte>& b) {
        return a->getId() < b->getId();
    });

    for (const auto& cartePtr : toutesLesCartes) {
        Harmonies::Carte* carte = cartePtr.get();
        
        Harmonies::UI::CarteItem* item = new Harmonies::UI::CarteItem(carte);
        item->setPos(x, y);
        scene->addItem(item);
        
        std::stringstream ss;
        ss << *carte;
        QGraphicsTextItem* text = new QGraphicsTextItem(QString::fromStdString(ss.str()));
        text->setPos(x, y + item->boundingRect().height());
        text->setDefaultTextColor(Qt::white);
        scene->addItem(text);
        
        QGraphicsRectItem* bg = new QGraphicsRectItem(text->boundingRect());
        bg->setBrush(Qt::black);
        bg->setPos(x, y + item->boundingRect().height());
        bg->setZValue(-1); 
        scene->addItem(bg);

        x += item->boundingRect().width() + 20;
        if (item->boundingRect().height() + text->boundingRect().height() + 50 > max_height) {
            max_height = item->boundingRect().height() + text->boundingRect().height() + 50;
        }

        count++;
        if (count >= cols) {
            count = 0;
            x = 0;
            y += max_height;
            max_height = 0;
        }
    }
    
    window->setCentralWidget(view);
    view->scale(0.2, 0.2); // Rendre plus petit pour tout voir
    window->show();
}

void test_offsets_cubes() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Décalage Cubes");
    window->resize(1200, 800);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinStartX = new QSpinBox(); spinStartX->setRange(-1000, 1000); spinStartX->setValue(20);
    QSpinBox* spinStartY = new QSpinBox(); spinStartY->setRange(-1000, 1000); spinStartY->setValue(20);
    QSpinBox* spinStepX = new QSpinBox(); spinStepX->setRange(-1000, 1000); spinStepX->setValue(100);
    QSpinBox* spinStepY = new QSpinBox(); spinStepY->setRange(-1000, 1000); spinStepY->setValue(0);
    QDoubleSpinBox* spinScale = new QDoubleSpinBox(); spinScale->setRange(0.01, 2.0); spinScale->setSingleStep(0.01); spinScale->setValue(0.15);
    
    formLayout->addRow("Start X:", spinStartX);
    formLayout->addRow("Start Y:", spinStartY);
    formLayout->addRow("Step X:", spinStepX);
    formLayout->addRow("Step Y:", spinStepY);
    formLayout->addRow("Scale Cube:", spinScale);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);
    
    Harmonies::PiocheAnimal piocheA;
    std::unique_ptr<Harmonies::CarteAnimal> fennec;
    auto carteA = piocheA.piocherAnimal();
    while (carteA) {
        if (carteA->getId() == 23) {
            fennec = std::move(carteA);
            break;
        }
        carteA = piocheA.piocherAnimal();
    }
    if (!fennec) {
        Harmonies::PiocheAnimal p2;
        fennec = p2.piocherAnimal();
    }
    
    Harmonies::UI::CarteItem* itemCarte = new Harmonies::UI::CarteItem(fennec.get());
    scene->addItem(itemCarte);
    
    QPixmap pixCube = Harmonies::UI::RessourcesUI::getInstance().getCubePixmap(Harmonies::TypeCube::ANIMAL);
    QGraphicsPixmapItem* cube1 = new QGraphicsPixmapItem(pixCube);
    QGraphicsPixmapItem* cube2 = new QGraphicsPixmapItem(pixCube);
    cube1->setParentItem(itemCarte);
    cube2->setParentItem(itemCarte);
    
    auto updateCubes = [=]() {
        double scale = spinScale->value();
        cube1->setScale(scale);
        cube2->setScale(scale);
        
        double sx = spinStartX->value();
        double sy = spinStartY->value();
        double stx = spinStepX->value();
        double sty = spinStepY->value();
        
        cube1->setPos(sx, sy);
        cube2->setPos(sx + stx, sy + sty);
        
        lblValues->setText(QString("startX: %1\nstartY: %2\nstepX: %3\nstepY: %4\nscale: %5")
                           .arg(sx).arg(sy).arg(stx).arg(sty).arg(scale));
    };
    
    QObject::connect(spinStartX, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStartY, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStepX, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStepY, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinScale, &QDoubleSpinBox::valueChanged, updateCubes);
    
    updateCubes();
    
    window->setCentralWidget(central);
    view->scale(0.5, 0.5);
    window->show();
}

void test_offsets_cubes_esprit() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Décalage Cubes Esprit");
    window->resize(1200, 800);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinStartX = new QSpinBox(); spinStartX->setRange(-1000, 1000); spinStartX->setValue(20);
    QSpinBox* spinStartY = new QSpinBox(); spinStartY->setRange(-1000, 1000); spinStartY->setValue(20);
    QSpinBox* spinStepX = new QSpinBox(); spinStepX->setRange(-1000, 1000); spinStepX->setValue(100);
    QSpinBox* spinStepY = new QSpinBox(); spinStepY->setRange(-1000, 1000); spinStepY->setValue(0);
    QDoubleSpinBox* spinScale = new QDoubleSpinBox(); spinScale->setRange(0.01, 2.0); spinScale->setSingleStep(0.01); spinScale->setValue(0.15);
    
    formLayout->addRow("Start X:", spinStartX);
    formLayout->addRow("Start Y:", spinStartY);
    formLayout->addRow("Step X:", spinStepX);
    formLayout->addRow("Step Y:", spinStepY);
    formLayout->addRow("Scale Cube:", spinScale);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);
    
    Harmonies::PiocheEsprit piocheE;
    std::unique_ptr<Harmonies::CarteEsprit> lion;
    auto carteE = piocheE.piocherEsprit();
    while (carteE) {
        if (carteE->getId() == 33) {
            lion = std::move(carteE);
            break;
        }
        carteE = piocheE.piocherEsprit();
    }
    if (!lion) {
        Harmonies::PiocheEsprit p2;
        lion = p2.piocherEsprit();
    }
    
    Harmonies::UI::CarteItem* itemCarte = new Harmonies::UI::CarteItem(lion.get());
    scene->addItem(itemCarte);
    
    QPixmap pixCubeEsprit = Harmonies::UI::RessourcesUI::getInstance().getCubePixmap(Harmonies::TypeCube::ESPRIT);
    QPixmap pixCubeAnimal = Harmonies::UI::RessourcesUI::getInstance().getCubePixmap(Harmonies::TypeCube::ANIMAL);
    
    QGraphicsPixmapItem* cube1 = new QGraphicsPixmapItem(pixCubeEsprit);
    QGraphicsPixmapItem* cube2 = new QGraphicsPixmapItem(pixCubeAnimal);
    cube1->setParentItem(itemCarte);
    cube2->setParentItem(itemCarte);
    
    auto updateCubes = [=]() {
        double scale = spinScale->value();
        cube1->setScale(scale);
        cube2->setScale(scale);
        
        double sx = spinStartX->value();
        double sy = spinStartY->value();
        double stx = spinStepX->value();
        double sty = spinStepY->value();
        
        cube1->setPos(sx, sy);
        cube2->setPos(sx + stx, sy + sty);
        
        lblValues->setText(QString("startX: %1\nstartY: %2\nstepX: %3\nstepY: %4\nscale: %5\nCube 1: Esprit\nCube 2: Animal")
                           .arg(sx).arg(sy).arg(stx).arg(sty).arg(scale));
    };
    
    QObject::connect(spinStartX, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStartY, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStepX, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinStepY, &QSpinBox::valueChanged, updateCubes);
    QObject::connect(spinScale, &QDoubleSpinBox::valueChanged, updateCubes);
    
    updateCubes();
    
    window->setCentralWidget(central);
    view->scale(0.5, 0.5);
    window->show();
}

void test_offsets_espace_joueur() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Espace Joueur");
    window->resize(1200, 800);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinCardsStartX = new QSpinBox(); spinCardsStartX->setRange(-3000, 3000); spinCardsStartX->setValue(-165);
    QSpinBox* spinCardsStartY = new QSpinBox(); spinCardsStartY->setRange(-3000, 3000); spinCardsStartY->setValue(-750);
    QSpinBox* spinCardStepX = new QSpinBox(); spinCardStepX->setRange(-1000, 3000); spinCardStepX->setValue(450);
    QSpinBox* spinEspritX = new QSpinBox(); spinEspritX->setRange(-3000, 3000); spinEspritX->setValue(-550); // À ajuster si besoin
    QSpinBox* spinEspritY = new QSpinBox(); spinEspritY->setRange(-3000, 3000); spinEspritY->setValue(-750); // À ajuster si besoin
    QDoubleSpinBox* spinScaleCards = new QDoubleSpinBox(); spinScaleCards->setRange(0.01, 2.0); spinScaleCards->setSingleStep(0.01); spinScaleCards->setValue(0.7);
    
    QSpinBox* spinTextX = new QSpinBox(); spinTextX->setRange(-3000, 3000); spinTextX->setValue(0);
    QSpinBox* spinTextY = new QSpinBox(); spinTextY->setRange(-3000, 3000); spinTextY->setValue(-150);
    QDoubleSpinBox* spinScaleText = new QDoubleSpinBox(); spinScaleText->setRange(0.1, 10.0); spinScaleText->setSingleStep(0.1); spinScaleText->setValue(3.0);
    
    formLayout->addRow("Cards Start X:", spinCardsStartX);
    formLayout->addRow("Cards Start Y:", spinCardsStartY);
    formLayout->addRow("Card Step X:", spinCardStepX);
    formLayout->addRow("Esprit X:", spinEspritX);
    formLayout->addRow("Esprit Y:", spinEspritY);
    formLayout->addRow("Scale Cards:", spinScaleCards);
    formLayout->addRow("Text X:", spinTextX);
    formLayout->addRow("Text Y:", spinTextY);
    formLayout->addRow("Scale Text:", spinScaleText);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);

    // Plateau
    Harmonies::PlateauPersonnel* modelePlateau = new Harmonies::PlateauPersonnel('A');
    Harmonies::Coordonnee cA{0, 0};
    modelePlateau->getCase(cA).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    modelePlateau->getCase(cA).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    modelePlateau->getCase(cA).ajouterCube(Harmonies::Cube(Harmonies::TypeCube::ESPRIT));

    Harmonies::UI::VuePlateauPersonnel* vuePlateau = new Harmonies::UI::VuePlateauPersonnel(modelePlateau);
    scene->addItem(vuePlateau);

    // Stockage pour mémoire
    static std::vector<std::unique_ptr<Harmonies::Carte>> memoireCartes;

    // Cartes Animaux
    Harmonies::PiocheAnimal piocheA;
    std::vector<Harmonies::UI::CarteItem*> cartesAnimaux;
    for (int i = 0; i < 4; ++i) {
        auto c = piocheA.piocherAnimal();
        if (c) {
            auto* item = new Harmonies::UI::CarteItem(c.get());
            scene->addItem(item);
            cartesAnimaux.push_back(item);
            memoireCartes.push_back(std::move(c));
        }
    }

    // Carte Esprit
    Harmonies::PiocheEsprit piocheE;
    Harmonies::UI::CarteItem* carteEspritItem = nullptr;
    auto cE = piocheE.piocherEsprit();
    if (cE) {
        carteEspritItem = new Harmonies::UI::CarteItem(cE.get());
        scene->addItem(carteEspritItem);
        memoireCartes.push_back(std::move(cE));
    }
    
    // Texte Infos Joueur
    QGraphicsTextItem* texteInfos = new QGraphicsTextItem("Gabin - Score: 42");
    texteInfos->setDefaultTextColor(Qt::black);
    scene->addItem(texteInfos);
    
    auto updateLayout = [=]() {
        double scale = spinScaleCards->value();
        
        double cStartX = spinCardsStartX->value();
        double cStartY = spinCardsStartY->value();
        double cStepX = spinCardStepX->value();
        
        for (size_t i = 0; i < cartesAnimaux.size(); ++i) {
            cartesAnimaux[i]->setScale(scale);
            cartesAnimaux[i]->setPos(cStartX + i * cStepX, cStartY);
        }
        
        if (carteEspritItem) {
            carteEspritItem->setScale(scale);
            carteEspritItem->setPos(spinEspritX->value(), spinEspritY->value());
        }
        
        texteInfos->setScale(spinScaleText->value());
        texteInfos->setPos(spinTextX->value(), spinTextY->value());
        
        lblValues->setText(QString("Cards Start: (%1, %2)\nCard Step X: %3\nEsprit: (%4, %5)\nScale Cards: %6\nText: (%7, %8) Scale: %9")
                           .arg(cStartX).arg(cStartY).arg(cStepX)
                           .arg(spinEspritX->value()).arg(spinEspritY->value())
                           .arg(scale)
                           .arg(spinTextX->value()).arg(spinTextY->value()).arg(spinScaleText->value()));
    };
    
    QObject::connect(spinCardsStartX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinCardsStartY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinCardStepX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinEspritX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinEspritY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinScaleCards, &QDoubleSpinBox::valueChanged, updateLayout);
    QObject::connect(spinTextX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinTextY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinScaleText, &QDoubleSpinBox::valueChanged, updateLayout);
    
    QObject::connect(window, &QObject::destroyed, [modelePlateau]() {
        delete modelePlateau;
    });

    updateLayout();
    
    window->setCentralWidget(central);
    view->scale(0.5, 0.5);
    window->show();
}

void test_offsets_nouveaux_elements() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Nouveaux Elements (Jetons + Esprits)");
    window->resize(1400, 900);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinJetonsX = new QSpinBox(); spinJetonsX->setRange(-5000, 5000); spinJetonsX->setValue(-150);
    QSpinBox* spinJetonsY = new QSpinBox(); spinJetonsY->setRange(-5000, 5000); spinJetonsY->setValue(350);
    QSpinBox* spinJetonsStepY = new QSpinBox(); spinJetonsStepY->setRange(-1000, 1000); spinJetonsStepY->setValue(150);
    QDoubleSpinBox* spinJetonsScale = new QDoubleSpinBox(); spinJetonsScale->setRange(0.01, 2.0); spinJetonsScale->setSingleStep(0.01); spinJetonsScale->setValue(0.5);
    
    QSpinBox* spinEspritX = new QSpinBox(); spinEspritX->setRange(-5000, 5000); spinEspritX->setValue(2000);
    QSpinBox* spinEspritY = new QSpinBox(); spinEspritY->setRange(-5000, 5000); spinEspritY->setValue(-500);
    QSpinBox* spinEspritStepX = new QSpinBox(); spinEspritStepX->setRange(-1000, 3000); spinEspritStepX->setValue(500);
    QDoubleSpinBox* spinEspritScale = new QDoubleSpinBox(); spinEspritScale->setRange(0.01, 2.0); spinEspritScale->setSingleStep(0.01); spinEspritScale->setValue(0.7);

    formLayout->addRow("Jetons X:", spinJetonsX);
    formLayout->addRow("Jetons Y:", spinJetonsY);
    formLayout->addRow("Jetons Step Y:", spinJetonsStepY);
    formLayout->addRow("Jetons Scale:", spinJetonsScale);
    
    formLayout->addRow("Choix Esprit X:", spinEspritX);
    formLayout->addRow("Choix Esprit Y:", spinEspritY);
    formLayout->addRow("Choix Esprit Step X:", spinEspritStepX);
    formLayout->addRow("Choix Esprit Scale:", spinEspritScale);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);

    // Plateau
    Harmonies::PlateauPersonnel* modelePlateau = new Harmonies::PlateauPersonnel('A');
    Harmonies::Coordonnee cA{0, 0};
    modelePlateau->getCase(cA).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
    modelePlateau->getCase(cA).ajouterCube(Harmonies::Cube(Harmonies::TypeCube::ESPRIT));

    Harmonies::UI::VuePlateauPersonnel* vuePlateau = new Harmonies::UI::VuePlateauPersonnel(modelePlateau);
    scene->addItem(vuePlateau);

    // Jetons en main
    std::vector<Harmonies::UI::JetonItem*> jetonsMain;
    Harmonies::CouleurJeton couleurs[3] = {Harmonies::CouleurJeton::BLEU, Harmonies::CouleurJeton::ROUGE, Harmonies::CouleurJeton::JAUNE};
    for(int i=0; i<3; ++i) {
        auto* j = new Harmonies::UI::JetonItem(couleurs[i]);
        scene->addItem(j);
        jetonsMain.push_back(j);
    }

    // 2 Cartes Esprit (Choix initial)
    Harmonies::PiocheEsprit piocheE;
    std::vector<Harmonies::UI::CarteItem*> choixEsprits;
    static std::vector<std::unique_ptr<Harmonies::Carte>> memoireCartes;
    for(int i=0; i<2; ++i) {
        auto cE = piocheE.piocherEsprit();
        if (cE) {
            auto* item = new Harmonies::UI::CarteItem(cE.get());
            scene->addItem(item);
            choixEsprits.push_back(item);
            memoireCartes.push_back(std::move(cE));
        }
    }

    // 4 Cartes Animaux (Actives) pour référence
    Harmonies::PiocheAnimal piocheA;
    double cStartX = -165;
    double cStartY = -750;
    double cStepX = 450;
    double cScale = 0.7;
    for (int i = 0; i < 4; ++i) {
        auto c = piocheA.piocherAnimal();
        if (c) {
            auto* item = new Harmonies::UI::CarteItem(c.get());
            item->setScale(cScale);
            item->setPos(cStartX + i * cStepX, cStartY);
            scene->addItem(item);
            memoireCartes.push_back(std::move(c));
        }
    }
    
    auto updateLayout = [=]() {
        for(size_t i=0; i<jetonsMain.size(); ++i) {
            jetonsMain[i]->setScale(spinJetonsScale->value());
            jetonsMain[i]->setPos(spinJetonsX->value(), spinJetonsY->value() + i * spinJetonsStepY->value());
        }
        
        for(size_t i=0; i<choixEsprits.size(); ++i) {
            choixEsprits[i]->setScale(spinEspritScale->value());
            choixEsprits[i]->setPos(spinEspritX->value() + i * spinEspritStepX->value(), spinEspritY->value());
        }
        
        lblValues->setText(QString("Jetons -> X: %1, Y: %2, StepY: %3, Scale: %4\nEsprits -> X: %5, Y: %6, StepX: %7, Scale: %8")
                           .arg(spinJetonsX->value()).arg(spinJetonsY->value()).arg(spinJetonsStepY->value()).arg(spinJetonsScale->value())
                           .arg(spinEspritX->value()).arg(spinEspritY->value()).arg(spinEspritStepX->value()).arg(spinEspritScale->value()));
    };
    
    QObject::connect(spinJetonsX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinJetonsY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinJetonsStepY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinJetonsScale, &QDoubleSpinBox::valueChanged, updateLayout);
    
    QObject::connect(spinEspritX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinEspritY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinEspritStepX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinEspritScale, &QDoubleSpinBox::valueChanged, updateLayout);
    
    QObject::connect(window, &QObject::destroyed, [modelePlateau]() {
        delete modelePlateau;
    });

    updateLayout();
    
    window->setCentralWidget(central);
    view->scale(0.3, 0.3);
    window->show();
}

void test_partie_deux_joueurs() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Partie 2 Joueurs");
    window->resize(1200, 800);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    
    // Création de la partie (allouée dynamiquement pour survivre à la boucle si on l'attache au QMainWindow)
    Harmonies::Partie* partie = new Harmonies::Partie(2, {"Joueur 1", "Joueur 2"}, 'A', true);
    partie->demarrerPartie();
    
    // On simule quelques actions pour qu'ils aient des cartes
    partie->piocherCarteAnimalJoueurActif(1); // J1 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{0,0}, {1,0}, {0,1}});
    partie->terminerTour();
    
    partie->piocherCarteAnimalJoueurActif(1); // J2 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{0,0}, {1,0}, {0,1}});
    partie->terminerTour();

    partie->piocherCarteAnimalJoueurActif(1); // J1 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{2,0}, {-1,0}, {0,-1}});
    partie->terminerTour();

    partie->piocherCarteAnimalJoueurActif(1); // J2 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{2,0}, {-1,0}, {0,-1}});
    partie->terminerTour();

    partie->piocherCarteAnimalJoueurActif(1); // J1 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{2,1}, {1,2}, {-2,0}});
    partie->terminerTour();

    partie->piocherCarteAnimalJoueurActif(1); // J2 pioche
    partie->prendreEtPoserJetonsJoueurActif(0, {{2,1}, {1,2}, {-2,0}});
    partie->terminerTour();
    
    // Ajout des vues des joueurs
    Harmonies::Joueur* j1 = const_cast<Harmonies::Joueur*>(&partie->getJoueurs()[0]);
    Harmonies::Joueur* j2 = const_cast<Harmonies::Joueur*>(&partie->getJoueurs()[1]);
    
    Harmonies::UI::VueEspaceJoueur* vueJ1 = new Harmonies::UI::VueEspaceJoueur(j1);
    vueJ1->setPos(0, 0);
    scene->addItem(vueJ1);
    
    Harmonies::UI::VueEspaceJoueur* vueJ2 = new Harmonies::UI::VueEspaceJoueur(j2);
    // On décale le joueur 2 vers la droite
    vueJ2->setPos(2000, 0);
    scene->addItem(vueJ2);
    
    window->setCentralWidget(view);
    view->scale(0.3, 0.3); // Dézoom global pour voir les deux joueurs
    window->show();
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });
}

void test_plateau_central() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Plateau Central");
    window->resize(1200, 800);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    
    Harmonies::Partie* partie = new Harmonies::Partie(2, {"Joueur 1", "Joueur 2"}, 'A', false);
    
    Harmonies::UI::VuePlateauCentral* vuePC = new Harmonies::UI::VuePlateauCentral(&partie->getPlateauCentral());
    scene->addItem(vuePC);
    
    window->setCentralWidget(view);
    view->scale(0.5, 0.5);
    window->show();
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });
}

void test_plateau_central_rempli() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Plateau Central Rempli");
    window->resize(1200, 800);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    
    Harmonies::Partie* partie = new Harmonies::Partie(2, {"Joueur 1", "Joueur 2"}, 'A', false);
    
    // Remplir les emplacements depuis le sac
    partie->remplirEmplacements();
    
    Harmonies::UI::VuePlateauCentral* vuePC = new Harmonies::UI::VuePlateauCentral(&partie->getPlateauCentral());
    scene->addItem(vuePC);
    
    window->setCentralWidget(view);
    view->scale(0.5, 0.5);
    window->show();
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });
}

void test_offsets_cartes_plateau_central() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Offsets Cartes Plateau Central");
    window->resize(1200, 800);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinStartX = new QSpinBox(); spinStartX->setRange(-3000, 3000); spinStartX->setValue(1600); // À droite de l'image
    QSpinBox* spinStartY = new QSpinBox(); spinStartY->setRange(-3000, 3000); spinStartY->setValue(0);
    QSpinBox* spinStepX = new QSpinBox(); spinStepX->setRange(-1000, 3000); spinStepX->setValue(350); // Espacement horizontal
    QDoubleSpinBox* spinScale = new QDoubleSpinBox(); spinScale->setRange(0.01, 2.0); spinScale->setSingleStep(0.01); spinScale->setValue(0.3);
    
    formLayout->addRow("Start X:", spinStartX);
    formLayout->addRow("Start Y:", spinStartY);
    formLayout->addRow("Step X (Horizontal):", spinStepX);
    formLayout->addRow("Scale Cartes:", spinScale);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);

    // Plateau Central
    Harmonies::Partie* partie = new Harmonies::Partie(2, {"Joueur 1", "Joueur 2"}, 'A', false);
    partie->remplirEmplacements();
    Harmonies::UI::VuePlateauCentral* vuePC = new Harmonies::UI::VuePlateauCentral(&partie->getPlateauCentral());
    scene->addItem(vuePC);

    // 5 Cartes Animaux
    Harmonies::PiocheAnimal piocheA;
    std::vector<Harmonies::UI::CarteItem*> cartesItems;
    // On doit garder les pointeurs uniques en vie
    static std::vector<std::unique_ptr<Harmonies::Carte>> memoireCartes;
    
    for (int i = 0; i < 5; ++i) {
        auto c = piocheA.piocherAnimal();
        if (c) {
            auto* item = new Harmonies::UI::CarteItem(c.get());
            scene->addItem(item);
            cartesItems.push_back(item);
            memoireCartes.push_back(std::move(c));
        }
    }
    
    auto updateLayout = [=]() {
        double scale = spinScale->value();
        double startX = spinStartX->value();
        double startY = spinStartY->value();
        double stepX = spinStepX->value();
        
        for (size_t i = 0; i < cartesItems.size(); ++i) {
            cartesItems[i]->setScale(scale);
            // Alignement horizontal
            cartesItems[i]->setPos(startX + i * stepX, startY);
        }
        
        lblValues->setText(QString("Start X: %1\nStart Y: %2\nStep X: %3\nScale: %4")
                           .arg(startX).arg(startY).arg(stepX).arg(scale));
    };
    
    QObject::connect(spinStartX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinStartY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinStepX, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinScale, &QDoubleSpinBox::valueChanged, updateLayout);
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });

    updateLayout();
    
    window->setCentralWidget(central);
    view->scale(0.5, 0.5);
    window->show();
}

void test_offsets_vue_partie() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Offsets Vue Partie");
    window->resize(1200, 800);
    
    QWidget* central = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    
    QWidget* controlPanel = new QWidget();
    QFormLayout* formLayout = new QFormLayout(controlPanel);
    
    QSpinBox* spinOffsetY = new QSpinBox(); spinOffsetY->setRange(-5000, 5000); spinOffsetY->setValue(-1500); 
    QDoubleSpinBox* spinScale = new QDoubleSpinBox(); spinScale->setRange(0.01, 2.0); spinScale->setSingleStep(0.01); spinScale->setValue(0.4);
    
    formLayout->addRow("Plateau Central Y:", spinOffsetY);
    formLayout->addRow("Plateau Central Scale:", spinScale);
    
    QLabel* lblValues = new QLabel();
    formLayout->addRow(lblValues);
    
    mainLayout->addWidget(controlPanel, 1);
    
    ZoomableView* view = new ZoomableView();
    QGraphicsScene* scene = new QGraphicsScene(view);
    view->setScene(scene);
    mainLayout->addWidget(view, 4);

    // Partie à 3 joueurs pour bien voir le centrage
    Harmonies::Partie* partie = new Harmonies::Partie(3, {"Joueur 1", "Joueur 2", "Joueur 3"}, 'A', true);
    partie->remplirEmplacements();
    partie->remplirCartesVisibles();
    
    // On donne quelques cartes aux joueurs pour le test visuel
    Harmonies::PiocheAnimal piocheA;
    Harmonies::PiocheEsprit piocheE;
    for (size_t i = 0; i < partie->getJoueurs().size(); ++i) {
        Harmonies::Joueur& joueur = const_cast<Harmonies::Joueur&>(partie->getJoueurs()[i]);
        joueur.ajouterCarteAnimal(piocheA.piocherAnimal());
        joueur.ajouterCarteAnimal(piocheA.piocherAnimal());
        if (i % 2 == 0) { // On donne une carte esprit a certains
            joueur.setCarteEsprit(piocheE.piocherEsprit());
        }
    }
    
    Harmonies::UI::VuePartie* vuePartie = new Harmonies::UI::VuePartie(partie);
    scene->addItem(vuePartie);
    
    auto updateLayout = [=]() {
        double offsetY = spinOffsetY->value();
        double scale = spinScale->value();
        
        vuePartie->setPlateauCentralOffset(offsetY);
        vuePartie->setPlateauCentralScale(scale);
        
        lblValues->setText(QString("Plateau Central Y: %1\nScale: %2").arg(offsetY).arg(scale));
    };
    
    QObject::connect(spinOffsetY, &QSpinBox::valueChanged, updateLayout);
    QObject::connect(spinScale, &QDoubleSpinBox::valueChanged, updateLayout);
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });

    updateLayout();
    
    window->setCentralWidget(central);
    view->scale(0.15, 0.15); // Dézoom très lointain pour tout voir
    window->show();
}

void test_vue_table_de_jeu() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Harmonies - Test Texture de Table (Jeu Complet)");
    window->resize(1200, 800);
    
    // On utilise la VRAIE table de jeu (avec la texture background.jpg) au lieu de ZoomableView
    Harmonies::UI::VueTableDeJeu* table = new Harmonies::UI::VueTableDeJeu(window);
    
    // On crée une partie à 4 joueurs pour remplir la table
    Harmonies::Partie* partie = new Harmonies::Partie(4, {"Gabin", "Alice", "Bob", "test"}, 'A', true);
    partie->remplirEmplacements();
    partie->remplirCartesVisibles();
    
    // On donne des cartes à tous les joueurs pour que ce soit joli
    Harmonies::PiocheAnimal piocheA;
    Harmonies::PiocheEsprit piocheE;
    for (size_t i = 0; i < partie->getJoueurs().size(); ++i) {
        Harmonies::Joueur& joueur = const_cast<Harmonies::Joueur&>(partie->getJoueurs()[i]);
        joueur.ajouterCarteAnimal(piocheA.piocherAnimal());
        joueur.ajouterCarteAnimal(piocheA.piocherAnimal());
        if (i % 2 == 0) {
            joueur.setCarteEsprit(piocheE.piocherEsprit());
        }
    }
    
    Harmonies::UI::VuePartie* vuePartie = new Harmonies::UI::VuePartie(partie);
    table->getScene()->addItem(vuePartie);
    
    QObject::connect(window, &QObject::destroyed, [partie]() {
        delete partie;
    });

    QWidget* mainWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(mainWidget);
    
    QLabel* infoLabel = new QLabel();
    infoLabel->setStyleSheet("font-size: 16px; font-weight: bold; padding: 5px;");
    
    // Forcer le calcul du bounding rect avec une grande marge pour permettre de glisser loin
    QRectF itemsRect = table->getScene()->itemsBoundingRect();
    double margin = 4000.0; // Marge de 4000 pixels de chaque côté
    table->getScene()->setSceneRect(itemsRect.adjusted(-margin, -margin, margin, margin));
    
    QRectF rect = table->getScene()->sceneRect();
    
    infoLabel->setText(QString("Taille de la scène (avec marges de navigation) : Largeur = %1 px, Hauteur = %2 px")
                       .arg(rect.width()).arg(rect.height()));
    
    layout->addWidget(infoLabel);
    layout->addWidget(table);

    window->setCentralWidget(mainWidget);
    table->scale(0.15, 0.15); // Dezoom initial
    window->show();
}

void test_liaisons_controleur() {
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("Test Signaux/Controleur");
    window->resize(1000, 700);

    // Initialisation du modèle minimum
    Harmonies::Partie* partie = new Harmonies::Partie(1, {"Gabin"}, 'A', false);
    partie->demarrerPartie();

    // Initialisation de la vue et du contrôleur
    Harmonies::UI::VueTableDeJeu* table = new Harmonies::UI::VueTableDeJeu(window);
    Harmonies::UI::VuePartie* vuePartie = new Harmonies::UI::VuePartie(partie);
    table->getScene()->addItem(vuePartie);

    // Création du contrôleur
    Harmonies::UI::ControleurGraphique* controleur = new Harmonies::UI::ControleurGraphique(partie, vuePartie, window);

    // CONNEXIONS DE TEST : On connecte le signal à une Lambda pour vérifier sa bonne émission dans la console
    QObject::connect(vuePartie, &Harmonies::UI::VuePartie::casePlateauJoueurCliquee,
                     [](Harmonies::Joueur* joueur, Harmonies::Coordonnee coord) {
                         qDebug() << "[TEST SUCCESS] Signal reçu ! Joueur :"
                                  << QString::fromStdString(joueur->getNom())
                                  << "Coord :" << coord.x << coord.y;
                     });

    window->setCentralWidget(table);
    window->show();
}

void test_avec_hud_complet() {
    // 1. On crée et configure une partie simulée directement en code
    Harmonies::Partie* partie = new Harmonies::Partie(2, {"Gabin", "Alice"}, 'A', true);
    partie->demarrerPartie();

    // 2. On instancie la VRAIE FenetrePrincipale avec la partie simulée
    // C'est elle qui va assembler le plateau de jeu ET le HUD (panneau de contrôle)
    Harmonies::UI::FenetrePrincipale* fenetre = new Harmonies::UI::FenetrePrincipale(partie);

    // 3. On affiche la fenêtre
    fenetre->show();

    // Nettoyage de la mémoire à la fermeture
    QObject::connect(fenetre, &QObject::destroyed, [partie]() {
        delete partie;
    });
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    try{
    // test_plateau_virtuel();
     test_cartes();
    // test_offsets_cubes();
    // test_offsets_cubes_esprit();
    // test_offsets_espace_joueur();
    // test_partie_deux_joueurs();
    // test_plateau_central();
    // test_plateau_central_rempli();
    // test_offsets_cartes_plateau_central();
    // test_offsets_vue_partie();
    // test_vue_table_de_jeu();
    // test_liaisons_controleur();
    // test_offsets_nouveaux_elements();
    // test_avec_hud_complet();

    } catch (const HarmoniesException& e) {
        std::cout << e.getInfo() << "\n";
    }
    return app.exec();
}
