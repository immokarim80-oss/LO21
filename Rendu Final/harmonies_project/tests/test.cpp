#include <iostream>
#include <cassert>
#include "Harmonies/Partie.h"
#include "Harmonies/PlateauPersonnel.h"
#include "Harmonies/Jeton.h"
#include "Harmonies/Enums.h"
#include "Harmonies/HarmoniesException.h"
#include "Harmonies/PlateauCentral.h"
#include "Harmonies/Sac.h"
using namespace Harmonies;

void testCartesVisibles() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : GESTION ET AFFICHAGE DES CARTES ANIMAL  \n";
    std::cout << "==================================================\n\n";

    Harmonies::Partie partie;

    // 1. Vérification initiale (Le plateau doit être vide de cartes)
    assert(partie.getPlateauCentral().getCartesAnimalVisibles().empty());
    std::cout << "[OK] Au depart, aucune carte n'est visible sur le plateau.\n\n";

    // 2. Lancement de la partie (Remplissage automatique via demarrerPartie)
    std::cout << "--- Action : Demarrage de la partie (Remplissage) ---\n";
    partie.demarrerPartie();

    // Récupération d'une référence modifiable pour la simulation du test
    auto& pc = const_cast<Harmonies::PlateauCentral&>(partie.getPlateauCentral());
    auto& pioche = const_cast<Harmonies::PiocheAnimal&>(partie.getPiocheAnimal());

    // Vérification que l'on a bien 5 cartes
    assert(pc.getCartesAnimalVisibles().size() == 5);
    std::cout << "[OK] Le plateau a bien pioche 5 cartes.\n\n";

    // AFFICHAGE 1 : État initial du plateau central
    std::cout << "--- AFFICHAGE : Etat du plateau au Tour 1 ---\n";
    std::cout << pc << std::endl;

    // 3. Un joueur prend la 3ème carte (index 2)
    std::cout << "--- Action : Un joueur prend la carte a l'index 2 ---\n";
    std::string nomCartePrise = pc.getCartesAnimalVisibles()[2]->getNom();
    std::unique_ptr<Harmonies::CarteAnimal> carteJoueur = pc.prendreCarteAnimal(2);

    // Vérifications après la prise
    assert(carteJoueur != nullptr);
    assert(carteJoueur->getNom() == nomCartePrise);
    assert(pc.getCartesAnimalVisibles().size() == 4);
    std::cout << "[OK] Le joueur a recupere la carte : " << carteJoueur->getNom() << "\n";
    std::cout << "[OK] Il reste 4 cartes sur le plateau central.\n\n";

    // AFFICHAGE 2 : Le plateau avec le "trou" comblé par le décalage (erase)
    std::cout << "--- AFFICHAGE : Plateau apres la prise (Avant remplissage) ---\n";
    std::cout << pc << std::endl;

    // 4. Fin de tour : Appel de la méthode de remplissage pour compléter le plateau
    std::cout << "--- Action : Remplissage des cartes manquantes ---\n";
    partie.remplirCartesVisibles();

    // Vérification finale
    assert(pc.getCartesAnimalVisibles().size() == 5);
    std::cout << "[OK] Le plateau est de nouveau complete a 5 cartes.\n\n";

    // AFFICHAGE 3 : État final avec la nouvelle carte à la fin
    std::cout << "--- AFFICHAGE : Plateau final complete ---\n";
    std::cout << pc << std::endl;

    std::cout << "==================================================\n";
    std::cout << " ==> TOUS LES TESTS DE CARTES SONT VALIDES ! <==  \n";
    std::cout << "==================================================\n\n";
}

