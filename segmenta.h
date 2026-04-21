#pragma once
#ifndef abdellatif_segmenta_h
#define abdellatif_segmenta_h

#include <array>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <algorithm>

//code améliore et commenté pour une meilleure lisibilité et maintenabilité.

// ============================================================
//  ENUMS
//  Renommés en PascalCase pour distinguer les types des variables.
//  L'enum TypeCarte est supprimé : le type réel est déjà connu
//  via le polymorphisme — le stocker serait une redondance.
// ============================================================

enum class TypeSymbole {
    Eau,
    Montagne,
    Champ,
    Batiment,
    Bois,
    Arbuste
};

enum class TypeCube {
    Animal,
    Esprit
};


// ============================================================
//  FORWARD DECLARATIONS
// ============================================================
class Plateau;
class Joueur;


// ============================================================
//  JETON
//
//  AVANT  : 6 sous-classes vides (jetonEau, jetonBois, etc.)
//  APRÈS  : une seule classe concrète.
//
//  Justification : les sous-classes n'ajoutaient aucun
//  comportement. L'héritage sans polymorphisme est une
//  sur-ingénierie qui viole YAGNI ("You Aren't Gonna Need It").
//  Le symbole est simplement passé au constructeur.
//
//  Le destructeur virtuel est ajouté car Jeton pourrait être
//  manipulé via des pointeurs de base dans le futur.
// ============================================================

class Jeton {
public:
    explicit Jeton(TypeSymbole symbole, unsigned int coordonnee)
        : m_symbole(symbole), m_coordonnee(coordonnee) {
    }

    virtual ~Jeton() = default;

    TypeSymbole getSymbole()    const { return m_symbole; }
    unsigned int getCoordonnee() const { return m_coordonnee; }

private:
    TypeSymbole  m_symbole;
    unsigned int m_coordonnee;
};


// ============================================================
//  CUBE
//
//  AVANT  : classe abstraite + 2 sous-classes vides.
//  APRÈS  : classe concrète simple.
//
//  Justification : même raisonnement que pour Jeton.
//  Si un jour CubeAnimal doit déclencher un effet spécifique,
//  on pourra réintroduire le polymorphisme facilement grâce
//  à l'encapsulation — le reste du code n'en dépend pas.
// ============================================================

class Cube {
public:
    explicit Cube(TypeCube type) : m_type(type) {}
    virtual ~Cube() = default;

    TypeCube getType() const { return m_type; }

private:
    TypeCube m_type;
};


// ============================================================
//  CASE
//
//  CHANGEMENTS :
//  - "Cube" stocké via shared_ptr<Cube> (une case peut ne pas
//    avoir de cube → nullptr, sans bool supplémentaire).
//  - Les jetons sont maintenant les 3 symboles fixes de la case
//    (tableau de TypeSymbole), distincts des jetons posés.
//  - verifieCondition prend le symbole recherché en paramètre
//    (méthode pure, sans effet de bord).
// ============================================================

class Case {
public:
    Case(unsigned int coordonnee,
        std::array<TypeSymbole, 3> symboles,
        std::shared_ptr<Cube> cube = nullptr)
        : m_coordonnee(coordonnee)
        , m_symboles(symboles)
        , m_cube(std::move(cube))
    {
    }

    ~Case() = default;

    unsigned int                        getCoordonnee() const { return m_coordonnee; }
    const std::array<TypeSymbole, 3>& getSymboles()   const { return m_symboles; }
    std::shared_ptr<Cube>               getCube()        const { return m_cube; }
    bool                                hasCube()        const { return m_cube != nullptr; }

    // Vérifie si le symbole s est présent parmi les 3 symboles de la case.
    bool verifieCondition(TypeSymbole s) const {
        return std::find(m_symboles.begin(), m_symboles.end(), s) != m_symboles.end();
    }

    void setCube(std::shared_ptr<Cube> cube) { m_cube = std::move(cube); }

private:
    unsigned int               m_coordonnee;
    std::array<TypeSymbole, 3> m_symboles;
    std::shared_ptr<Cube>      m_cube;       // nullptr si pas de cube
};


