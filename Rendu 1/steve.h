#include <iostream>
#include <string>
using namespace std;


enum class TypeCube {ANIMAL,ESPRIT};

class Cube {
    private:
        TypeCube typeCube;

    public:
        explicit Cube(TypeCube t);
        ~Cube() = default;
        TypeCube getTypeCube() const{ return typeCube;};
        bool estAnimal() const;
        bool estEsprit() const;
};


/*



#include <vector>
#include <string>
#include "carte.h"

using namespace std;

class Pioche {
    public:
        virtual ~Pioche() = default;
        bool estVide() const {return carte.empty();};
        unsigned int getNbCarte() const {return carte.size();}  ;
        virtual  Carte piocher();

    protected:
        Pioche() = default;
        vector<Carte> cartes;
};





class PiocheAnimal : public Pioche {
    public:
        PiocheAnimal(const PiocheAnimal&) = delete;
        PiocheAnimal& operator=(const PiocheAnimal&) = delete;
        Carte piocher();
        static PiocheAnimal& getInstance();


    private:
        PiocheAnimal();
        static PiocheAnimal instance;
};







class PiocheEsprit : public Pioche {
    public:
        static PiocheEsprit& getInstance();
        PiocheEsprit(const PiocheEsprit&) = delete;
        PiocheEsprit& operator=(const PiocheEsprit&) = delete;
        const Carte& piocher();

    private:
        PiocheEsprit();
        static PiocheEsprit instance;

};

#endif



*/