void testerRemplissageEmplacements() {
    std::cout << "--- TEST : Remplissage des Emplacements ---" << std::endl;

    Harmonies::Partie partie;
    const auto& pc = partie.getPlateauCentral();
    Harmonies::Sac& sac = partie.getSac();

    // 1. Au départ, le sac est plein (120 jetons selon Sac.cpp)
    int nbJetonsInitiaux = sac.getNbJetonsRestants();
    std::cout << "Jetons dans le sac au debut : " << nbJetonsInitiaux << std::endl;
    assert(nbJetonsInitiaux == 120); // 23+23+21+19+19+15

    // 2. Avant de démarrer, les emplacements doivent être vides
    for (const auto& emp : pc.getEmplacements()) {
        assert(emp.estVide() == true);
    }
    std::cout << "Verification : Tous les emplacements sont vides avant lancement. OK." << std::endl;

    // 3. On appelle la méthode à tester
    partie.demarrerPartie(); // appelle remplirEmplacements() internement

    // 4. Vérifications post-remplissage
    std::cout << "Jetons dans le sac apres remplissage : " << sac.getNbJetonsRestants() << std::endl;

    // On a 5 emplacements, chacun doit avoir pris 3 jetons = 15 jetons piochés
    assert(sac.getNbJetonsRestants() == (nbJetonsInitiaux - 15));
    std::cout << "Verification : 15 jetons ont bien ete retires du sac. OK." << std::endl;

    for (size_t i = 0; i < pc.getEmplacements().size(); ++i) {
        const auto& emp = pc.getEmplacements()[i];
        assert(emp.estVide() == false);
        assert(emp.getJetons().size() == 3);
        std::cout << "Emplacement " << i << " contient bien 3 jetons. OK." << std::endl;
    }

    std::cout << "==> TOUS LES TESTS SONT PASSES AVEC SUCCES ! <==\n" << std::endl;
}

void testNParties(int n){
    std::cout << "[TEST] Simulation de plusieurs parties" << std::endl;
    for(int i = 0; i < n; ++i) {
        std::cout << "\n--- Lancement Partie " << i+1 << " ---" << std::endl;
        Partie p;
        p.demarrerPartie();

        std::cout << p << std::endl;
        std::cout << "Etat du sac : \n" << p.getSac() << "\n";
        std::cout << "Etat de la piocheAnimal : \n" << p.getPiocheAnimal() << "\n";
        std::cout << "Etat de la piocheEsprit : \n" << p.getPiocheEsprit() << "\n";
    }
    std::cout << "\n[TEST] Fin des tests de Parties" << std::endl;
}

void testClasseParClasse() {
    std::cout << "=== TEST PLATEAU PERSONNEL ===" << std::endl;

    std::cout << "\n--- Face A (Initiale) ---" << std::endl;
    PlateauPersonnel plateauA('A');
    plateauA.afficher(std::cout, true);
    std::cout << std::endl;

    std::cout << "\n--- Face B (Initiale) ---" << std::endl;
    PlateauPersonnel plateauB('B');
    plateauB.afficher(std::cout, true);
    std::cout << std::endl;

    std::cout << "\n--- Face A avec quelques jetons ---" << std::endl;
    try {
        if(plateauA.contientCase({0, 0})) plateauA.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::ROUGE));
        if(plateauA.contientCase({-1, 1})) plateauA.getCase({-1, 1}).ajouterJeton(Jeton(CouleurJeton::VERT));
        if(plateauA.contientCase({1, -1})) plateauA.getCase({1, -1}).ajouterJeton(Jeton(CouleurJeton::JAUNE));

        if(plateauA.contientCase({-1, 0})) {
            plateauA.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::MARRON));
            plateauA.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::GRIS));
        }
    } catch(const HarmoniesException& e) {
        std::cerr << "Erreur sur A: " << e.getInfo() << std::endl;
    }
    std::cout << plateauA << std::endl;

    std::cout << "\n--- Face B avec quelques jetons ---" << std::endl;
    try {
        if(plateauB.contientCase({0, 0})) plateauB.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::ROUGE));
        if(plateauB.contientCase({-2, 1})) plateauB.getCase({-2, 1}).ajouterJeton(Jeton(CouleurJeton::VERT));
    } catch(const HarmoniesException& e) {
        std::cerr << "Erreur sur B: " << e.getInfo() << std::endl;
    }
    std::cout << plateauB << std::endl;

    std::cout << "\n[TEST] Verification de l'aleatoire de la classe PiocheEsprit" << std::endl;
    for(int i=0;i<5;i++){
        PiocheEsprit piocheEsprit;
        std::unique_ptr<CarteEsprit> cartePiochee;
        cartePiochee = piocheEsprit.piocherEsprit();
        while(cartePiochee != nullptr){
            std::cout << cartePiochee->getId() << " ";
            cartePiochee = piocheEsprit.piocherEsprit();
        }
        std::cout << "\n\n";
    }

    std::cout << "[TEST] Verification de l'aleatoire de la classe PiocheAnimal" << std::endl;
    for(int i=0;i<5;i++){
        PiocheAnimal piocheAnimal;
        std::unique_ptr<CarteAnimal> cartePiochee;
        cartePiochee = piocheAnimal.piocherAnimal();
        while(cartePiochee != nullptr){
            std::cout << cartePiochee->getId() << " ";
            cartePiochee = piocheAnimal.piocherAnimal();
        }
        std::cout << "\n\n";
    }

    std::cout << "[TEST] Verification de l'aléatoire de la classe Sac" << std::endl;
    for(int i=0;i<5;i++){
        Harmonies::Sac sac;
        std::cout << sac << "\n" << std::endl;
    }

    std::cout << "[TEST] Affichage des cartes et de leurs Motif de la Pioche Animal" << std::endl;

    PiocheAnimal piocheAnimal;
    std::unique_ptr<CarteAnimal> cartePiocheeAnimal;
    cartePiocheeAnimal = piocheAnimal.piocherAnimal();
    while(cartePiocheeAnimal != nullptr){
        std::cout << *cartePiocheeAnimal << "\n";
        cartePiocheeAnimal = piocheAnimal.piocherAnimal();
    }
    std::cout << "\n\n";

    std::cout << "[TEST] Affichage des cartes et de leurs Motif de la Pioche Esprit" << std::endl;
    PiocheEsprit piocheEsprit;
    std::unique_ptr<CarteEsprit> cartePiocheeEsprit;
    cartePiocheeEsprit = piocheEsprit.piocherEsprit();
    while(cartePiocheeEsprit != nullptr){
        std::cout << *cartePiocheeEsprit << " ";
        cartePiocheeEsprit = piocheEsprit.piocherEsprit();
    }
    std::cout << "\n\n";
}

