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
    cartes.push_back(std::make_unique<CarteAnimal>(16, "Perroquet", std::vector<int>{4, 9, 14}, motifPerroquet));

    Motif motifFennec("Fennec");
    motifFennec.ajouterElement(0, 0, {{GRIS}})
        .ajouterElement(-2, 0, {{JAUNE}})
        .ajouterElement(-1, 0, {{GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(23, "Fennec", std::vector<int>{4, 9, 16}, motifFennec));

    Motif motifCorbeau("Corbeau");
    motifCorbeau.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-1, -1, {{ROUGE, GRIS, MARRON}, {ROUGE}})
        .ajouterElement(1, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(27, "Corbeau", std::vector<int>{4, 9}, motifCorbeau));

    Motif motifCanard("Canard");
    motifCanard.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(6, "Canard", std::vector<int>{2, 4, 8, 13}, motifCanard));

    Motif motifEcureuil("Ecureuil");
    motifEcureuil.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}})
        .ajouterElement(-1, 0, {{MARRON}, {MARRON}, {VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(11, "Ecureuil", std::vector<int>{4, 9, 15}, motifEcureuil));


    Motif motifPaon("Paon");
    motifPaon.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON}, {ROUGE}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(10, "Paon", std::vector<int>{5, 10, 17}, motifPaon));

    Motif motifAigle("Aigle");
    motifAigle.ajouterElement(0, 0, {{GRIS}, {GRIS}, {GRIS}})
        .ajouterElement(-1, 0, {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(25, "Aigle", std::vector<int>{5, 11}, motifAigle));


    Motif motifRatonLaveur("Raton Laveur");
    motifRatonLaveur.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(0, -1, {{BLEU}})
        .ajouterElement(1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(30, "Raton Laveur", std::vector<int>{6, 12}, motifRatonLaveur));


    Motif motifCoccinelle("Coccinelle");
    motifCoccinelle.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-1, 0, {{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(31, "Coccinelle", std::vector<int>{2, 5, 8, 12, 17}, motifCoccinelle));

    Motif motifLezard("Lezard");
    motifLezard.ajouterElement(-2, 0, {{JAUNE}})
        .ajouterElement(-1, 0, {{JAUNE}})
        .ajouterElement(0, 0, {{ROUGE, GRIS, MARRON},{ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(8, "Lezard", std::vector<int>{5, 10, 16}, motifLezard));

    Motif motifHerisson("Herisson");
    motifHerisson.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON},{ROUGE}})
        .ajouterElement(-1, 0, {{MARRON},{VERT}})
        .ajouterElement(-1, -1, {{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(12, "Herisson", std::vector<int>{5, 12}, motifHerisson));

    Motif motifLoupArctique("Loup Arctique");
    motifLoupArctique.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-1, -1, {{MARRON},{VERT}})
        .ajouterElement(1, 0, {{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(29, "Loup Arctique", std::vector<int>{5, 10, 17}, motifLoupArctique));

    Motif motifSouris("Souris");
    motifSouris.ajouterElement(0, 0, {{ROUGE, GRIS, MARRON},{ROUGE}})
        .ajouterElement(-1, -1, {{JAUNE}})
        .ajouterElement(1, 0, {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(9, "Souris", std::vector<int>{5, 10, 17}, motifSouris));

    Motif motifChauveSouris("Chauve Souris");
    motifChauveSouris.ajouterElement(0, 0, {{GRIS}})
        .ajouterElement(-1, 0, {{MARRON},{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(22, "Chauve Souris", std::vector<int>{3, 6, 10, 15}, motifChauveSouris));

    Motif motifFlamantRose("Flamant Rose");
    motifFlamantRose.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{JAUNE}})
        .ajouterElement(-1, -1, {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(7, "Flamant Rose", std::vector<int>{4, 10, 16}, motifFlamantRose));

    Motif motifAlligator("Alligator");
    motifAlligator.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-2, 0,  {{MARRON},{MARRON},{VERT}})
        .ajouterElement(-1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(1, "Alligator", std::vector<int>{4, 9, 15}, motifAlligator));

    Motif motifGrenouille("Grenouille");
    motifGrenouille.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(5, "Grenouille", std::vector<int>{2, 4, 6, 10, 15}, motifGrenouille));

    Motif motifPingouin("Pingouin");
    motifPingouin.ajouterElement(0, 0, {{GRIS}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(21, "Pingouin", std::vector<int>{4, 10, 16}, motifPingouin));

    Motif motifMesangeBleue("Mesange Bleue");
    motifMesangeBleue.ajouterElement(0, 0, {{MARRON},{MARRON},{VERT}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(20, "Mesange Bleue", std::vector<int>{5, 11, 18}, motifMesangeBleue));

    Motif motifSuricate("Suricate");
    motifSuricate.ajouterElement(0, 0, {{GRIS}})
        .ajouterElement(-1, 0, {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(26, "Suricate", std::vector<int>{2, 5, 9, 14}, motifSuricate));

    Motif motifLoutre("Loutre");
    motifLoutre.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{VERT}})
        .ajouterElement(-2, 0, {{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(4, "Loutre", std::vector<int>{5, 10, 16}, motifLoutre));

    Motif motifPoisson("Poisson");
    motifPoisson.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{GRIS}, {GRIS}, {GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(3, "Poisson", std::vector<int>{3,6,10,16}, motifPoisson));


    Motif motifLoup("Loup");
    motifLoup.ajouterElement(0, 0, {{MARRON},{MARRON},{VERT}})
        .ajouterElement(-1, 0, {{JAUNE}})
        .ajouterElement(-1, -1, {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(19, "Loup", std::vector<int>{4, 10, 16}, motifLoup));


    Motif motifKoala("Koala");
    motifKoala.ajouterElement(0, 0, {{MARRON},{VERT}})
        .ajouterElement(-1, 0, {{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(18, "Koala", std::vector<int>{3,6,10,15}, motifKoala));

    Motif motifSanglier("Sanglier");
    motifSanglier.ajouterElement(0, 0, {{MARRON},{VERT}})
        .ajouterElement(-1, 0, {{ROUGE, GRIS, MARRON},{ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(17, "Sanglier", std::vector<int>{4,8,13}, motifSanglier));


    Motif motifLapin("Lapin");
    motifLapin.ajouterElement(0, 0, {{VERT}})
        .ajouterElement(-1, 0, {{VERT}})
        .ajouterElement(-2, 0,  {{ROUGE, GRIS, MARRON},{ROUGE}});
    cartes.push_back(std::make_unique<CarteAnimal>(15, "Lapin", std::vector<int>{5, 10, 17}, motifLapin));

    Motif motifOurs("Ours");
    motifOurs.ajouterElement(0, 0, {{VERT}})
        .ajouterElement(-1, 0, {{GRIS}, {GRIS}})
        .ajouterElement(-1, -1,  {{GRIS}, {GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(14, "Ours", std::vector<int>{5, 11}, motifOurs));

    Motif motifAbeille("Abeille");
    motifAbeille.ajouterElement(0, 0, {{MARRON},{VERT}})
        .ajouterElement(1, 0, {{JAUNE}})
        .ajouterElement(0, -1,  {{JAUNE}})
        .ajouterElement(-1, -1,  {{JAUNE}});
    cartes.push_back(std::make_unique<CarteAnimal>(13, "Abeille", std::vector<int>{8, 18}, motifAbeille));

    Motif motifPanthereNoire("Panthère Noire");
    motifPanthereNoire.ajouterElement(-1, 0, {{MARRON},{VERT}})
        .ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-2, 0, {{MARRON},{VERT}});
    cartes.push_back(std::make_unique<CarteAnimal>(32, "Panthère Noire", std::vector<int>{5, 11}, motifPanthereNoire));

    Motif motifSinge("Singe");
    motifSinge.ajouterElement(0, 0, {{GRIS},{GRIS}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(-1, 0, {{BLEU}});
    cartes.push_back(std::make_unique<CarteAnimal>(24, "Singe", std::vector<int>{5, 11}, motifSinge));

    Motif motifRaie("Raie");
    motifRaie.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{GRIS}})
        .ajouterElement(-1, -1, {{GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(2, "Raie", std::vector<int>{4, 10, 16}, motifRaie));

    Motif motifLama("Lama");
    motifLama.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-1, 0, {{JAUNE}})
        .ajouterElement(-2, 0, {{GRIS},{GRIS}});
    cartes.push_back(std::make_unique<CarteAnimal>(28, "Lama", std::vector<int>{5, 12}, motifLama));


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

    // Lion
    Motif motifLion("Lion");
    motifLion.ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(1, 0, {{JAUNE}})
        .ajouterElement(-1, 0, {{MARRON}, {VERT}});

    auto espritLion = std::make_unique<CarteEsprit>(33, "Esprit Lion", std::vector<int>{2, 2, 10}, motifLion);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritLion->ajouterMotif(Motif("LionAdd1").ajouterElement(0, 0, {{JAUNE}}))

    .ajouterMotif(Motif("LionAdd2").ajouterElement(0, 0, {{JAUNE}})
                      .ajouterElement(1, 0, {{JAUNE}}))

    .ajouterMotif(Motif("LionAdd3").ajouterElement(0, 0, {{JAUNE}})
                      .ajouterElement(1, 0, {{JAUNE}})
                      .ajouterElement(0, -1, {{JAUNE}}));
    cartes.push_back(std::move(espritLion));

    // Libellule
    Motif motifLibellule("Libellule");
    motifLibellule.ajouterElement(0, 0, {{BLEU}})
               .ajouterElement(1, 0, {{MARRON}, {VERT}})
               .ajouterElement(-1, 0, {{MARRON}, {VERT}});

    auto espritLibellule = std::make_unique<CarteEsprit>(41, "Esprit Libellule", std::vector<int>{7}, motifLibellule);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritLibellule->ajouterMotif(Motif("LibelluleAdd1").ajouterElement(0, 0, {{BLEU}})
                                      .ajouterElement(1, 0, {{BLEU}}));
    cartes.push_back(std::move(espritLibellule));

    // Tortue
    Motif motifTortue("Tortue");
    motifTortue.ajouterElement(0, 0, {{BLEU}})
        .ajouterElement(1, 0, {{BLEU}})
        .ajouterElement(-1, 0, {{GRIS}, {GRIS}});

    auto espritTortue = std::make_unique<CarteEsprit>(42, "Esprit Tortue", std::vector<int>{2}, motifTortue);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritTortue->ajouterMotif(Motif("TortueAdd1").ajouterElement(0, 0, {{BLEU}}));
    cartes.push_back(std::move(espritTortue));

    // Papillon
    Motif motifPapillon("Papillon");
    motifPapillon.ajouterElement(-1, 0, {{BLEU}})
        .ajouterElement(-1, -1, {{BLEU}})
        .ajouterElement(0, 0, {{JAUNE}})
        .ajouterElement(-2, -1, {{JAUNE}});

    auto espritPapillon = std::make_unique<CarteEsprit>(34, "Esprit Papillon", std::vector<int>{5}, motifPapillon);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritPapillon->ajouterMotif(Motif("PapillonAdd1").ajouterElement(0, 0, {{JAUNE}}));
    cartes.push_back(std::move(espritPapillon));

    // Biche
    Motif motifBiche("Biche");
    motifBiche.ajouterElement(0, 0, {{MARRON}, {VERT}})
        .ajouterElement(1, 0, {{VERT}})
        .ajouterElement(-1, 0, {{MARRON},{MARRON},{VERT}});

    auto espritBiche = std::make_unique<CarteEsprit>(35, "Esprit Biche", std::vector<int>{4,4}, motifBiche);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritBiche->ajouterMotif(Motif("BicheAdd1").ajouterElement(0, 0, {{MARRON}, {VERT}}))
                .ajouterMotif(Motif("BicheAdd2").ajouterElement(0, 0, {{MARRON},{MARRON}, {VERT}}));
    cartes.push_back(std::move(espritBiche));

    // Hibou
    Motif motifHibou("Hibou");
    motifHibou.ajouterElement(0, 0, {{MARRON},{MARRON},{VERT}})
        .ajouterElement(-1, -1, {{VERT}})
        .ajouterElement(-1, 0, {{VERT}});

    auto espritHibou = std::make_unique<CarteEsprit>(36, "Esprit Hibou", std::vector<int>{3,3,1}, motifHibou);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritHibou->ajouterMotif(Motif("HibouAdd1").ajouterElement(0, 0, {{VERT}}))
        .ajouterMotif(Motif("HibouAdd2").ajouterElement(0, 0, {{MARRON}, {VERT}}))
        .ajouterMotif(Motif("HibouAdd3").ajouterElement(0, 0, {{MARRON}, {MARRON}, {VERT}}));
    cartes.push_back(std::move(espritHibou));

    // Chat Noir
    Motif motifChatNoir("Chat Noir");
    motifChatNoir.ajouterElement(0, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}})
        .ajouterElement(-1, 0, {{VERT}})
        .ajouterElement(-2, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}});

    auto espritChatNoir = std::make_unique<CarteEsprit>(37, "Esprit Chat Noir", std::vector<int>{4}, motifChatNoir);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritChatNoir->ajouterMotif(Motif("ChatNoirAdd1").ajouterElement(0, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}})
                                                      .ajouterElement(1, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}}));
    cartes.push_back(std::move(espritChatNoir));

    // Héron
    Motif motifHeron("Héron");
    motifHeron.ajouterElement(0, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}})
        .ajouterElement(-1, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}})
        .ajouterElement(-2, 0, {{JAUNE}});

    auto espritHeron = std::make_unique<CarteEsprit>(38, "Esprit Héron", std::vector<int>{6}, motifHeron);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritHeron->ajouterMotif(Motif("HeronAdd1").ajouterElement(0, 0, {{ROUGE, MARRON, GRIS}, {ROUGE}})
                                                .ajouterElement(0, -1, {{ROUGE, MARRON, GRIS}, {ROUGE}})
                                                .ajouterElement(1, -1, {{ROUGE, MARRON, GRIS}, {ROUGE}}));
    cartes.push_back(std::move(espritHeron));

    // Bouc
    Motif motifBouc("Bouc");
    motifBouc.ajouterElement(0, 0, {{GRIS},{GRIS},{GRIS}})
        .ajouterElement(-1, 0, {{GRIS}, {GRIS}});

    auto espritBouc = std::make_unique<CarteEsprit>(39, "Esprit Bouc", std::vector<int>{4,4}, motifBouc);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritBouc->ajouterMotif(Motif("BoucAdd1").ajouterElement(0, 0, {{GRIS}, {GRIS}}))
        .ajouterMotif(Motif("BoucAdd2").ajouterElement(0, 0, {{GRIS}, {GRIS}, {GRIS}}));
    cartes.push_back(std::move(espritBouc));

    // Marmotte
    Motif motifMarmotte("Marmotte");
    motifMarmotte.ajouterElement(0, 0, {{GRIS},{GRIS}})
        .ajouterElement(-1, -1, {{GRIS}})
        .ajouterElement(1, 0, {{GRIS}});

    auto espritMarmotte = std::make_unique<CarteEsprit>(40, "Esprit Marmotte", std::vector<int>{3,3,1}, motifMarmotte);
    // Ajout des motifs additionnels en haut a droite de la carte
    espritMarmotte->ajouterMotif(Motif("MarmotteAdd1").ajouterElement(0, 0, {{GRIS}}))
        .ajouterMotif(Motif("MarmotteAdd2").ajouterElement(0, 0, {{GRIS}, {GRIS}}))
        .ajouterMotif(Motif("MarmotteAdd3").ajouterElement(0, 0, {{GRIS}, {GRIS}, {GRIS}}));
    cartes.push_back(std::move(espritMarmotte));
    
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
