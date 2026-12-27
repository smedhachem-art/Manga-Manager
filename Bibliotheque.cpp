#include "Bibliotheque.h"
#include "json.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <exception>
#include <limits>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <cctype>

using namespace std;
using json = nlohmann::json;
// Lire un champ texte facultatif
static string lireTexte(
    const json& objet, const string& cle) {

    if (objet.is_object() &&
        objet.contains(cle) &&
        objet.at(cle).is_string()) {

        return objet.at(cle).get<string>();
    }

    return "";
}

// Lire un tableau de textes facultatif
static vector<string> lireTableauTextes(
    const json& objet, const string& cle) {

    vector<string> resultat;

    if (objet.is_object() &&
        objet.contains(cle) &&
        objet.at(cle).is_array()) {

        for (const auto& element : objet.at(cle)) {
            if (element.is_string()) {
                resultat.push_back(element.get<string>());
            }
        }
    }

    return resultat;
}

// Convertir une chaine en minuscules
static string minuscules(string texte) {
    transform(texte.begin(), texte.end(), texte.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });

    return texte;
}

// Chargement et validation du fichier JSON
bool Bibliotheque::charger() {
    ifstream fichier("mangas.json");

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json\n";
        return false;
    }

    json document;

    try {
        fichier >> document;
    }
    catch (const json::parse_error& e) {
        cerr << "Erreur de syntaxe JSON : "
             << e.what() << "\n";
        return false;
    }

    fichier.close();

    if (!document.is_object() ||
        !document.contains("data") ||
        !document.at("data").is_array()) {

        cerr << "Erreur : tableau data absent ou invalide.\n";
        return false;
    }

    liste.clear();

    for (const auto& obj : document.at("data")) {
        string titre = "Inconnu";

        try {
            if (!obj.is_object()) {
                throw runtime_error("Objet manga invalide");
            }

            // Verification du titre
            if (!obj.contains("title") ||
                obj.at("title").is_null()) {
                throw runtime_error("Titre absent");
            }

            if (!obj.at("title").is_string()) {
                throw runtime_error("Type du titre invalide");
            }

            titre = obj.at("title").get<string>();

            if (titre.empty()) {
                throw runtime_error("Titre vide");
            }

            // Verification de l'identifiant
            if (!obj.contains("mal_id") ||
                obj.at("mal_id").is_null()) {
                throw runtime_error("Identifiant absent");
            }

            if (!obj.at("mal_id").is_number_integer()) {
                throw runtime_error(
                    "Type de l'identifiant invalide");
            }

            if (obj.at("mal_id") <= 0 ||
                obj.at("mal_id") > numeric_limits<int>::max()) {
                throw runtime_error("Identifiant invalide");
            }

            int id = obj.at("mal_id").get<int>();

            // Verification du nombre de chapitres
            int chapitres = -1;

            if (obj.contains("chapters") &&
                !obj.at("chapters").is_null()) {

                if (!obj.at("chapters").is_number_integer()) {
                    throw runtime_error(
                        "Type des chapitres invalide");
                }

                if (obj.at("chapters") < 0 ||
                    obj.at("chapters") >
                    numeric_limits<int>::max()) {

                    throw runtime_error(
                        "Nombre de chapitres invalide");
                }

                chapitres = obj.at("chapters").get<int>();
            }

            // Verification du score
            if (!obj.contains("score") ||
                obj.at("score").is_null()) {
                throw runtime_error("Score absent");
            }

            if (!obj.at("score").is_number()) {
                throw runtime_error("Type du score invalide");
            }

            double score = obj.at("score").get<double>();

            if (!isfinite(score) || score < 0 || score > 10) {
                throw runtime_error("Score invalide");
            }

            // Verification des identifiants en double
            if (rechercherParId(id) != nullptr) {
                throw runtime_error("Identifiant en double");
            }

            // Creation du manga avec les informations principales
Manga manga(id, titre, chapitres, score);

// Chargement des informations supplementaires
manga.setTitreOriginal(
    lireTexte(obj, "original_title"));

manga.setTitresAlternatifs(
    lireTableauTextes(obj, "alternative_titles"));

manga.setSynopsis(
    lireTexte(obj, "synopsis"));

manga.setGenres(
    lireTableauTextes(obj, "genres"));

manga.setAuteur(
    lireTexte(obj, "author"));

manga.setDatePublication(
    lireTexte(obj, "publication_date"));

manga.setStatut(
    lireTexte(obj, "status"));

// Chargement de l'objet multimedia
if (obj.contains("media") &&
    obj.at("media").is_object()) {

    const auto& media = obj.at("media");

    manga.setCouverture(
        lireTexte(media, "cover"));

    manga.setBandeAnnonce(
        lireTexte(media, "trailer"));
        // Chargement du lien Internet de la bande-annonce
manga.setBandeAnnonceUrl(
    lireTexte(media, "trailer_url"));

    manga.setAudio(
        lireTexte(media, "audio"));
}

// Chargement du tableau des personnages
if (obj.contains("characters") &&
    obj.at("characters").is_array()) {

    vector<Personnage> personnagesValides;

    for (const auto& personnage : obj.at("characters")) {

        if (!personnage.is_object()) {
            continue;
        }

        // Lecture du nom
        string nom = lireTexte(personnage, "name");

        if (nom.empty()) {
            continue;
        }

        // Lecture de l'identifiant
        int idPersonnage = 0;

        if (personnage.contains("id") &&
            personnage.at("id").is_number_integer()) {

            idPersonnage = personnage.at("id").get<int>();
        }

        // Creation de l'objet Personnage
        Personnage p(idPersonnage, nom);

        // Lecture de l'age facultatif
        if (personnage.contains("age") &&
            personnage.at("age").is_number_integer()) {

            int age = personnage.at("age").get<int>();

            if (age >= 0) {
                p.setAge(age);
            }
        }

        // Lecture de la taille facultative
        if (personnage.contains("height") &&
            personnage.at("height").is_number()) {

            double taille = personnage.at("height").get<double>();

            if (taille > 0) {
                p.setTaille(taille);
            }
        }

        // Lecture des autres caracteristiques
        p.setRole(lireTexte(personnage, "role"));
        p.setDescription(lireTexte(personnage, "description"));
        p.setCapacites(lireTableauTextes(personnage, "abilities"));
        p.setImage(lireTexte(personnage, "image"));

        // Ajout du personnage dans le vecteur
        personnagesValides.push_back(p);
    }

    manga.setPersonnages(personnagesValides);
}

// Ajout du manga enrichi dans la collection
liste.push_back(manga);
        }

        catch (const exception& e) {
            cerr << "Erreur de lecture du manga : "
                 << titre << " - " << e.what() << "\n";
        }
    }

    return true;
}

