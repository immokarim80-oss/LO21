#include "Harmonies/Jeton.h"

namespace Harmonies {

std::ostream& operator<<(std::ostream& os, const CouleurJeton& c) {
    switch (c) {
    case CouleurJeton::BLEU:  os << "Bleu";     break;
    case CouleurJeton::VERT:  os << "Vert";     break;
    case CouleurJeton::ROUGE: os << "Rouge";    break;
    case CouleurJeton::JAUNE: os << "Jaune";    break;
    case CouleurJeton::MARRON:os << "Marron";   break;
    case CouleurJeton::GRIS:  os << "Gris";     break;
    default:                  os << "Inconnu";  break;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Jeton& j) {
    return os << j.getCouleur();
}

} // namespace Harmonies
