#include <iostream>
#include "Harmonies/Partie.h"
#include <vector>


int main() {
    std::cout << "[TEST] Verification de la classe Sac" << std::endl;
    for(int i=0;i<5;i++){
        Harmonies::Partie partie;
        std::cout << partie.getSac() << "\n" << std::endl;
    }
    std::cout << "[TEST] Fin des tests." << std::endl;
    return 0;
}

/*
int main() {
    std::cout << "TEST D'UNICITE DES SACS" << std::endl;

    // Création de 5 parties
    // Chaque constructeur de Partie va créer son propre Sac et le mélanger
    Harmonies::Partie parties[5];

    bool doublonTrouve = false;

    //Comparaison des sacs
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {

            // On récupère les références des sacs
            const Harmonies::Sac& sacI = parties[i].getSac();
            const Harmonies::Sac& sacJ = parties[j].getSac();

            if (sacI == sacJ) {
                std::cout << "Sac " << i << " est identique au Sac " << j << std::endl;
                doublonTrouve = true;
            } else {
                std::cout << "Sac " << i << " vs Sac " << j << " : differents " << std::endl;
            }
        }
    }

    if (!doublonTrouve) {
        std::cout << "RESULTAT : Tous les sacs sont uniques" << std::endl;
    } else {
        std::cout << "RESULTAT : Echec. Doublons detectes." << std::endl;
    }
    return 0;
}
*/



/*
int main() {
    std::cout << "[TEST] Verification de la classe Sac" << std::endl;

    Harmonies::Sac sac;
    std::vector<Harmonies::Jeton> jetons;
    jetons.push_back(Harmonies::Jeton(Harmonies::CouleurJeton::ROUGE));
    jetons.push_back(Harmonies::Jeton(Harmonies::CouleurJeton::BLEU));

    sac.ajouterJetons(jetons);

    if (sac.getNbJetonsRestants() == 2) {
        std::cout << "SUCCESS: Le sac contient 2 jetons." << std::endl;
    } else {
        std::cerr << "FAILURE: Le sac contient " << sac.getNbJetonsRestants() << " jetons au lieu de 2." << std::endl;
        return 1;
    }

    std::cout << "[TEST] Fin des tests." << std::endl;
    return 0;
}
*/
