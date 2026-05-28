
  #include "Harmonies/Case.h"
  #include "Harmonies/Cube.h"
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
      ResultatValidation res = validerPlacement(j.getCouleur());
      if (!res.valide) {
          std::cout << "[REFUS] " << res.raison << "\n";
          return false;
      }
      jetons.push_back(j);
      return true;
  }

  bool Case::ajouterCube(Cube* c) {
      ResultatValidation res = validerPoseCubeAnimal();
      if (!res.valide) {
          std::cout << "[REFUS] " << res.raison << "\n";
          return false;
      }
      cube = c;
      return true;
  }

  bool Case::peutEmpiler(const Jeton& j) const {
      return validerPlacement(j.getCouleur()).valide;
  }

  CouleurJeton Case::getCouleurSommet() const {
      if (jetons.empty()) return CouleurJeton::GRIS;
      return jetons.back().getCouleur();
  }

  //  VALIDATION PRINCIPALE

  ResultatValidation Case::validerPlacement(CouleurJeton couleur) const {

      if (cube != nullptr)
          return ResultatValidation::ko(
              "Impossible : un cube Animal est deja present sur cette case. "
              "On ne peut pas poser de jeton par-dessus ou en dessous d'un cube."
          );

      if (hauteur() >= 3)
          return ResultatValidation::ko(
              "Impossible : la pile est deja a sa hauteur maximale (3 jetons). "
              "Aucun empilement supplementaire n'est autorise."
          );

      if (estVide())
          return ResultatValidation::ok();

      switch (couleur) {
          case CouleurJeton::VERT:   return validerEmpilementArbre();
          case CouleurJeton::GRIS:   return validerEmpilementMontagne();
          case CouleurJeton::ROUGE:  return validerEmpilementBatiment();
          case CouleurJeton::MARRON: return validerBaseArbre();
          case CouleurJeton::BLEU:
          case CouleurJeton::JAUNE:
              return ResultatValidation::ko(
                  "Impossible : un jeton " + nomCouleur(couleur) +
                  " ne peut jamais etre pose sur une case deja occupee. "
                  "L'Eau et les Champs sont des terrains plats (hauteur 1 maximum)."
              );
      }

      return ResultatValidation::ko("Couleur inconnue.");
  }

  //  VALIDATION CUBE ANIMAL

  ResultatValidation Case::validerPoseCubeAnimal() const {
      if (estVide())
          return ResultatValidation::ko(
              "Impossible : un cube Animal ne peut pas etre pose sur une case vide. "
              "Il faut d'abord y placer au moins un jeton."
          );
      if (cube != nullptr)
          return ResultatValidation::ko(
              "Impossible : un cube Animal est deja present sur cette case. "
              "Une case ne peut contenir qu'un seul cube."
          );
      return ResultatValidation::ok();
  }

  //  SOUS-VALIDATEURS PRIVES
  //

  // ARBRE (VERT) :
  //   Taille 2 → VERT sur [MARRON]
  //   Taille 3 → VERT sur [MARRON, MARRON]
  ResultatValidation Case::validerEmpilementArbre() const {

      if (hauteur() == 1) {
          if (jetons[0].getCouleur() == CouleurJeton::MARRON)
              return ResultatValidation::ok();
          return ResultatValidation::ko(
              "Impossible : un jeton Vert (Arbre taille 2) ne peut etre pose "
              "que sur un jeton Marron. Jeton en place : "
              + nomCouleur(jetons[0].getCouleur()) + "."
          );
      }

      if (hauteur() == 2) {
          if (jetons[0].getCouleur() == CouleurJeton::MARRON &&
              jetons[1].getCouleur() == CouleurJeton::MARRON)
              return ResultatValidation::ok();
          return ResultatValidation::ko(
              "Impossible : un jeton Vert (Arbre taille 3) necessite "
              "exactement 2 jetons Marron en dessous. "
              "Pile actuelle : [" + nomCouleur(jetons[0].getCouleur()) +
              ", " + nomCouleur(jetons[1].getCouleur()) + "]."
          );
      }

      return ResultatValidation::ko(
          "Impossible : la pile est trop haute pour ajouter un Arbre."
      );
  }

  // MONTAGNE (GRIS) :
  //   Taille 2 → GRIS sur [GRIS]
  //   Taille 3 → GRIS sur [GRIS, GRIS]
  ResultatValidation Case::validerEmpilementMontagne() const {

      if (hauteur() == 1) {
          if (jetons[0].getCouleur() == CouleurJeton::GRIS)
              return ResultatValidation::ok();
          return ResultatValidation::ko(
              "Impossible : un jeton Gris (Montagne) ne peut etre empile "
              "que sur un autre jeton Gris. Jeton en place : "
              + nomCouleur(jetons[0].getCouleur()) + "."
          );
      }

      if (hauteur() == 2) {
          if (jetons[0].getCouleur() == CouleurJeton::GRIS &&
              jetons[1].getCouleur() == CouleurJeton::GRIS)
              return ResultatValidation::ok();
          return ResultatValidation::ko(
              "Impossible : une Montagne de taille 3 necessite "
              "exactement 2 jetons Gris en dessous. "
              "Pile actuelle : [" + nomCouleur(jetons[0].getCouleur()) +
              ", " + nomCouleur(jetons[1].getCouleur()) + "]."
          );
      }

      return ResultatValidation::ko(
          "Impossible : la pile est trop haute pour ajouter une Montagne."
      );
  }

  // BATIMENT (ROUGE) :
  //   ROUGE sur exactement 1 jeton MARRON, GRIS ou ROUGE
  ResultatValidation Case::validerEmpilementBatiment() const {

      if (hauteur() != 1)
          return ResultatValidation::ko(
              "Impossible : un jeton Rouge (Batiment) ne peut etre pose "
              "que sur exactement 1 jeton (Marron, Gris ou Rouge). "
              "Hauteur actuelle : " + std::to_string(hauteur()) + "."
          );

      CouleurJeton dessous = jetons[0].getCouleur();
      if (dessous == CouleurJeton::MARRON ||
          dessous == CouleurJeton::GRIS   ||
          dessous == CouleurJeton::ROUGE)
          return ResultatValidation::ok();

      return ResultatValidation::ko(
          "Impossible : un jeton Rouge (Batiment) ne peut pas etre pose "
          "sur un jeton " + nomCouleur(dessous) + ". "
          "Seuls Marron, Gris et Rouge sont autorises en dessous."
      );
  }

  // BASE D'ARBRE (MARRON sur MARRON) :
  //   Seul cas où MARRON est empilable : sur 1 seul MARRON
  ResultatValidation Case::validerBaseArbre() const {

      if (hauteur() == 1 && jetons[0].getCouleur() == CouleurJeton::MARRON)
          return ResultatValidation::ok();

      return ResultatValidation::ko(
          "Impossible : un jeton Marron ne peut etre pose que sur un unique "
          "jeton Marron (base d'un Arbre de taille 3). "
          "Jeton en place : " + nomCouleur(jetons[0].getCouleur()) + "."
      );
  }

  } // namespace Harmonies
