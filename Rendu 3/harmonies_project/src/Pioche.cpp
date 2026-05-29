#include "Harmonies/Pioche.h"

namespace Harmonies {

// Pioche
std::unique_ptr<Carte> Pioche::piocher() {
    if (cartes.empty()) return nullptr;
    std::unique_ptr<Carte> c = std::move(cartes.back());
    cartes.pop_back();
    return c;
}

void Pioche::melanger() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cartes.begin(), cartes.end(), g);
}

// PiocheAnimal
PiocheAnimal::PiocheAnimal() {
    using enum CouleurJeton;

    // Vraies cartes
    Motif motifPerroquet("Perroquet");
    motifPerroquet.ajouterElement(0, 0, {{MARRON}, {VERT}})
                  .ajouterElement(-1, 0, {{BLEU}})
                  .ajouterElement(-1, -1, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(1, "Perroquet", std::vector<int>{4, 9, 14}, motifPerroquet));

    Motif motifCoyote("Coyote");
    motifCoyote.ajouterElement(0, 0, {{GRIS}})
                  .ajouterElement(-1, 0, {{JAUNE}})
                  .ajouterElement(1, 0, {{GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(2, "Coyote", std::vector<int>{4, 9, 16}, motifCoyote));

    Motif motifCorbeau("Corbeau");
    motifCorbeau.ajouterElement(0, 0, {{JAUNE}})
                  .ajouterElement(-1, -1, {{ROUGE, GRIS, MARRON}, {ROUGE}})
                  .ajouterElement(1, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(3, "Corbeau", std::vector<int>{4, 9}, motifCorbeau));

    Motif motifCanard("Canard");
    motifCanard.ajouterElement(0, 0, {{BLEU}})
                  .ajouterElement(-1, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(4, "Canard", std::vector<int>{2, 4, 8, 13}, motifCanard));

    Motif motifEcureuil("Ecureuil");
    motifEcureuil.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}})
                  .ajouterElement(-1, 0, {{MARRON}, {MARRON}, {VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(5, "Ecureuil", std::vector<int>{4, 9, 15}, motifEcureuil));

    Motif motifPaon("Paon");
    motifPaon.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}})
            .ajouterElement(-1, -1, {BLEU})
            .ajouterElement(1, 0, {BLEU});
    cartes.push_back(std::make_unique<CarteAnimal>(6, "Paon", std::vector<int>{5, 10, 17}, motifPaon));

    Motif motifAigle("Aigle");
    motifAigle.ajouterElement(0, 0, {{GRIS}, {GRIS}, {GRIS}})
            .ajouterElement(-1, 0, {JAUNE});
    cartes.push_back(std::make_unique<CarteAnimal>(7, "Aigle", std::vector<int>{5, 11}, motifAigle));


    Motif motifRatonLaveur("Raton Laveur");
    motifRatonLaveur.ajouterElement(0, 0, {JAUNE})
                    .ajouterElement(-1, -1, {BLEU})
                    .ajouterElement(0, -1, {BLEU})
                    .ajouterElement(1, 0, {BLEU});
    cartes.push_back(std::make_unique<CarteAnimal>(8, "Raton Laveur", std::vector<int>{6, 12}, motifRatonLaveur));


    Motif motifCoccinelle("Coccinelle");
    motifCoccinelle.ajouterElement(0, 0, {VERT})
        .ajouterElement(1, 0, {JAUNE});
    cartes.push_back(std::make_unique<CarteAnimal>(9, "Coccinelle", std::vector<int>{2, 5, 8, 12, 17}, motifCoccinelle));

    Motif motifLezard("Lezard");
    motifLezard.ajouterElement(0, 0, {JAUNE})
                .ajouterElement(-1, 0, {JAUNE})
                .ajouterElement(1, 0, {{ROUGE, GRIS, MARRON},{ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(10, "Lezard", std::vector<int>{5, 10, 16}, motifLezard));
    
    Motif motifHerisson("Herisson");
    motifHerisson.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON},{ROUGE}})
                .ajouterElement(-1, 0, {{MARRON},{VERT}})
                .ajouterElement(-1, -1, {{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(11, "Herisson", std::vector<int>{5, 12}, motifHerisson));
    
    Motif motifLoupArctique("Loup Arctique");
    motifLoupArctique.ajouterElement(0, 0, {JAUNE})
                .ajouterElement(-1, -1, {{MARRON},{VERT}})
                .ajouterElement(1, 0, {{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(12, "Loup Arctique", std::vector<int>{5, 10, 17}, motifLoupArctique));

    
    melanger();
}

// Récupère une carte générique, détache son pointeur brut (.release()) et la convertit de manière sécurisée en CarteAnimal.
std::unique_ptr<CarteAnimal> PiocheAnimal::piocherAnimal() {
    if (cartes.empty()) return nullptr;
    
    // Récupère le pointeur de la dernière carte et le convertit de manière sécurisée en CarteAnimal
    // (.release() détache le pointeur brut du unique_ptr d'origine sans détruire l'objet)
    std::unique_ptr<CarteAnimal> carteAnimee(static_cast<CarteAnimal*>(cartes.back().release()));
    
    // Supprime la case devenue vide (nullptr) à la fin du vecteur pour réduire sa taille
    cartes.pop_back();
    
    // Renvoie la carte piochée
    return carteAnimee;
}
// PiocheEsprit
PiocheEsprit::PiocheEsprit() {
    using enum CouleurJeton;

    // Vraies cartes
    Motif motifSavane("Savane");
    motifSavane.ajouterElement(0, 0, {{JAUNE}})
               .ajouterElement(1, 0, {{JAUNE}})
               .ajouterElement(-1, 0, {{MARRON}, {VERT}});

    auto espritSavane = std::make_unique<CarteEsprit>(101, "Esprit de la Savane", std::vector<int>{2, 2, 10}, motifSavane);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritSavane->ajouterMotif(Motif("SavaneAdd1").ajouterElement(0, 0, {{JAUNE}}))

                 .ajouterMotif(Motif("SavaneAdd2").ajouterElement(0, 0, {{JAUNE}})
                                                  .ajouterElement(1, 0, {{JAUNE}}))

                 .ajouterMotif(Motif("SavaneAdd2").ajouterElement(0, 0, {{JAUNE}})
                                                  .ajouterElement(1, 0, {{JAUNE}})
                                                  .ajouterElement(0, -1, {{JAUNE}}));
    cartes.push_back(std::move(espritSavane));

    // Création de cartes Esprit de test avec des motifs imaginés
    Motif motifForet("Forêt");
    motifForet.ajouterElement(0, 0, {{VERT}})
              .ajouterElement(1, 0, {{MARRON}, {VERT}})
              .ajouterElement(0, 1, {{MARRON}});
    cartes.push_back(std::make_unique<CarteEsprit>(102, "Esprit de la Forêt", std::vector<int>{4, 8}, motifForet));

    Motif motifMontagne("Montagne");
    motifMontagne.ajouterElement(0, 0, {{GRIS}, {GRIS}})
                 .ajouterElement(-1, 0, {{GRIS}})
                 .ajouterElement(1, 0, {{GRIS}});
    cartes.push_back(std::make_unique<CarteEsprit>(103, "Esprit de la Montagne", std::vector<int>{6, 12}, motifMontagne));

    Motif motifRiviere("Rivière");
    motifRiviere.ajouterElement(0, 0, {{BLEU}})
                .ajouterElement(1, 0, {{BLEU}})
                .ajouterElement(2, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteEsprit>(104, "Esprit de la Rivière", std::vector<int>{3, 7, 11}, motifRiviere));
    
    melanger();
}

// Récupère une carte générique, détache son pointeur brut (.release()) et la convertit de manière sécurisée en CarteEsprit.
std::unique_ptr<CarteEsprit> PiocheEsprit::piocherEsprit() {
    return std::unique_ptr<CarteEsprit>(static_cast<CarteEsprit*>(Pioche::piocher().release()));
}

std::ostream& operator<<(std::ostream& os, const Pioche& pioche){
    os << "\n----- Pioche -----";
    if (pioche.cartes.empty()) {
        os << "\nVIDE";
        return os;
    }
    for (size_t i = 0; i < pioche.cartes.size(); ++i) os << "\n" << *(pioche.cartes[i]);
    os << "\n------------------\n";
    return os;
}

} // namespace Harmonies