void testerDefausseFinDeTour() {
    std::cout << "=== TEST : DEFAUSSER LES JETONS RESTANTS ===\n";

    Harmonies::Partie partie;
    partie.demarrerPartie(); // Remplit les 5 emplacements (15 jetons au total)
    std::cout<<partie.getPlateauCentral()<<"\n";

    // On vérifie que le plateau n'est pas vide au début
    auto& pc = const_cast<Harmonies::PlateauCentral&>(partie.getPlateauCentral());
    assert(!pc.getEmplacements()[0].estVide());

    // Simulation de fin de tour : on vide le plateau central
    pc.viderEmplacements();

    std::cout<<partie.getPlateauCentral()<<"\n";

    for (const auto& emp : pc.getEmplacements()) {
        assert(emp.estVide()); // Tous les emplacements doivent être clean
    }

    std::cout << "=> VERIFICATION REUSSIE : Le plateau est vide !\n\n";
}

void testerEmpilements() {
    std::cout << "=== TEST : EMPILEMENTS VALIDES ET INVALIDE ===\n";
    
    Case c({0, 0});
    
    // Base Marron
    assert(c.ajouterJeton(Jeton(CouleurJeton::MARRON)) == true);
    
    // Essayer de mettre du Bleu par dessus (Invalide)
    assert(c.ajouterJeton(Jeton(CouleurJeton::BLEU)) == false);
    
    // Mettre du Vert sur le Marron (Valide - Arbre taille 2)
    assert(c.ajouterJeton(Jeton(CouleurJeton::VERT)) == true);
    
    // Essayer de mettre du Gris sur le Vert (Invalide)
    assert(c.ajouterJeton(Jeton(CouleurJeton::GRIS)) == false);
    
    // Tester Montagne
    Case c2({0, 1});
    assert(c2.ajouterJeton(Jeton(CouleurJeton::GRIS)) == true);
    assert(c2.ajouterJeton(Jeton(CouleurJeton::GRIS)) == true); // Montagne taille 2
    assert(c2.ajouterJeton(Jeton(CouleurJeton::GRIS)) == true); // Montagne taille 3
    assert(c2.ajouterJeton(Jeton(CouleurJeton::GRIS)) == false); // Trop haut
    
    std::cout << "=> tests d'empiplement passés\n\n";
}

