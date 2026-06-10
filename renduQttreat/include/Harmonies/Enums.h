#ifndef HARMONIES_ENUMS_HPP
#define HARMONIES_ENUMS_HPP

#include <iostream>

namespace Harmonies {

enum class CouleurJeton {
    BLEU = 0,
    MARRON = 1,
    VERT = 2,
    GRIS = 3,
    ROUGE = 4,
    JAUNE = 5
};

enum class TypeCube {
    ANIMAL,
    ESPRIT
};

enum class RaisonFinPartie {
    NON_TERMINEE,
    PLUS_DE_JETONS,
    PLATEAU_REMPLI
};

inline const char* couleurToString(CouleurJeton c) {
    switch (c) {
        case CouleurJeton::GRIS:   return "gris (Pierre)";
        case CouleurJeton::ROUGE:  return "rouge (Bâtiment)";
        case CouleurJeton::MARRON: return "marron (Tronc)";
        case CouleurJeton::VERT:   return "vert (Feuillage)";
        case CouleurJeton::BLEU:   return "bleu (Eau)";
        case CouleurJeton::JAUNE:  return "jaune (Champ)";
        default:                   return "inconnu";
    }
}

inline char couleurToChar(CouleurJeton c) {
    switch (c) {
        case CouleurJeton::GRIS:   return 'G';
        case CouleurJeton::ROUGE:  return 'R';
        case CouleurJeton::MARRON: return 'M';
        case CouleurJeton::VERT:   return 'V';
        case CouleurJeton::BLEU:   return 'B';
        case CouleurJeton::JAUNE:  return 'J';
        default:                   return '?';
    }
}

inline std::ostream& operator<<(std::ostream& os, const CouleurJeton& c) {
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

} // namespace Harmonies

#endif // HARMONIES_ENUMS_HPP
