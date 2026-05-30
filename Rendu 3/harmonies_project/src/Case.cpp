
  #include "Harmonies/Case.h"
  #include "Harmonies/Cube.h"
  #include "Harmonies/HarmoniesException.h"
  #include <sstream>
  #include <iostream>

  namespace Harmonies {

  static std::string nomCouleur(CouleurJeton c) {
      std::ostringstream oss;
      oss << c;
      return oss.str();
  }

  //  ACTIONS PUBLIQUES

  bool Case::ajouterJeton(const Jeton& j) {
      try {
          validerPlacement(j.getCouleur());
          jetons.push_back(j);
          return true;
      } catch (const HarmoniesException& e) {
          std::cout << "[REFUS] " << e.getInfo() << "\n";
          return false;
      }
  }

  Jeton Case::retirerDernierJeton() {
      if (jetons.empty()) {
          throw HarmoniesException("Impossible de retirer un jeton : la case est vide.");
      }
      Jeton j = jetons.back();
      jetons.pop_back();
      return j;
  }

  bool Case::ajouterCube(Cube c) {
      try {
          validerPoseCubeAnimal();
          occupant = c;
          return true;
      } catch (const HarmoniesException& e) {
          std::cout << "[REFUS] " << e.getInfo() << "\n";
          return false;
      }
  }

  bool Case::peutEmpiler(const Jeton& j) const {
      try {
          validerPlacement(j.getCouleur());
          return true;
      } catch (const HarmoniesException&) {
          return false;
      }
  }

  //  VALIDATION PRINCIPALE

  void Case::validerPlacement(CouleurJeton couleur) const {

      if (occupant.has_value())
          throw HarmoniesException(
              "Impossible : un cube Animal est deja present sur cette case. "
              "On ne peut pas poser de jeton par-dessus ou en dessous d'un cube."
          );

      if (hauteur() >= 3)
          throw HarmoniesException(
              "Impossible : la pile est deja a sa hauteur maximale (3 jetons). "
              "Aucun empilement supplementaire n'est autorise."
          );

      if (estVide())
          return;

      switch (couleur) {
          case CouleurJeton::VERT:   return validerEmpilementArbre(couleur);
          case CouleurJeton::GRIS:   return validerEmpilementMontagne(couleur);
          case CouleurJeton::ROUGE:  return validerEmpilementBatiment(couleur);
          case CouleurJeton::MARRON: return validerBaseArbre(couleur);
          case CouleurJeton::BLEU:
          case CouleurJeton::JAUNE:
              throw HarmoniesException(
                  "Impossible : un jeton " + nomCouleur(couleur) +
                  " ne peut jamais etre pose sur une case deja occupee. "
                  "L'Eau et les Champs sont des terrains plats (hauteur 1 maximum)."
              );
      }

      throw HarmoniesException("Couleur inconnue.");
  }

  //  VALIDATION CUBE ANIMAL

  void Case::validerPoseCubeAnimal() const {
      if (estVide())
          throw HarmoniesException(
              "Impossible : un cube Animal ne peut pas etre pose sur une case vide. "
              "Il faut d'abord y placer au moins un jeton."
          );
      if (occupant.has_value()) // équivalent à !=nullptr (Cube est std::optional<Cube>)
          throw HarmoniesException(
              "Impossible : un cube Animal est deja present sur cette case. "
              "Une case ne peut contenir qu'un seul cube."
          );
  }

  //  SOUS-VALIDATEURS PRIVES
  //

  // ARBRE (VERT) :
  //   Taille 2 → VERT sur [MARRON]
  //   Taille 3 → VERT sur [MARRON, MARRON]
  void Case::validerEmpilementArbre(CouleurJeton c) const {
      if (hauteur() == 1) {
          if (jetons[0].getCouleur() == CouleurJeton::MARRON)
              return;
          throw HarmoniesException(
              "Impossible : un jeton Vert (Arbre taille 2) ne peut etre pose "
              "que sur un jeton Marron. Jeton en place : "
              + nomCouleur(jetons[0].getCouleur()) + "."
          );
      }

      if (hauteur() == 2) {
          if (jetons[0].getCouleur() == CouleurJeton::MARRON &&
              jetons[1].getCouleur() == CouleurJeton::MARRON)
              return;
          throw HarmoniesException(
              "Impossible : un jeton Vert (Arbre taille 3) necessite "
              "exactement 2 jetons Marron en dessous. "
              "Pile actuelle : [" + nomCouleur(jetons[0].getCouleur()) +
              ", " + nomCouleur(jetons[1].getCouleur()) + "]."
          );
      }

      throw HarmoniesException(
          "Impossible : la pile est trop haute pour ajouter un Arbre."
      );
  }

  // MONTAGNE (GRIS) :
  //   Taille 2 → GRIS sur [GRIS]
  //   Taille 3 → GRIS sur [GRIS, GRIS]
  void Case::validerEmpilementMontagne(CouleurJeton c) const {
      if (hauteur() == 1) {
          if (jetons[0].getCouleur() == CouleurJeton::GRIS)
              return;
          throw HarmoniesException(
              "Impossible : un jeton Gris (Montagne) ne peut etre empile "
              "que sur un autre jeton Gris. Jeton en place : "
              + nomCouleur(jetons[0].getCouleur()) + "."
          );
      }

      if (hauteur() == 2) {
          if (jetons[0].getCouleur() == CouleurJeton::GRIS &&
              jetons[1].getCouleur() == CouleurJeton::GRIS)
              return;
          throw HarmoniesException(
              "Impossible : une Montagne de taille 3 necessite "
              "exactement 2 jetons Gris en dessous. "
              "Pile actuelle : [" + nomCouleur(jetons[0].getCouleur()) +
              ", " + nomCouleur(jetons[1].getCouleur()) + "]."
          );
      }

      throw HarmoniesException(
          "Impossible : la pile est trop haute pour ajouter une Montagne."
      );
  }

  // BATIMENT (ROUGE) :
  //   ROUGE sur exactement 1 jeton MARRON, GRIS ou ROUGE
  void Case::validerEmpilementBatiment(CouleurJeton c) const {
      if (hauteur() != 1)
          throw HarmoniesException(
              "Impossible : un jeton Rouge (Batiment) ne peut etre pose "
              "que sur exactement 1 jeton (Marron, Gris ou Rouge). "
              "Hauteur actuelle : " + std::to_string(hauteur()) + "."
          );

      CouleurJeton dessous = jetons[0].getCouleur();
      if (dessous == CouleurJeton::MARRON ||
          dessous == CouleurJeton::GRIS   ||
          dessous == CouleurJeton::ROUGE)
          return;

      throw HarmoniesException(
          "Impossible : un jeton Rouge (Batiment) ne peut pas etre pose "
          "sur un jeton " + nomCouleur(dessous) + ". "
          "Seuls Marron, Gris et Rouge sont autorises en dessous."
      );
  }

  // BASE D'ARBRE (MARRON sur MARRON) :
  //   Seul cas où MARRON est empilable : sur 1 seul MARRON
  void Case::validerBaseArbre(CouleurJeton c) const {
      if (hauteur() == 1 && jetons[0].getCouleur() == CouleurJeton::MARRON)
          return;

      throw HarmoniesException(
          "Impossible : un jeton Marron ne peut etre pose que sur un unique "
          "jeton Marron (base d'un Arbre de taille 3). "
          "Jeton en place : " + nomCouleur(jetons[0].getCouleur()) + "."
      );
  }

  } // namespace Harmonies