void testerPointsRiviereFaceA() {
    std::cout << "=== TEST : POINTS RIVIERE FACE A ===\n";
    PlateauPersonnel plateau('A');
    
    std::cout << "Voici la grille avec ses coordonnees axiales (x,y) :\n";
    plateau.afficher(std::cout, true);
    std::cout << "\n";
    
    // Placer une rivière de longueur 3 en suivant le périmètre
    plateau.getCase({0, 2}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({1, 2}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({2, 2}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    
    std::cout << "Plateau apres pose d'une riviere de longueur 3 :\n";
    std::cout << plateau << "\n";
    
    int longueur = plateau.calculerPointsRiviere(true);
    std::cout << "Longueur rivière (longueur 3) : " << longueur << "\n";

    
    // Allonger à 6 en continuant sur le périmètre
    plateau.getCase({2, 1}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({2, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({1, -1}).ajouterJeton(Jeton(CouleurJeton::BLEU));

    plateau.getCase({-2, 1}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({-2, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));

    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({1, 1}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    
    std::cout << "Plateau apres allongement de la riviere :\n";
    std::cout << plateau << "\n";
    
    longueur = plateau.calculerPointsRiviere(true);
    std::cout << "Longueur rivière : " << longueur << "\n";
    
    std::cout << "=> Fin test rivière \n\n";
}

void testerVoisins() {
    std::cout << "=== TEST : VOISINS D'UNE COORDONNEE ===\n";
    PlateauPersonnel plateau('A');

    std::vector<Coordonnee> cibles = { {0, 0}, {-1, 0}, {2, 2} };
    for (const auto& cible : cibles) {
        std::cout << "Voisins mathematiques de (" << cible.x << "," << cible.y << ") :\n";
        auto voisins = plateau.getVoisins(cible);
        for (const auto& v : voisins) {
            std::cout << "  - (" << v.x << "," << v.y << ") ";
            if (plateau.contientCase(v)) {
                std::cout << "[EXISTE sur la face A]\n";
            } else {
                std::cout << "[HORS PLATEAU]\n";
            }
        }
        std::cout << "\n";
    }
    std::cout << "=> TEST VOISINS TERMINE !\n\n";
}

void testerMotifsRotation() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : VERIFICATION ET ROTATION DES MOTIFS     \n";
    std::cout << "==================================================\n\n";

    Harmonies::PlateauPersonnel plateau('A');

    // 1. Setup Carte Animal (Perroquet)
    Harmonies::Motif motifPerroquet("Perroquet");
    motifPerroquet.ajouterElement(0, 0, {{Harmonies::CouleurJeton::MARRON}, {Harmonies::CouleurJeton::VERT}})
        .ajouterElement(-1, 0, {{Harmonies::CouleurJeton::BLEU}})
        .ajouterElement(-1, -1, {{Harmonies::CouleurJeton::BLEU}});
    Harmonies::CarteAnimal carteAnimal(1, "Perroquet", {4, 9, 14}, motifPerroquet);

    // 2. Setup Carte Esprit (Lion)
    Harmonies::Motif motifLion("Lion");
    motifLion.ajouterElement(0, 0, {{Harmonies::CouleurJeton::JAUNE}})
        .ajouterElement(1, 0, {{Harmonies::CouleurJeton::JAUNE}})
        .ajouterElement(-1, 0, {{Harmonies::CouleurJeton::MARRON}, {Harmonies::CouleurJeton::VERT}});
    Harmonies::CarteEsprit carteEsprit(101, "Esprit Lion", {2, 2, 10}, motifLion);

    std::cout << "--- Cartes a tester ---\n";
    std::cout << carteAnimal << "\n" << carteEsprit << "\n";

    // On va placer un Perroquet oriente de base a (0,0)
    plateau.getCase({0, 0}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    plateau.getCase({0, 0}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    plateau.getCase({-1, 0}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::BLEU));
    plateau.getCase({-1, -1}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::BLEU));

    // On va placer un Lion en ligne (0,1), (1,1), (-1,1)
    plateau.getCase({0, 1}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
    plateau.getCase({1, 1}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
    plateau.getCase({-1, 1}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    plateau.getCase({-1, 1}).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));

    std::cout << "--- Plateau Apres Pose Jetons ---\n";
    std::cout << plateau << "\n";

    std::cout << "--- Verification Perroquet ---\n";
    auto occPerroquet = carteAnimal.getMotif().trouverToutesOccurrences(plateau);
    std::cout << "Le motif Perroquet est valide depuis " << occPerroquet.size() << " origine(s).\n";
    for(auto c : occPerroquet) {
        std::cout << " - Origine trouvee : (" << c.x << ", " << c.y << ")\n";
    }

    std::cout << "\n--- Verification Lion ---\n";
    auto occLion = carteEsprit.getMotif().trouverToutesOccurrences(plateau);
    std::cout << "Le motif Lion est valide depuis " << occLion.size() << " origine(s).\n";
    for(auto c : occLion) {
        std::cout << " - Origine trouvee : (" << c.x << ", " << c.y << ")\n";
    }
    std::cout << "==================================================\n\n";
}

void testerPerroquet(const Coordonnee& MV, const Coordonnee& B1, const Coordonnee& B2, Harmonies::Motif motifPerroquet){
    Harmonies::PlateauPersonnel plateau('A');

    // On va placer un Perroquet oriente de base a (0,0)
    plateau.getCase(MV).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
    plateau.getCase(MV).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    plateau.getCase(B1).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::BLEU));
    plateau.getCase(B2).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::BLEU));


    std::cout << "--- Plateau  ---\n";
    std::cout << plateau << "\n";

    std::cout << "--- Verification Perroquet ---\n";
    auto occPerroquet = motifPerroquet.trouverToutesOccurrences(plateau);
    std::cout << "Le motif Perroquet est valide depuis " << occPerroquet.size() << " origine(s).\n";
    for(auto c : occPerroquet) {
        std::cout << " - Origine trouvee : (" << c.x << ", " << c.y << ")\n";
    }

    std::cout << "==================================================\n\n";
}

void testerMotifAnimal() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : VERIFICATION ET ROTATION DES MOTIFS     \n";
    std::cout << "==================================================\n\n";

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE VRAI    \n";
    std::cout << "==================================================\n\n";

    Harmonies::Motif motifPerroquet("Perroquet");
    motifPerroquet.ajouterElement(0, 0, {{Harmonies::CouleurJeton::MARRON}, {Harmonies::CouleurJeton::VERT}})
        .ajouterElement(-1, 0, {{Harmonies::CouleurJeton::BLEU}})
        .ajouterElement(-1, -1, {{Harmonies::CouleurJeton::BLEU}});
    Harmonies::CarteAnimal carteAnimal(1, "Perroquet", {4, 9, 14}, motifPerroquet);

    std::cout << carteAnimal << "\n";

    testerPerroquet({0,0}, {-1,0},{-1,-1}, motifPerroquet);
    testerPerroquet({0,-2}, {-1,-2},{0,-1}, motifPerroquet);
    testerPerroquet({1,0}, {1,1},{2,1}, motifPerroquet);
    testerPerroquet({1,-1}, {2,0},{2,-1}, motifPerroquet);
    testerPerroquet({-2,1}, {-2,0},{-1,1}, motifPerroquet);
    testerPerroquet({-1,-1}, {-2,-2},{-1,-2}, motifPerroquet);

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE FAUX    \n";
    std::cout << "==================================================\n\n";

    testerPerroquet({1,-1}, {1,0},{2,-1}, motifPerroquet);
    testerPerroquet({-2,1}, {-2,0},{0,1}, motifPerroquet);
    testerPerroquet({-1,-1}, {0,-2},{-1,-2}, motifPerroquet);
}

void testerCoccinelle(const Coordonnee& J, const Coordonnee& V, Harmonies::Motif motifCoccinelle) {
    Harmonies::PlateauPersonnel plateau('A');

    try {
        if(plateau.contientCase(J)) plateau.getCase(J).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
        if(plateau.contientCase(V)) plateau.getCase(V).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
    } catch(const HarmoniesException& e) {}

    std::cout << "--- Plateau  ---\n";
    std::cout << plateau << "\n";

    std::cout << "--- Verification Coccinelle ---\n";
    auto occ = motifCoccinelle.trouverToutesOccurrences(plateau);
    std::cout << "Le motif Coccinelle est valide depuis " << occ.size() << " origine(s).\n";
    for(auto c : occ) {
        std::cout << " - Origine trouvee : (" << c.x << ", " << c.y << ")\n";
    }

    std::cout << "==================================================\n\n";
}

void testerMotifCoccinelle() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : VERIFICATION MOTIF COCCINELLE (ANIMAL)  \n";
    std::cout << "==================================================\n\n";

    Harmonies::Motif motifCoccinelle("Coccinelle");
    motifCoccinelle.ajouterElement(0, 0, {{Harmonies::CouleurJeton::JAUNE}})
        .ajouterElement(-1, 0, {{Harmonies::CouleurJeton::VERT}});

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE VRAI    \n";
    std::cout << "==================================================\n\n";

    testerCoccinelle({0,0}, {1,0}, motifCoccinelle); // Adjacent 
    testerCoccinelle({1,1}, {0,1}, motifCoccinelle); // Adjacent
    testerCoccinelle({-2,-1}, {-1,-1}, motifCoccinelle); // Adjacent 

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE FAUX    \n";
    std::cout << "==================================================\n\n";

    testerCoccinelle({0,0}, {2,2}, motifCoccinelle); // Trop loin
    testerCoccinelle({-1,1}, {1,-1}, motifCoccinelle); // Trop loin
}

void testerLion(const Coordonnee& J1, const Coordonnee& J2, const Coordonnee& MV, Harmonies::Motif motifLion) {
    Harmonies::PlateauPersonnel plateau('A');

    try {
        if(plateau.contientCase(J1)) plateau.getCase(J1).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
        if(plateau.contientCase(J2)) plateau.getCase(J2).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::JAUNE));
        if(plateau.contientCase(MV)) {
            plateau.getCase(MV).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::MARRON));
            plateau.getCase(MV).ajouterJeton(Harmonies::Jeton(Harmonies::CouleurJeton::VERT));
        }
    } catch(const HarmoniesException& e) {}

    std::cout << "--- Plateau  ---\n";
    std::cout << plateau << "\n";

    std::cout << "--- Verification Lion ---\n";
    auto occ = motifLion.trouverToutesOccurrences(plateau);
    std::cout << "Le motif Lion est valide depuis " << occ.size() << " origine(s).\n";
    for(auto c : occ) {
        std::cout << " - Origine trouvee : (" << c.x << ", " << c.y << ")\n";
    }

    std::cout << "==================================================\n\n";
}

