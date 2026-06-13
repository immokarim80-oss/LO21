#ifndef HARMONIES_JOUEUR_HPP
#define HARMONIES_JOUEUR_HPP

#include <string>
#include <vector>
#include "PlateauPersonnel.h"
#include "Carte.h"
#include <memory>

namespace Harmonies {

class PlateauCentral;

class Joueur {
private:
    friend class Sauvegarde;
    std::string nom;
    int scoreTotal;
    PlateauPersonnel plateau;
    std::vector<std::unique_ptr<CarteAnimal>> cartesAnimalActives;
    std::vector<std::unique_ptr<CarteAnimal>> cartesAnimalDefaussees;
    std::unique_ptr<CarteEsprit> carteEsprit;
    std::vector<std::unique_ptr<CarteEsprit>> choixEspritsInitiaux;
    std::vector<Jeton> jetonsAPlacer;

public:
    explicit Joueur(const std::string& n, char face = 'A');

    const std::string& getNom() const { return nom; }
    int getScore() const { return scoreTotal; }
    void ajouterScore(int points) { scoreTotal += points; }
    
    const PlateauPersonnel& getPlateau() const { return plateau; }
    PlateauPersonnel& getPlateauModifiable() { return plateau; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesAnimalActives() const { return cartesAnimalActives; }
    const std::vector<std::unique_ptr<CarteAnimal>>& getCartesAnimalSauvegardees() const { return cartesAnimalDefaussees; }
    int getNbCubesAnimalPlaces() const;

    bool peutPrendreCarteAnimal() const;
    bool ajouterCarteAnimal(std::unique_ptr<CarteAnimal> carte);
    void defausserCarteAnimal(int index);
    const CarteEsprit* getCarteEsprit() const { return carteEsprit.get(); }
    CarteEsprit* getCarteEspritModifiable() { return carteEsprit.get(); }
    void setCarteEsprit(std::unique_ptr<CarteEsprit> carte);

    // Choix initial des cartes Esprit
    const std::vector<std::unique_ptr<CarteEsprit>>& getChoixEspritsInitiaux() const { return choixEspritsInitiaux; }
    void ajouterChoixEspritInitial(std::unique_ptr<CarteEsprit> carte) { choixEspritsInitiaux.push_back(std::move(carte)); }
    void choisirEspritInitial(size_t index);

    // Gestion des jetons à placer (tour en cours)
    const std::vector<Jeton>& getJetonsAPlacer() const { return jetonsAPlacer; }
    void setJetonsAPlacer(const std::vector<Jeton>& jetons) { jetonsAPlacer = jetons; }
    void retirerJetonAPlacer(const Jeton& jeton);
    void viderJetonsAPlacer() { jetonsAPlacer.clear(); }
    
};

std::ostream& operator<<(std::ostream& os, const Joueur& j);

} // namespace Harmonies

#endif // HARMONIES_JOUEUR_HPP
