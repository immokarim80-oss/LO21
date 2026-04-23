#include <iostream>
#include <string>
#include <cstring>

enum Couleur{Bleu, Gris, Marron, Vert, Jaune, Rouge}; //si jamais on souhaite ajouter une couleur, c'est plus facile de la sorte

class Jeton{
private:
    Couleur couleur;
public:
    const Couleur getCouleur() const {return couleur};

    Jeton(Couleur c): couleur(c){}
    ~Jeton()=default;
    Jeton(const Jeton& j)=delete;
    Jeton& operator=(const Jeton& j)=delete;
    };

namespace Karim {

class SetException{
private:
    char info[256];
public:
    SetException(const char* str){std::strcpy(info,str);}
    const char* getInfo() const {return info;}
};

class Emplacement{
private:
    Jeton* jeton1; //car on ne peut pas utiliser de réferences sur des attributs privés, pas const car les jetons de l'emplacement peuvent changer
    Jeton* jeton2;
    Jeton* jeton3;
public:
    //les accesseurs
    Jeton& getJeton1() const {return *jeton1;}
    Jeton& getJeton2() const {return *jeton2;}
    Jeton& getJeton3() const {return *jeton3;}

    Emplacement(const Jeton& j1,const Jeton& j2, const Jeton& j3): jeton1(&j1),jeton2(&j2),jeton3(&j3){}
    // arguments const on ne change pas les valeurs des jetons lors de la construction
    ~Emplacement()=default;
    Emplacement& operator=(const Emplacement& e)=default;
    Emplacement(const Emplacement& e)=default;

    //les méthodes spécifiques
    void piocherJeton();
    bool estVide() const {return }
    };

std::ostream& operator<<(std::ostream& f, const Emplacement& e); //pour afficher UN emplacement de 3 jetons.

class PlateauCentrale{ //singleton, composition avec emplacement.
private:
    Emplacement* e1=nullptr; //on utilise des pointeurs sur l'emplacement car sa valeur peut changer.
    Emplacement* e2=nullptr;
    Emplacement* e3=nullptr;
    Emplacement* e4=nullptr; //e4,e5 resteront égaux à nullptr si le nombre de joueur est de 1.
    Emplacement* e5=nullptr;

    static PlateauCentrale* instance;
    PlateauCentrale(const Emplacement& ea, const Emplacement& eb, const Emplacement& ec, const Emplacement& ed, const Emplacement& ee, const Emplacement& ef ): e1(ea),e2(eb),e3(ec),e4(ed),e5(ee),e6(ef){}
    ~PlateauCentrale(); // gère le cycle de vie de Emplacement.
    PlateauCentrale(const PlateauCentrale& pc)=delete;
    PlateauCentrale& operator=(const PlateauCentrale& pc)=delete;
public:

    static PlateauCentrale& getInstance();
    static void libereInstance();
    void piocherEmplacementJoueur();
    void défausser(); // pour le mode solo
};

std::ostream& operator<<(std::ostream& f, const PlateauCentrale& pc); //pour afficher LES emplacementS de 3 jetons.

class PlateauPersonnel{ //composition avec cases
    const size_t nbCases; //23 pour face A et 25 pour face B
    Joueur joueur;
    const Case** cases=nullptr;


public:
    PlateauPersonnel(const size_t nb, const Joueur& j): nbCases(nb, joueur(j)){}//le constructeur doit aussi créer un tableau de cases alloué dynamiquement?
    const size_t getNbCases() const {return nbCases;}
    };

class ConditionScoring{//Une carte Esprit de la Nature peut avoir de 1 à 3 ConditionScoring
    Motif motif;
    size_t pointsGagnes;
    string description; //pour aider les joueurs à choisir leurs cartes esprit de la nature

public:
    ConditionScoring(Motif m, size_t pg, string desc): motif(m), pointsGagnes(pg), description(desc){}
    ~ConditionScoring()=default;
    ConditionScoring& operator=(const ConditionScoring& cs)=delete;
    ConditionScoring(const ConditionScoring& cs)=delete;
    //méthodes
    size_t CalculOccurence(const Motif m, const PlateauPersonnel& pp, Joueur)

};
//PLATEAU DU TD4
class Plateau{
private:
    const Carte** cartes=nullptr;
    size_t nb=0;
    size_t nbMax=0;
public:
    Plateau()=default;
    ~Plateau(){delete[] cartes;}
    Plateau(const Plateau& p);
    Plateau& operator=(const Plateau& p);

    size_t getNbCartes() const {return nb;}

    void ajouter(const Carte& c);
    void retirer(const Carte& c);
    void print(std::ostream& f = std::cout) const;
};
std::ostream& operator<<(std::ostream& f, const Plateau& p);
}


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
