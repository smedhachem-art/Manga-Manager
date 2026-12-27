#include "Manga.h"
#include <stdexcept>
#include <cmath>

// Constructeur
Manga::Manga(int i, const std::string& t, int c, double s)
    : id(i), titre(t), chapitres(c), score(s) {}

// Getters principaux
int Manga::getId() const {
    return id;
}

std::string Manga::getTitre() const {
    return titre;
}

int Manga::getChapitres() const {
    return chapitres;
}

double Manga::getScore() const {
    return score;
}

// Setters principaux avec validation
void Manga::setTitre(const std::string& t) {
    if (t.empty()) {
        throw std::invalid_argument("Titre vide");
    }

    titre = t;
}

void Manga::setChapitres(int c) {
    if (c < -1) {
        throw std::invalid_argument(
            "Nombre de chapitres invalide");
    }

    chapitres = c;
}

void Manga::setScore(double s) {
    if (!std::isfinite(s) || s < 0 || s > 10) {
        throw std::invalid_argument("Score invalide");
    }

    score = s;
}

// Getters des nouvelles informations
std::string Manga::getTitreOriginal() const {
    return titreOriginal;
}

const std::vector<std::string>&
Manga::getTitresAlternatifs() const {
    return titresAlternatifs;
}

std::string Manga::getSynopsis() const {
    return synopsis;
}

const std::vector<std::string>& Manga::getGenres() const {
    return genres;
}

std::string Manga::getAuteur() const {
    return auteur;
}

std::string Manga::getDatePublication() const {
    return datePublication;
}

std::string Manga::getStatut() const {
    return statut;
}

// Getters multimedia
std::string Manga::getCouverture() const {
    return couverture;
}

std::string Manga::getBandeAnnonce() const {
    return bandeAnnonce;
}
// Recuperer le lien Internet de la bande-annonce
std::string Manga::getBandeAnnonceUrl() const {
    return bandeAnnonceUrl;
}

std::string Manga::getAudio() const {
    return audio;
}

// Getter des personnages
const std::vector<Personnage>& Manga::getPersonnages() const {
    return personnages;
}
// Setters des nouvelles informations
void Manga::setTitreOriginal(const std::string& valeur) {
    titreOriginal = valeur;
}

void Manga::setTitresAlternatifs(
    const std::vector<std::string>& valeurs) {

    titresAlternatifs = valeurs;
}

void Manga::setSynopsis(const std::string& valeur) {
    synopsis = valeur;
}

void Manga::setGenres(
    const std::vector<std::string>& valeurs) {

    genres = valeurs;
}

void Manga::setAuteur(const std::string& valeur) {
    auteur = valeur;
}

void Manga::setDatePublication(const std::string& valeur) {
    datePublication = valeur;
}

void Manga::setStatut(const std::string& valeur) {
    statut = valeur;
}

// Setters multimedia
void Manga::setCouverture(const std::string& chemin) {
    couverture = chemin;
}

void Manga::setBandeAnnonce(const std::string& chemin) {
    bandeAnnonce = chemin;
}
// Enregistrer le lien Internet de la bande-annonce
void Manga::setBandeAnnonceUrl(const std::string& url) {
    bandeAnnonceUrl = url;
}

void Manga::setAudio(const std::string& chemin) {
    audio = chemin;
}

// Setter des personnages
void Manga::setPersonnages(const std::vector<Personnage>& personnages) {
    this->personnages = personnages;
}