void testerMotifLion() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : VERIFICATION MOTIF LION (ESPRIT)        \n";
    std::cout << "==================================================\n\n";

    Harmonies::Motif motifLion("Lion");
    motifLion.ajouterElement(0, 0, {{Harmonies::CouleurJeton::JAUNE}})
        .ajouterElement(1, 0, {{Harmonies::CouleurJeton::JAUNE}})
        .ajouterElement(-1, 0, {{Harmonies::CouleurJeton::MARRON}, {Harmonies::CouleurJeton::VERT}});

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE VRAI    \n";
    std::cout << "==================================================\n\n";

    testerLion({0,0}, {1,0}, {-1,0}, motifLion); // Ligne droite
    testerLion({0,1}, {1,1}, {-1,1}, motifLion); // Ligne droite décalée
    testerLion({0,0}, {0,-1}, {0,1}, motifLion); // Ligne droite verticale (rotation)

    std::cout << "==================================================\n";
    std::cout << "                 DOIT ETRE FAUX    \n";
    std::cout << "==================================================\n\n";

    testerLion({0,0}, {1,0}, {0,1}, motifLion); // Forme de V
    testerLion({0,0}, {2,2}, {-1,0}, motifLion); // Déconnecté
}

void testerOrchestration() {
    std::cout << "==================================================\n";
    std::cout << "   TEST : ORCHESTRATION DU TOUR PAR LA PARTIE     \n";
    std::cout << "==================================================\n\n";

    Harmonies::Partie partie;
    partie.demarrerPartie();

    std::cout << "--- Avant la pioche ---\n";
    std::cout << "Nombre de cartes visibles : " << partie.getPlateauCentral().getCartesAnimalVisibles().size() << "\n";
    std::cout << "Joueur actif : " << partie.getJoueurActif().getNom() << "\n";
    std::cout << "Nombre de cartes du joueur actif : " << partie.getJoueurActif().getCartesAnimalActives().size() << "\n\n";

    std::cout << partie << "\n\n";

    int index = 5;
    // Simuler le choix de la 3eme carte visible (index 2)
    std::cout << "--- Le joueur actif pioche la carte a l'index " << index << " ---\n";
    bool success = partie.piocherCarteAnimalJoueurActif(2);
    
    std::cout << "Succes de la pioche : " << (success ? "OUI" : "NON") << "\n";
    std::cout << "Nombre de cartes visibles restantes : " << partie.getPlateauCentral().getCartesAnimalVisibles().size() << "\n";
    std::cout << "Nombre de cartes du joueur actif : " << partie.getJoueurActif().getCartesAnimalActives().size() << "\n\n";

    std::cout << partie << "\n\n";

    // Simuler le changement de tour
    std::cout << "--- Fin de tour du joueur actif ---\n";
    partie.tourSuivant();
    std::cout << "Nouveau joueur actif : " << partie.getJoueurActif().getNom() << "\n";
    std::cout << "Nombre de cartes de ce nouveau joueur : " << partie.getJoueurActif().getCartesAnimalActives().size() << "\n\n";

    std::cout << partie << "\n\n";

    std::cout << "==================================================\n\n";
}

