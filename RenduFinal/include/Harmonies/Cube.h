#ifndef HARMONIES_CUBE_HPP
#define HARMONIES_CUBE_HPP

#include "Enums.h"

namespace Harmonies {

class Cube {
private:
    TypeCube type;

public:
    explicit Cube(TypeCube t) : type(t) {}
    TypeCube getType() const { return type; }
    bool estAnimal() const { return type == TypeCube::ANIMAL; }
    bool estEsprit() const { return type == TypeCube::ESPRIT; }
};

} // namespace Harmonies

#endif // HARMONIES_CUBE_HPP
