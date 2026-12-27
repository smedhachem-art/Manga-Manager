
#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>
#include "json.hpp"

#include "Personnage.h"

class Manga {
private:
    // Informations principales
    int id;
    std::string titre;
    int chapitres;
    double score;

    // Informations supplementaires
    std::string titreOriginal;
    std::vector<std::string> titresAlternatifs;
    std::string synopsis;
    std::vector<std::string> genres;
    std::string auteur;
    std::string datePublication;
    std::string statut;

    // Ressources multimedia
    std::string couverture;
    std::string bandeAnnonce;
    std::string bandeAnnonceUrl; // Nouveau : lien Internet
    std::string audio;

    // Personnages : structure provisoire avant l'etape 9
    std::vector<Personnage> personnages;

public:
    // Constructeur
    Manga(int i, const std::string& t, int c, double s);

    // Getters principaux
    int getId() const;
    std::string getTitre() const;
    int getChapitres() const;
    double getScore() const;

    // Setters principaux
    void setTitre(const std::string& t);
    void setChapitres(int c);
    void setScore(double s);

    // Getters des nouvelles informations
    std::string getTitreOriginal() const;
    const std::vector<std::string>& getTitresAlternatifs() const;
    std::string getSynopsis() const;
    const std::vector<std::string>& getGenres() const;
    std::string getAuteur() const;
    std::string getDatePublication() const;
    std::string getStatut() const;

    // Getters multimedia
    std::string getCouverture() const;
    std::string getBandeAnnonce() const;
    std::string getBandeAnnonceUrl() const; // Nouveau
    std::string getAudio() const;

    // Getter des personnages
    const std::vector<Personnage>& getPersonnages() const;

    // Setters des nouvelles informations
    void setTitreOriginal(const std::string& valeur);
    void setTitresAlternatifs(
        const std::vector<std::string>& valeurs);
    void setSynopsis(const std::string& valeur);
    void setGenres(const std::vector<std::string>& valeurs);
    void setAuteur(const std::string& valeur);
    void setDatePublication(const std::string& valeur);
    void setStatut(const std::string& valeur);

    // Setters multimedia
    void setCouverture(const std::string& chemin);
    void setBandeAnnonce(const std::string& chemin);
    void setBandeAnnonceUrl(const std::string& url); // Nouveau
    void setAudio(const std::string& chemin);

    // Setter des personnages
    void setPersonnages(const std::vector<Personnage>& personnages);
};

#endif