void testerScoringArbres() {
    std::cout << "=== TEST : SCORING DES ARBRES ===\n";
    PlateauPersonnel plateau('A');
    
    // Ajout d'arbres
    // 1 Arbre taille 1 : 1 point
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::VERT));
    
    // 1 Arbre taille 2 : 3 points
    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::MARRON));
    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::VERT));
    
    // 1 Arbre taille 3 : 7 points
    plateau.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::MARRON));
    plateau.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::MARRON));
    plateau.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::VERT));
    
    // 1 Tronc sans feuilles : 0 point
    plateau.getCase({0, 1}).ajouterJeton(Jeton(CouleurJeton::MARRON));
    
    std::cout << plateau << "\n";
    
    int score = plateau.calculerPointsArbres();
    std::cout << "Score des arbres calcule : " << score << " points (Attendu: 7 + 1 + 3 =11 points)\n\n";
}

void testerScoringBatiments() {
    std::cout << "=== TEST : SCORING DES BATIMENTS ===\n";
    PlateauPersonnel plateau('A');

    // Bâtiment 1: Valide, 3 couleurs différentes autour (Rouge/Rouge) => 5 points
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::ROUGE));
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::ROUGE));
    
    // Voisins de {0,0}: {1,0}, {-1,0}, {0,1}, {0,-1}, {1,1}, {-1,-1}
    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::VERT));
    plateau.getCase({-1, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({0, 1}).ajouterJeton(Jeton(CouleurJeton::JAUNE));

    // Bâtiment 2: Valide en base (Gris/Rouge), mais seulement 2 couleurs voisines (Vert, Bleu, Bleu) => 0 point
    plateau.getCase({2, 1}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({2, 1}).ajouterJeton(Jeton(CouleurJeton::ROUGE));
    
    // Voisins de {2,1} incluent {1,0} qui est VERT. On ajoute BLEU en {2,0} et BLEU en {1,1}.
    plateau.getCase({2, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({1, 1}).ajouterJeton(Jeton(CouleurJeton::BLEU));

    std::cout << plateau << "\n";
    
    int score = plateau.calculerPointsBatiments();
    std::cout << "Score des batiments calcule : " << score << " points (Attendu: 5 points)\n\n";
}

void testerScoringChamps() {
    std::cout << "=== TEST : SCORING DES CHAMPS ===\n";
    PlateauPersonnel plateau('A');

    // Champ 1: 3 jetons jaunes connectés => 5 points (Taille >= 2)
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::JAUNE));
    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::JAUNE));
    plateau.getCase({0, 1}).ajouterJeton(Jeton(CouleurJeton::JAUNE));

    // Champ 2: 1 seul jeton jaune, isolé => 0 point (Taille < 2)
    plateau.getCase({-2, -2}).ajouterJeton(Jeton(CouleurJeton::JAUNE));

    // Champ 3: 2 jetons jaunes connectés => 5 points
    plateau.getCase({-2, 1}).ajouterJeton(Jeton(CouleurJeton::JAUNE));
    plateau.getCase({-2, 0}).ajouterJeton(Jeton(CouleurJeton::JAUNE));

    std::cout << plateau << "\n";
    
    int score = plateau.calculerPointsChamps();
    std::cout << "Score des champs calcule : " << score << " points (Attendu: 10 points)\n\n";
}

