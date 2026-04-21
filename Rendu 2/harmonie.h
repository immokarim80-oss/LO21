#include <iostream>
#include <string>
enum Couleur{Bleu, Gris, Marron, Vert, Jaune, Rouge}; //si jamais on souhaite ajouter une couleur, c'est plus facile de la sorte
class Jeton{
private:
    Couleur couleur;
public:
    const Couleur getCouleur() const {return couleur};
    Jeton()=default;
    ~Jeton()=default;
    Jeton(Jeton& j)=delete;
    operator=(Jeton& j)=delete;
    };
/*class Partie{};
class Jeu{};
class Sac{};
class CarteAnimal{
private:
    string nomCarte;
    Habitat* motif;
    vector<int> valeur
public:

    };
class CarteEspritNature{};
class Cube {};
class Plateau{};//pas besoin de faire un héritage car il n'y a pas d'attributs en commun
class PlateauCentrale{};
class PlateauPersonnel{};
class Joueur{};
class Pioche{};
class PiocheEspritNature{};
class PiocheAnimal{};
class Emplacement{};
class Case{};
class Habitat{};
class Paysage{};
class Scoring{};