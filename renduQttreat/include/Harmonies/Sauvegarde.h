// ££££££ FICHIER ENTIEREMENT NOUVEAU ££££££
#pragma once
#include <string>
#include <memory>

namespace Harmonies {

class Partie;

class Sauvegarde {
public:
    // Sauvegarde la partie dans un fichier JSON
    static void sauvegarder(const Partie& partie, const std::string& chemin);

    // Charge une partie depuis un fichier JSON (retourne un nouveau Partie)
    static std::unique_ptr<Partie> charger(const std::string& chemin);
};

} // namespace Harmonies
// ££££££ FICHIER ENTIEREMENT NOUVEAU ££££££