void testerScoringMontagnes() {
    std::cout << "=== TEST : SCORING DES MONTAGNES ===\n";
    PlateauPersonnel plateau('A');

    // Chaine de montagnes:
    // Montagne 1: Taille 3 => 7 points
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::GRIS));

    // Montagne 2 (Adjacente a Montagne 1): Taille 1 => 1 point
    plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::GRIS));

    // Montagne 3 (Adjacente a Montagne 2): Taille 2 => 3 points
    plateau.getCase({1, -1}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({1, -1}).ajouterJeton(Jeton(CouleurJeton::GRIS));

    // Montagne 4 (Isolée): Taille 3 => 0 point
    plateau.getCase({-2, -2}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({-2, -2}).ajouterJeton(Jeton(CouleurJeton::GRIS));
    plateau.getCase({-2, -2}).ajouterJeton(Jeton(CouleurJeton::GRIS));

    std::cout << plateau << "\n";
    
    int score = plateau.calculerPointsMontagnes();
    std::cout << "Score des montagnes calcule : " << score << " points (Attendu: 7 + 1 + 3 = 11 points)\n\n";
}

void testerRiviereFaceB() {
    std::cout << "=== TEST : SCORING RIVIERE FACE B (ILES) ===\n";
    PlateauPersonnel plateau('B');

    // On va séparer le plateau en 2 îles en plaçant une ligne de jetons bleus.
    // Les coordonnées de la face B sont différentes. On va juste placer quelques jetons bleus
    // pour s'assurer que ça compte le bon nombre d'îles.
    
    // Si on met aucun jeton bleu, il doit y avoir exactement 1 île (tout le plateau).
    int ilesInit = plateau.calculerPointsRiviereFaceB(true);
    int scoreInit = plateau.calculerPointsRiviereFaceB(false);
    std::cout << "Sans eau, nb iles: " << ilesInit << ", score: " << scoreInit << " (Attendu: 1 ile, 5 points)\n";

    // On coupe le plateau en 2 avec une ligne d'eau
    plateau.getCase({0, 1}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::BLEU));
    plateau.getCase({0, -1}).ajouterJeton(Jeton(CouleurJeton::BLEU));

    std::cout << "Plateau apres coupure :\n" << plateau << "\n";
    
    int ilesCoupe = plateau.calculerPointsRiviereFaceB(true);
    int scoreCoupe = plateau.calculerPointsRiviereFaceB(false);
    std::cout << "Apres coupure, nb iles: " << ilesCoupe << ", score: " << scoreCoupe << " (Attendu: 2 iles, 10 points)\n\n";
}