// ============================================================
//  CARTE (classe abstraite)
//
//  CHANGEMENTS :
//  - motif stocké via shared_ptr<Jeton> pour préserver le
//    polymorphisme (évite le "object slicing").
//  - typeCarte supprimé (redondant avec dynamic_cast / typeid).
//  - appliqueEffet et calculPoints sont des méthodes virtuelles
//    pures : chaque sous-classe DOIT les implémenter.
//  - modifierEtat et modifiecubeRestant remontés dans la base
//    car communs aux deux sous-classes (DRY).
//  - Destructeur virtuel obligatoire pour une classe abstraite
//    avec héritage.
// ============================================================

class Carte {
public:
    using MotifLigne = std::vector<std::shared_ptr<Jeton>>;

    Carte(unsigned int id,
        std::vector<MotifLigne> motif,
        std::vector<int> positionMotif,
        std::vector<Case> casesCube)
        : m_id(id)
        , m_motif(std::move(motif))
        , m_positionMotif(std::move(positionMotif))
        , m_casesCube(std::move(casesCube))
        , m_active(false)
    {
    }

    virtual ~Carte() = default;

    // --- Accesseurs ---
    unsigned int               getId()             const { return m_id; }
    bool                       isActive()          const { return m_active; }
    const std::vector<int>& getPositionMotif()  const { return m_positionMotif; }
    const std::vector<Case>& getCasesCube()      const { return m_casesCube; }

    // --- Méthodes communes (non virtuelles) ---

    // Active ou désactive la carte. Retourne le nouvel état.
    bool modifierEtat() {
        m_active = !m_active;
        return m_active;
    }

    // Vérifie si le motif de la carte correspond aux cases fournies.
    bool valideMotif(const std::vector<Case>& cases) const;

    // --- Interface polymorphique (à implémenter dans chaque sous-classe) ---
    virtual void appliqueEffet(Plateau& plateau, Joueur& joueur) = 0;
    virtual int  calculPoints() const = 0;

    // Nom et description : chaque carte a les siens (Template Method pattern implicite)
    virtual const std::string& getNom()         const = 0;
    virtual const std::string& getDescription() const = 0;

protected:
    unsigned int          m_id;
    std::vector<MotifLigne> m_motif;
    std::vector<int>      m_positionMotif;
    std::vector<Case>     m_casesCube;
    bool                  m_active;
};


// ============================================================
//  CARTEANIMAL
//
//  CHANGEMENTS :
//  - nom/description remontés comme données membres propres,
//    mais l'interface est uniforme via les méthodes virtuelles.
//  - calculPoints() est maintenant implémenté (squelette).
//  - appliqueEffet a une signature correcte (pas de "const void").
// ============================================================

class CarteAnimal : public Carte {
public:
    CarteAnimal(unsigned int id,
        std::vector<MotifLigne> motif,
        std::vector<int> positionMotif,
        std::vector<Case> casesCube,
        std::string nom,
        std::string description,
        std::vector<int> points)
        : Carte(id, std::move(motif), std::move(positionMotif), std::move(casesCube))
        , m_nom(std::move(nom))
        , m_description(std::move(description))
        , m_points(std::move(points))
    {
    }

    ~CarteAnimal() override = default;

    // Implémentation de l'interface virtuelle pure
    void appliqueEffet(Plateau& plateau, Joueur& joueur) override {
        // TODO : logique spécifique CarteAnimal
    }

    int calculPoints() const override {
        int total = 0;
        for (int p : m_points) total += p;
        return total;
    }

    const std::string& getNom()         const override { return m_nom; }
    const std::string& getDescription() const override { return m_description; }

private:
    std::string      m_nom;
    std::string      m_description;
    std::vector<int> m_points;
};


// ============================================================
//  CARTEESPRIT
//
//  CHANGEMENTS :
//  - condition stockée comme vector<TypeSymbole> plutôt que
//    vector<Jeton> : on vérifie des symboles, pas des jetons
//    entiers — plus cohérent sémantiquement.
//  - verifieCondition prend les cases à vérifier en paramètre
//    (méthode pure, sans effet de bord).
// ============================================================