// Recuperer la collection originale
const vector<Manga>& Bibliotheque::getMangas() const {
    return liste;
}

// Recherche par identifiant avec find_if
const Manga* Bibliotheque::rechercherParId(int id) const {
    auto it = find_if(liste.begin(), liste.end(),
        [id](const Manga& manga) {
            return manga.getId() == id;
        });

    if (it != liste.end()) {
        return &(*it);
    }

    return nullptr;
}

// Recherche partielle par titre
// Sans distinction entre majuscules et minuscules
vector<Manga> Bibliotheque::rechercherParTitre(
    const string& titre) const {

    vector<Manga> resultats;
    string recherche = minuscules(titre);

    if (recherche.empty()) {
        return resultats;
    }

    for (const Manga& manga : liste) {
        string titreManga = minuscules(manga.getTitre());

        if (titreManga.find(recherche) != string::npos) {
            resultats.push_back(manga);
        }
    }

    return resultats;
}

// Tri sans modifier la collection originale
vector<Manga> Bibliotheque::trier(int choix) const {
    vector<Manga> copie = liste;

    switch (choix) {

        // Tri par identifiant croissant
        case 1:
            sort(copie.begin(), copie.end(),
                [](const Manga& a, const Manga& b) {
                    return a.getId() < b.getId();
                });
            break;

        // Tri par nombre de chapitres croissant
        case 2:
            sort(copie.begin(), copie.end(),
                [](const Manga& a, const Manga& b) {

                    int ca = a.getChapitres();
                    int cb = b.getChapitres();

                    // Les chapitres inconnus sont places a la fin
                    if (ca == -1 && cb != -1) {
                        return false;
                    }

                    if (ca != -1 && cb == -1) {
                        return true;
                    }

                    // Ordre secondaire par titre
                    if (ca == cb) {
                        return minuscules(a.getTitre()) <
                               minuscules(b.getTitre());
                    }

                    return ca < cb;
                });
            break;

        // Tri par score decroissant
        case 3:
            sort(copie.begin(), copie.end(),
                [](const Manga& a, const Manga& b) {

                    // En cas d'egalite, tri alphabetique
                    if (a.getScore() == b.getScore()) {
                        return minuscules(a.getTitre()) <
                               minuscules(b.getTitre());
                    }

                    return a.getScore() > b.getScore();
                });
            break;
    }

    return copie;
}

// Filtrage selon un score minimal
vector<Manga> Bibliotheque::filtrerParScore(
    double minimum) const {

    vector<Manga> resultats;

    for (const Manga& manga : liste) {
        if (manga.getScore() >= minimum) {
            resultats.push_back(manga);
        }
    }

    // Trier les resultats par score decroissant
    sort(resultats.begin(), resultats.end(),
        [](const Manga& a, const Manga& b) {

            if (a.getScore() == b.getScore()) {
                return minuscules(a.getTitre()) <
                       minuscules(b.getTitre());
            }

            return a.getScore() > b.getScore();
        });

    return resultats;
}

// Recuperer les cinq meilleurs mangas
vector<Manga> Bibliotheque::top5() const {
    vector<Manga> classement = trier(3);

    if (classement.size() > 5) {
        classement.erase(
            classement.begin() + 5,
            classement.end());
    }

    return classement;
}

// Ajouter un manga en memoire
bool Bibliotheque::ajouterManga(const Manga& manga) {
    if (manga.getId() <= 0 ||
        manga.getTitre().empty() ||
        manga.getChapitres() < -1 ||
        !isfinite(manga.getScore()) ||
        manga.getScore() < 0 ||
        manga.getScore() > 10) {

        return false;
    }

    if (rechercherParId(manga.getId()) != nullptr) {
        return false;
    }

    liste.push_back(manga);

    return true;
}

// Supprimer un manga en memoire
bool Bibliotheque::supprimerManga(int id) {
    auto it = find_if(liste.begin(), liste.end(),
        [id](const Manga& manga) {
            return manga.getId() == id;
        });

    if (it != liste.end()) {
        liste.erase(it);
        return true;
    }

    return false;
}