void testerCalculerScoresGlobal() {
    std::cout << "=== TEST : SCORING GLOBAL DE LA PARTIE ===\n";
    
    // On crée une partie avec 1 seul joueur pour simplifier
    Harmonies::Partie partie(1, {"JoueurTest"}, 'A', false);
    
    // On va remplir son plateau pour faire quelques points de paysages
    Harmonies::Joueur& joueur = partie.getJoueurActif();
    Harmonies::PlateauPersonnel& plateau = joueur.getPlateauModifiable();
    
    // 1 Arbre taille 1 : 1 point
    try {
        plateau.getCase({0, 0}).ajouterJeton(Jeton(CouleurJeton::VERT));
        
        // 1 Champ (2 jetons jaunes connectes) : 5 points
        plateau.getCase({1, 0}).ajouterJeton(Jeton(CouleurJeton::JAUNE));
        plateau.getCase({2, 0}).ajouterJeton(Jeton(CouleurJeton::JAUNE));
    } catch(const HarmoniesException& e) {}
    
    // --> Paysages prévus : 1 (Arbre) + 5 (Champ) = 6 points
    
    // Ajout d'une Carte Animal
    Harmonies::Motif motifTest("Test");
    // La carte a 2 paliers: 4 points (1 cube), 9 points (2 cubes)
    auto carte = std::make_unique<Harmonies::CarteAnimal>(1, "TestAnimal", std::vector<int>{4, 9}, motifTest);
    
    // On force la pose d'un cube directement sur la carte pour simuler qu'elle rapporte 4 points
    carte->placerCube();
    
    joueur.ajouterCarteAnimal(std::move(carte));
    
    // --> Animaux prévus : 4 points
    // TOTAL prévu : 6 + 4 = 10 points
    
    // On lance le calcul global
    partie.calculerScores();
    
    int scoreFinal = partie.getJoueurs()[0].getScore();
    std::cout << "Score final du joueur calcule par la Partie : " << scoreFinal << " points (Attendu: 10 points)\n";
    assert(scoreFinal == 10);
    
    std::cout << "=> TEST SCORING GLOBAL PASSE \n\n";
}

int test_console_main() {
    try {
        // testClasseParClasse();
        // testNParties(2);
        // testerRemplissageEmplacements();
        // testerEmpilements();
        // testerPointsRiviereFaceA();
        // testerVoisins();
        // testerMotifsRotation();
        // testerMotifAnimal();
        // testerMotifCoccinelle();
        // testerMotifLion();
        // testerOrchestration();
        testerScoringArbres();
        testerScoringBatiments();
        testerScoringChamps();
        testerScoringMontagnes();
        testerRiviereFaceB();
        
        testerCalculerScoresGlobal();
    } catch (const HarmoniesException& e) {
        std::cout << e.getInfo() << "\n";
    }

    return 0;
}