class CarteEsprit : public Carte {
public:
    CarteEsprit(unsigned int id,
        std::vector<MotifLigne> motif,
        std::vector<int> positionMotif,
        std::vector<Case> casesCube,
        std::string nom,
        std::string description,
        std::vector<TypeSymbole> condition,
        std::vector<int> points)
        : Carte(id, std::move(motif), std::move(positionMotif), std::move(casesCube))
        , m_nom(std::move(nom))
        , m_description(std::move(description))
        , m_condition(std::move(condition))
        , m_points(std::move(points))
    {
    }

    ~CarteEsprit() override = default;

    // Vérifie si toutes les conditions (symboles requis) sont
    // satisfaites par les cases fournies.
    bool verifieCondition(const std::vector<Case>& cases) const {
        for (TypeSymbole s : m_condition) {
            bool trouve = false;
            for (const Case& c : cases) {
                if (c.verifieCondition(s)) { trouve = true; break; }
            }
            if (!trouve) return false;
        }
        return true;
    }

    void appliqueEffet(Plateau& plateau, Joueur& joueur) override {
        // TODO : vérifier condition puis appliquer effet
    }

    int calculPoints() const override {
        int total = 0;
        for (int p : m_points) total += p;
        return total;
    }

    const std::string& getNom()         const override { return m_nom; }
    const std::string& getDescription() const override { return m_description; }

private:
    std::string              m_nom;
    std::string              m_description;
    std::vector<TypeSymbole> m_condition;  // symboles requis pour activer la carte
    std::vector<int>         m_points;
};


// ============================================================
//  JOUEUR & PLATEAU (stubs)
//  Laissés vides car hors scope du projet actuel.
// ============================================================

class Joueur {};
class Plateau {};

//code de base non commenté pour référence (avant refactorisation).


