#include "Harmonies/ui/MenuConfiguration.h"
#include <QFormLayout>
#include <QMessageBox>

namespace Harmonies {
namespace UI {

MenuConfiguration::MenuConfiguration(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Configuration de la partie Harmonies");
    resize(400, 300);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    spinNbJoueurs = new QSpinBox();
    spinNbJoueurs->setRange(1, 4);
    spinNbJoueurs->setValue(2);
    formLayout->addRow("Nombre de joueurs :", spinNbJoueurs);

    layoutNoms = new QVBoxLayout();
    mettreAJourChampsNoms(2);
    formLayout->addRow("Noms :", layoutNoms);

    comboFace = new QComboBox();
    comboFace->addItem("Face A (Classique)", 'A');
    comboFace->addItem("Face B (Alternative)", 'B');
    formLayout->addRow("Plateau :", comboFace);

    checkEsprit = new QCheckBox("Activer les cartes Esprit");
    formLayout->addRow("", checkEsprit);

    mainLayout->addLayout(formLayout);

    btnLancer = new QPushButton("Lancer la Partie !");
    
    // Rendre le design plus "web" (Aesthetics)
    btnLancer->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 10px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");
    
    mainLayout->addWidget(btnLancer);

    connect(spinNbJoueurs, QOverload<int>::of(&QSpinBox::valueChanged), this, &MenuConfiguration::onNbJoueursChanged);
    connect(btnLancer, &QPushButton::clicked, this, &MenuConfiguration::onLancerPartie);
}

void MenuConfiguration::mettreAJourChampsNoms(int nb) {
    // Vider les anciens
    for (auto* edit : editNoms) {
        layoutNoms->removeWidget(edit);
        delete edit;
    }
    editNoms.clear();

    // Créer les nouveaux
    for (int i = 0; i < nb; ++i) {
        QLineEdit* edit = new QLineEdit();
        edit->setPlaceholderText(QString("Joueur %1").arg(i + 1));
        layoutNoms->addWidget(edit);
        editNoms.push_back(edit);
    }
}

void MenuConfiguration::onNbJoueursChanged(int val) {
    mettreAJourChampsNoms(val);
}

void MenuConfiguration::onLancerPartie() {
    // Validation
    for (auto* edit : editNoms) {
        if (edit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les noms de joueurs.");
            return;
        }
    }
    accept(); // Ferme le dialogue avec QDialog::Accepted
}

int MenuConfiguration::getNbJoueurs() const {
    return spinNbJoueurs->value();
}

std::vector<std::string> MenuConfiguration::getNomsJoueurs() const {
    std::vector<std::string> noms;
    for (auto* edit : editNoms) {
        noms.push_back(edit->text().trimmed().toStdString());
    }
    return noms;
}

char MenuConfiguration::getFacePlateau() const {
    return comboFace->currentData().toChar().toLatin1();
}

bool MenuConfiguration::getCartesEsprit() const {
    return checkEsprit->isChecked();
}

void MenuConfiguration::setValeursInitiales(int nbJoueurs, const std::vector<std::string>& noms, char facePlateau, bool cartesEsprit) {
    spinNbJoueurs->setValue(nbJoueurs);
    for (size_t i = 0; i < noms.size() && i < editNoms.size(); ++i) {
        editNoms[i]->setText(QString::fromStdString(noms[i]));
    }
    comboFace->setCurrentIndex((facePlateau == 'B' || facePlateau == 'b') ? 1 : 0);
    checkEsprit->setChecked(cartesEsprit);
}

}
}
