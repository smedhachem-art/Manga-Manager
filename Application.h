#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include <string>
#include <vector>
#include "AudioService.h"
class Application {
private:
// Service de gestion du son
AudioService audioService;

// Menu de controle audio
void menuAudio(const Manga& manga);
void menuPersonnages(const Manga& manga);
void afficherFichePersonnage(const Personnage& personnage) const;

    Bibliotheque bibliotheque;
    bool afficherChapitres = true;

    // Affichage
    void afficher(const std::vector<Manga>& mangas) const;
    void afficherTrie(int choix) const;

    // Menu principal
    void afficherMenu() const;
    void traiterChoixUtilisateur(int choix);
    void menu();

    // Validation des saisies
    int lireChoix(int minimum, int maximum);
    double lireScore();

    // Sous-menus
    void menuRecherche();
    void menuTri();
    void menuGestion();
    void menuParametres();
    void menuMultimedia(const Manga& manga);
    void ouvrirMedia(const std::string& chemin, bool image) const;
// Ouverture d'une bande-annonce en ligne
void ouvrirLien(const std::string& url) const;
    // Fonctionnalites
    void afficherTous() const;
    void afficherTop5() const;
    void rechercherParId();
    void rechercherParTitre();
    void filtrerParScore();
    void consulterDetails();

    // Gestion
    void ajouterManga();
    void modifierManga();
    void supprimerManga();

public:
    int executer();
};

#endif
