#pragma once
#include <QDialog>
#include <QSpinBox>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <vector>
#include <string>

namespace Harmonies {
namespace UI {

class MenuConfiguration : public QDialog {
    Q_OBJECT
public:
    explicit MenuConfiguration(QWidget* parent = nullptr);

    int getNbJoueurs() const;
    std::vector<std::string> getNomsJoueurs() const;
    char getFacePlateau() const;
    bool getCartesEsprit() const;

    void setValeursInitiales(int nbJoueurs, const std::vector<std::string>& noms, char facePlateau, bool cartesEsprit);

private slots:
    void onNbJoueursChanged(int val);
    void onLancerPartie();

private:
    QSpinBox* spinNbJoueurs;
    std::vector<QLineEdit*> editNoms;
    QVBoxLayout* layoutNoms;
    QComboBox* comboFace;
    QCheckBox* checkEsprit;
    QPushButton* btnLancer;

    void mettreAJourChampsNoms(int nb);
};

}
}
