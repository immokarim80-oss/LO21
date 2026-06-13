#include "Harmonies/Joueur.h"
#include "Harmonies/PlateauCentral.h"

namespace Harmonies {

Joueur::Joueur(const std::string& n, char face) 
    : nom(n), scoreTotal(0), plateau(face), carteEsprit(nullptr) 
{}

bool Joueur::peutPrendreCarteAnimal() const {
    if (carteEsprit != nullptr) {
        return cartesAnimalActives.size() < 3u;
    } else {
        return cartesAnimalActives.size() < 4u;
    }
}

bool Joueur::ajouterCarteAnimal(std::unique_ptr<CarteAnimal> carte) {
    if (peutPrendreCarteAnimal()) {
        cartesAnimalActives.push_back(std::move(carte));
        return true;
    }
    return false;
}

void Joueur::defausserCarteAnimal(int index) {
    if (index >= 0 && index < static_cast<int>(cartesAnimalActives.size())) {
        cartesAnimalDefaussees.push_back(std::move(cartesAnimalActives[index]));
        cartesAnimalActives.erase(cartesAnimalActives.begin() + index);
    }
}

void Joueur::setCarteEsprit(std::unique_ptr<CarteEsprit> carte) {
    carteEsprit = std::move(carte);
}

int Joueur::getNbCubesAnimalPlaces() const {
    int cubes = 0;
    for (const auto& carte : cartesAnimalActives) {
        cubes += carte->getCubesPlaces();
    }
    for (const auto& carte : cartesAnimalDefaussees) {
        cubes += carte->getCubesPlaces();
    }
    return cubes;
}

void Joueur::choisirEspritInitial(size_t index) {
    if (index < choixEspritsInitiaux.size()) {
        carteEsprit = std::move(choixEspritsInitiaux[index]);
    }
    // Les autres cartes sont automatiquement détruites lorsque le vecteur est vidé
    choixEspritsInitiaux.clear();
}

void Joueur::retirerJetonAPlacer(const Jeton& jeton) {
    for (auto it = jetonsAPlacer.begin(); it != jetonsAPlacer.end(); ++it) {
        if (*it == jeton) {
            jetonsAPlacer.erase(it);
            return;
        }
    }
}

std::ostream& operator<<(std::ostream& os, const Joueur& j) {
    os << "=== JOUEUR : " << j.getNom() << " ===\n";
    // os << "Score: " << j.getScore() << "\n";
    os << "Plateau Personnel:\n" << j.getPlateau() << "\n";
    if (!j.getCartesAnimalActives().empty()) {
        os << "Cartes Animal Actives:\n";
        for (const auto& c : j.getCartesAnimalActives()) {
            os << *c << "\n";
        }
    }
    if (!j.getCartesAnimalSauvegardees().empty()) {
        os << "Cartes Animal Sauvegardees (Completees):\n";
        for (const auto& c : j.getCartesAnimalSauvegardees()) {
            os << *c << "\n";
        }
    }
    if (j.getCarteEsprit() != nullptr) {
        os << "Carte Esprit:\n" << *(j.getCarteEsprit()) << "\n";
    }
    return os;
}

} // namespace Harmonies