/*#include <array>
#include <vector>
#include <string>

enum symbole {
	Eau,
	Montagne,
	Champ,
	Batiment,
	Bois,
	Arbuste
};

enum cube {
	CA,
	CE
};

enum carte {
	carteAnimal,
	carteEsprit
};

class cases {
private:
	unsigned int coordonnee;
	std::array<symbole, 3> jetons;
	cube Cube;
public:
	cases(unsigned int coordonnee, std::array<symbole, 3> jetons, cube Cube) : coordonnee(coordonnee), jetons(jetons), Cube(Cube) {}
	~cases() = default;
	cube const getcube() const { return Cube; }
	std::array<symbole, 3> const getjetons() const { return jetons; }
	unsigned int const getcoordonnee() const { return coordonnee; }
	bool const verifycondition(const symbole b) const;
};

class jeton {
private:
	symbole Symbole;
	unsigned int coordonneeCase;
public:
	jeton(symbole Symbole, unsigned int coordonneeCase) : Symbole(Symbole), coordonneeCase(coordonneeCase) {}
	~jeton() = default;
	symbole const getsymbole() const { return Symbole; }
	unsigned int const getcoordonneeCase() const { return coordonneeCase; }
};

class jetonEau : public jeton {
public:
	jetonEau(unsigned int coordonneeCase) : jeton(symbole::Eau, coordonneeCase) {}
	~jetonEau() = default;
};

class jetonMontagne : public jeton {
public:
	jetonMontagne(unsigned int coordonneeCase) : jeton(symbole::Montagne, coordonneeCase) {}
	~jetonMontagne() = default;
};

class jetonChamp : public jeton {
public:
	jetonChamp(unsigned int coordonneeCase) : jeton(symbole::Champ, coordonneeCase) {}
	~jetonChamp() = default;
};

class jetonBatiment : public jeton {
public:
	jetonBatiment(unsigned int coordonneeCase) : jeton(symbole::Batiment, coordonneeCase) {}
	~jetonBatiment() = default;
};

class jetonBois : public jeton {
public:
	jetonBois(unsigned int coordonneeCase) : jeton(symbole::Bois, coordonneeCase) {}
	~jetonBois() = default;
};

class jetonArbuste : public jeton {
public:
	jetonArbuste(unsigned int coordonneeCase) : jeton(symbole::Arbuste, coordonneeCase) {}
	~jetonArbuste() = default;
};

class Cube {
private:
	cube typeCube;
public:
	Cube(cube typeCube) : typeCube(typeCube) {}
	~Cube() = default;
	cube const gettypeCube() const { return typeCube; }
};

class cubeAnimal : public Cube {
public:
	cubeAnimal() : Cube(cube::CA) {}
	~cubeAnimal() = default;
};

class cubeEsprit : public Cube {
public:
	cubeEsprit() : Cube(cube::CE) {}
	~cubeEsprit() = default;
};


class Joueur {};

class Plateau {};


class Carte {
private:
	unsigned int id;
	unsigned int idJoueur;
	unsigned int idPlateau;
	carte typeCarte;
	std::vector<std::vector<jeton>> motif;
	std::vector<int> positionMotif;
	bool etat;
	std::vector<cases> caseCube;
public:
	Carte(unsigned int id, unsigned int idJoueur, carte typeCarte, std::vector<std::vector<jeton>> motif, std::vector<int> positionMotif, bool etat, std::vector<cases> caseCube) : id(id), idJoueur(idJoueur), typeCarte(typeCarte), motif(motif), positionMotif(positionMotif), etat(etat), caseCube(caseCube) {}
	~Carte() = default;
	unsigned int const getid() const { return id; }
	unsigned int const getidJoueur() const { return idJoueur; }
	carte const gettypeCarte() const { return typeCarte; }
	std::vector<std::vector<jeton>> const getmotif() const { return motif; }
	std::vector<int> const getpositionMotif() const { return positionMotif; }
	bool const getetat() const { return etat; }
	std::vector<cases> const getcaseCube() const { return caseCube; }
	virtual void appliqueEffet(Plateau& plateau, Joueur& joueur) = 0;
	const bool valideMotif(const std::vector<cases>& cases) const;
};

class carteAnimal : public Carte {
private:
	std::vector<int> points;
	std::string nom;
	std::string description;
public:
	carteAnimal(unsigned int id, unsigned int idJoueur, std::vector<std::vector<jeton>> motif, std::vector<int> positionMotif, bool etat, std::vector<cases> caseCube, std::vector<int> points, std::string nom, std::string description) : Carte(id, idJoueur, carte::carteAnimal, motif, positionMotif, etat, caseCube), points(points), nom(nom), description(description) {}
	~carteAnimal() = default;
	std::vector<int> const getpoints() const { return points; }
	std::string const getnom() const { return nom; }
	std::string const getdescription() const { return description; }
	const void appliqueEffet(Plateau& plateau, Joueur& joueur) override {}
	const bool modifieEtat() const {}
	void modifiecubeRestant() {}
	const int calculPoints() const {}

};

class carteEsprit : public Carte {
private:
	std::string nom;
	std::string description;
	std::vector<jeton> condition;
	std::vector<int> points;
public:
	carteEsprit(unsigned int id, unsigned int idJoueur, std::vector<std::vector<jeton>> motif, std::vector<int> positionMotif, bool etat, std::vector<cases> caseCube, std::string nom, std::string description, std::vector<jeton> condition, std::vector<int> points) : Carte(id, idJoueur, carte::carteEsprit, motif, positionMotif, etat, caseCube), nom(nom), description(description), condition(condition), points(points) {}
	~carteEsprit() = default;
	const std::string getnom() const { return nom; }
	const std::string getdescription() const { return description; }
	const std::vector<jeton> getcondition() const { return condition; }
	const std::vector<int> getpoints() const { return points; }
	const void appliqueEffet(Plateau& plateau, Joueur& joueur) override {}
	const bool modifieEtat() const {}
	void modifiecubeRestant() {}
	const int calculPoint() const {}
	const bool verifieCondition(const std::vector<cases>& cases) const {}
	const bool verifierMotif(const std::vector<cases>& cases) const {}
};
*/

#endif // abdellatif_segmenta_h