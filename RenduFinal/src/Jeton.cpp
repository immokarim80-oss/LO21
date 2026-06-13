#include "Harmonies/Jeton.h"

namespace Harmonies {

std::ostream& operator<<(std::ostream& os, const Jeton& j) {
    return os << j.getCouleur();
}

} // namespace Harmonies
