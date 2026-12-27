#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include <vector>
#include <string>
#include "Manga.h"

class Bibliotheque {
private:
    std::vector<Manga> liste;

public:
    bool charger();

    const std::vector<Manga>& getMangas() const;

    // Recherche
    const Manga* rechercherParId(int id) const;
    std::vector<Manga> rechercherParTitre(
        const std::string& titre) const;

    // Tri, filtrage et classement
    std::vector<Manga> trier(int choix) const;
    std::vector<Manga> filtrerParScore(double minimum) const;
    std::vector<Manga> top5() const;

    // Gestion des mangas
    bool ajouterManga(const Manga& manga);
    bool supprimerManga(int id);
};

#endif