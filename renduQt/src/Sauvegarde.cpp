// ££££££ FICHIER ENTIEREMENT NOUVEAU ££££££
#include "Harmonies/Sauvegarde.h"
#include "Harmonies/Partie.h"
#include "Harmonies/Joueur.h"
#include "Harmonies/PlateauPersonnel.h"
#include "Harmonies/Case.h"
#include "Harmonies/Sac.h"
#include "Harmonies/Pioche.h"
#include "Harmonies/PlateauCentral.h"
#include "Harmonies/Carte.h"
#include <json.hpp>
#include <fstream>
#include <map>
#include <stdexcept>

using json = nlohmann::json;

namespace Harmonies {



static json serCase(const Case& c) {
    json j;
    j["x"] = c.getCoordonnee().x;
    j["y"] = c.getCoordonnee().y;
    json jetons = json::array();
    for (const auto& jeton : c.getJetons())
        jetons.push_back(static_cast<int>(jeton.getCouleur()));
    j["jetons"] = jetons;
    const Cube* cube = c.getOccupant();
    j["cube"] = cube ? static_cast<int>(cube->getType()) : -1;
    return j;
}

static json serCarteAnimal(const CarteAnimal* c) {
    if (!c) return nullptr;
    return {{"id", c->getId()}, {"cubesPlaces", c->getCubesPlaces()}};
}

static json serCarteEsprit(const CarteEsprit* c) {
    if (!c) return nullptr;
    return {{"id", c->getId()}, {"cubePlace", c->estCubePlace()}};
}

// Dictionnaires id → carte (pioche fraîche = toutes les cartes)
static std::map<int, std::unique_ptr<CarteAnimal>> buildDictAnimal() {
    PiocheAnimal p;
    std::map<int, std::unique_ptr<CarteAnimal>> dict;
    while (!p.estVide()) {
        auto c = p.piocherAnimal();
        dict[c->getId()] = std::move(c);
    }
    return dict;
}

static std::map<int, std::unique_ptr<CarteEsprit>> buildDictEsprit() {
    PiocheEsprit p;
    std::map<int, std::unique_ptr<CarteEsprit>> dict;
    while (!p.estVide()) {
        auto c = p.piocherEsprit();
        dict[c->getId()] = std::move(c);
    }
    return dict;
}

// Extraire une carte animal et restaurer son état via méthode publique
static std::unique_ptr<CarteAnimal> prendreAnimal(
    std::map<int, std::unique_ptr<CarteAnimal>>& dict, int id, int cubesPlaces)
{
    auto it = dict.find(id);
    if (it == dict.end())
        throw std::runtime_error("Carte animal inconnue id=" + std::to_string(id));
    auto carte = std::move(it->second);
    dict.erase(it);
    for (int i = 0; i < cubesPlaces; ++i)
        carte->placerCube();
    return carte;
}

// Extraire une carte esprit et restaurer son état via méthode publique
static std::unique_ptr<CarteEsprit> prendreEsprit(
    std::map<int, std::unique_ptr<CarteEsprit>>& dict, int id, bool cubePlace)
{
    auto it = dict.find(id);
    if (it == dict.end())
        throw std::runtime_error("Carte esprit inconnue id=" + std::to_string(id));
    auto carte = std::move(it->second);
    dict.erase(it);
    if (cubePlace) carte->placerCube();
    return carte;
}

// ═══════════════════════════════════════════════════
//   SAUVEGARDER
//   Accès aux membres privés autorisé ici car
//   Sauvegarde est friend de toutes les classes concernées
// ═══════════════════════════════════════════════════

void Sauvegarde::sauvegarder(const Partie& p, const std::string& chemin) {
    json j;
    j["version"]            = 1;
    j["indexJoueurActif"]   = p.indexJoueurActif;
    j["modeEspritActif"]    = p.modeEspritActif;
    j["aChoisiEmplacement"] = p.aChoisiEmplacement;
    j["aPiocheCarte"]       = p.aPiocheCarte;
    j["raisonFinPartie"]    = static_cast<int>(p.raisonFinPartie);

    // Sac (accès privé via friend Partie + friend Sac)
    json sacJ = json::array();
    for (const auto& jeton : p.sac.jetons)
        sacJ.push_back(static_cast<int>(jeton.getCouleur()));
    j["sac"] = sacJ;

    // Pioche Animal (accès privé via friend Pioche)
    json piocheAnimalJ = json::array();
    for (const auto& carte : p.piocheAnimal.cartes)
        piocheAnimalJ.push_back(carte->getId());
    j["piocheAnimal"] = piocheAnimalJ;

    // Pioche Esprit
    json piocheEspritJ = json::array();
    for (const auto& carte : p.piocheEsprit.cartes)
        piocheEspritJ.push_back(carte->getId());
    j["piocheEsprit"] = piocheEspritJ;

    // Plateau Central
    json pcJ;
    json empsJ = json::array();
    for (const auto& emp : p.plateauCentral.emplacements) {
        json eJ = json::array();
        for (const auto& jeton : emp.getJetons())
            eJ.push_back(static_cast<int>(jeton.getCouleur()));
        empsJ.push_back(eJ);
    }
    pcJ["emplacements"] = empsJ;

    json cvJ = json::array();
    for (const auto& carte : p.plateauCentral.cartesVisibles)
        cvJ.push_back(serCarteAnimal(static_cast<const CarteAnimal*>(carte.get())));
    pcJ["cartesVisibles"] = cvJ;
    j["plateauCentral"] = pcJ;

    // Joueurs (accès privé via friend Joueur + friend PlateauPersonnel + friend Case)
    json joueursJ = json::array();
    for (const auto& joueur : p.joueurs) {
        json jj;
        jj["nom"]   = joueur.nom;
        jj["score"] = joueur.scoreTotal;

        json plateauJ;
        plateauJ["facePlateau"] = std::string(1, joueur.plateau.facePlateau);
        json casesJ = json::array();
        for (const auto& [coord, cas] : joueur.plateau.grille)
            casesJ.push_back(serCase(cas));
        plateauJ["cases"] = casesJ;
        jj["plateau"] = plateauJ;

        json actives = json::array();
        for (const auto& c : joueur.cartesAnimalActives)
            actives.push_back(serCarteAnimal(static_cast<const CarteAnimal*>(c.get())));
        jj["cartesAnimalActives"] = actives;

        json defaussees = json::array();
        for (const auto& c : joueur.cartesAnimalDefaussees)
            defaussees.push_back(serCarteAnimal(static_cast<const CarteAnimal*>(c.get())));
        jj["cartesAnimalDefaussees"] = defaussees;

        jj["carteEsprit"] = serCarteEsprit(joueur.carteEsprit.get());

        json choixJ = json::array();
        for (const auto& c : joueur.choixEspritsInitiaux)
            choixJ.push_back(serCarteEsprit(static_cast<const CarteEsprit*>(c.get())));
        jj["choixEspritsInitiaux"] = choixJ;

        json jetonsJ = json::array();
        for (const auto& jeton : joueur.jetonsAPlacer)
            jetonsJ.push_back(static_cast<int>(jeton.getCouleur()));
        jj["jetonsAPlacer"] = jetonsJ;

        joueursJ.push_back(jj);
    }
    j["joueurs"] = joueursJ;

    std::ofstream f(chemin);
    if (!f.is_open())
        throw std::runtime_error("Impossible d'ouvrir: " + chemin);
    f << j.dump(2);
}

// ═══════════════════════════════════════════════════
//   CHARGER
//   Accès aux membres privés autorisé ici car
//   Sauvegarde est friend de toutes les classes concernées
// ═══════════════════════════════════════════════════

std::unique_ptr<Partie> Sauvegarde::charger(const std::string& chemin) {
    std::ifstream f(chemin);
    if (!f.is_open())
        throw std::runtime_error("Fichier introuvable: " + chemin);
    json j = json::parse(f);

    const json& joueursJ = j["joueurs"];
    int nbJoueurs = static_cast<int>(joueursJ.size());
    std::vector<std::string> noms;
    for (const auto& jj : joueursJ)
        noms.push_back(jj["nom"].get<std::string>());
    char facePlateau = joueursJ[0]["plateau"]["facePlateau"].get<std::string>()[0];
    bool espritActif = j["modeEspritActif"].get<bool>();

    auto partie = std::make_unique<Partie>(nbJoueurs, noms, facePlateau, espritActif);
    auto dictAnimal = buildDictAnimal();
    auto dictEsprit = buildDictEsprit();

    // ── État général ──
    partie->indexJoueurActif   = j["indexJoueurActif"].get<int>();
    partie->aChoisiEmplacement = j["aChoisiEmplacement"].get<bool>();
    partie->aPiocheCarte       = j["aPiocheCarte"].get<bool>();
    partie->raisonFinPartie    = static_cast<RaisonFinPartie>(j["raisonFinPartie"].get<int>());

    // ── Sac ──
    partie->sac.jetons.clear();
    for (int c : j["sac"])
        partie->sac.jetons.emplace_back(static_cast<CouleurJeton>(c));

    // ── Pioche Animal ──
    partie->piocheAnimal.cartes.clear();
    for (int id : j["piocheAnimal"])
        partie->piocheAnimal.cartes.push_back(std::move(dictAnimal.at(id)));

    // ── Pioche Esprit ──
    partie->piocheEsprit.cartes.clear();
    for (int id : j["piocheEsprit"])
        partie->piocheEsprit.cartes.push_back(std::move(dictEsprit.at(id)));

    // ── Plateau Central ──
    auto& emplacements = partie->plateauCentral.emplacements;
    for (auto& emp : emplacements) emp.vider();
    const auto& empsJ = j["plateauCentral"]["emplacements"];
    for (size_t i = 0; i < emplacements.size() && i < empsJ.size(); ++i)
        for (int c : empsJ[i])
            emplacements[i].ajouterJeton(Jeton(static_cast<CouleurJeton>(c)));

    partie->plateauCentral.cartesVisibles.clear();
    for (const auto& cv : j["plateauCentral"]["cartesVisibles"]) {
        auto carte = prendreAnimal(dictAnimal, cv["id"].get<int>(), cv["cubesPlaces"].get<int>());
        partie->plateauCentral.cartesVisibles.push_back(std::move(carte));
    }

    // ── Joueurs ──
    for (size_t i = 0; i < partie->joueurs.size() && i < joueursJ.size(); ++i) {
        auto& joueur = partie->joueurs[i];
        const auto& jj = joueursJ[i];

        joueur.scoreTotal = jj["score"].get<int>();

        // Plateau : vider chaque case puis restaurer
        for (auto& [coord, cas] : joueur.plateau.grille) {
            cas.jetons.clear();
            cas.occupant = std::nullopt;
        }
        for (const auto& caseJ : jj["plateau"]["cases"]) {
            Coordonnee coord{caseJ["x"].get<int>(), caseJ["y"].get<int>()};
            if (joueur.plateau.grille.count(coord)) {
                auto& cas = joueur.plateau.grille.at(coord);
                for (int c : caseJ["jetons"])
                    cas.jetons.emplace_back(static_cast<CouleurJeton>(c));
                int cube = caseJ["cube"].get<int>();
                cas.occupant = (cube >= 0)
                    ? std::optional<Cube>(Cube(static_cast<TypeCube>(cube)))
                    : std::nullopt;
            }
        }
        joueur.plateau.nbCasesVides = 0;
        for (const auto& [coord, cas] : joueur.plateau.grille)
            if (cas.estVide()) ++joueur.plateau.nbCasesVides;

        // Cartes animaux
        joueur.cartesAnimalActives.clear();
        for (const auto& ca : jj["cartesAnimalActives"])
            joueur.cartesAnimalActives.push_back(
                prendreAnimal(dictAnimal, ca["id"].get<int>(), ca["cubesPlaces"].get<int>()));

        joueur.cartesAnimalDefaussees.clear();
        for (const auto& ca : jj["cartesAnimalDefaussees"])
            joueur.cartesAnimalDefaussees.push_back(
                prendreAnimal(dictAnimal, ca["id"].get<int>(), ca["cubesPlaces"].get<int>()));

        // Carte esprit
        joueur.carteEsprit.reset();
        if (!jj["carteEsprit"].is_null())
            joueur.carteEsprit = prendreEsprit(dictEsprit,
                jj["carteEsprit"]["id"].get<int>(),
                jj["carteEsprit"]["cubePlace"].get<bool>());

        // Choix esprits initiaux
        joueur.choixEspritsInitiaux.clear();
        for (const auto& ce : jj["choixEspritsInitiaux"])
            joueur.choixEspritsInitiaux.push_back(
                prendreEsprit(dictEsprit, ce["id"].get<int>(), ce["cubePlace"].get<bool>()));

        // Jetons à placer ce tour
        std::vector<Jeton> jetonsAP;
        for (int c : jj["jetonsAPlacer"])
            jetonsAP.emplace_back(static_cast<CouleurJeton>(c));
        joueur.setJetonsAPlacer(jetonsAP);
    }

    return partie;
}

} // namespace Harmonies
/
