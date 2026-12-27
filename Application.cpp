#include "Application.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <filesystem>
#include <cstdint>
#include <exception>
#include <cctype>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>

using namespace std;

// Lancement de l'application
int Application::executer() {
    if (!bibliotheque.charger()) {
        return 1;
    }

    menu();

    return 0;
}

// Lecture et validation d'un entier
int Application::lireChoix(int minimum, int maximum) {
    string ligne;
    int choix;
    char reste;

    while (true) {
        cout << "Votre choix : ";

        if (!getline(cin, ligne)) {
            return -1;
        }

        stringstream flux(ligne);

        if (!(flux >> choix) || (flux >> reste)) {
            cout << "Erreur : veuillez saisir un nombre entier !\n";
            continue;
        }

        if (choix < minimum || choix > maximum) {
            cout << "Choix invalide !\n";
            continue;
        }

        return choix;
    }
}

// Lecture et validation d'un score
double Application::lireScore() {
    string ligne;
    double score;
    char reste;

    while (true) {
        cout << "Score minimal (0 a 10) : ";

        if (!getline(cin, ligne)) {
            return -1;
        }

        // Accepter la virgule et le point decimal
        replace(ligne.begin(), ligne.end(), ',', '.');

        stringstream flux(ligne);

        if (!(flux >> score) ||
            (flux >> reste) ||
            !isfinite(score)) {

            cout << "Erreur : score invalide !\n";
            continue;
        }

        if (score < 0 || score > 10) {
            cout << "Le score doit etre compris entre 0 et 10.\n";
            continue;
        }

        return score;
    }
}

// Affichage du menu principal
void Application::afficherMenu() const {
    cout << "\n========================================\n";
    cout << "            MANGA MANAGER\n";
    cout << "========================================\n";
    cout << "1. Afficher tous les mangas\n";
    cout << "2. Rechercher un manga\n";
    cout << "3. Top 5\n";
    cout << "4. Trier les mangas\n";
    cout << "5. Consulter les details\n";
    cout << "6. Ajouter / modifier / supprimer\n";
    cout << "7. Filtrer par score minimal\n";
    cout << "9. Parametres\n";
    cout << "0. Quitter\n";
    cout << "========================================\n";
}

// Traitement du choix utilisateur
void Application::traiterChoixUtilisateur(int choix) {
    switch (choix) {
        case 1: afficherTous(); break;
        case 2: menuRecherche(); break;
        case 3: afficherTop5(); break;
        case 4: menuTri(); break;
        case 5: consulterDetails(); break;
        case 6: menuGestion(); break;
        case 7: filtrerParScore(); break;
        case 9: menuParametres(); break;

        case 0:
            cout << "Au revoir !\n";
            break;

        default:
            cout << "Choix invalide !\n";
    }
}

// Boucle principale
void Application::menu() {
    int choix;

    do {
        afficherMenu();

        choix = lireChoix(0, 9);

        if (choix == -1) {
            return;
        }

        traiterChoixUtilisateur(choix);

    } while (choix != 0);
}

// Affichage d'une collection de mangas
void Application::afficher(
    const vector<Manga>& mangas) const {

    if (mangas.empty()) {
        cout << "\nAucun manga trouve.\n";
        cout << "Total affiche : 0 mangas.\n";
        return;
    }

    cout << "\n";

    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre";

    if (afficherChapitres) {
        cout << setw(10) << "Chap.";
    }

    cout << "Score\n";

    cout << string(afficherChapitres ? 66 : 56, '-')
         << "\n";

    for (const auto& m : mangas) {
        string titreAffiche =
            (m.getTitre().size() > 35)
            ? m.getTitre().substr(0, 32) + "..."
            : m.getTitre();

        cout << left
             << setw(8) << m.getId()
             << setw(38) << titreAffiche;

        if (afficherChapitres) {
            cout << setw(10)
                 << (m.getChapitres() < 0
                     ? string("?")
                     : to_string(m.getChapitres()));
        }

        cout << fixed << setprecision(2)
             << m.getScore() << "\n";
    }

    cout << "\nTotal affiche : "
         << mangas.size() << " mangas.\n";
}

// Affichage general
void Application::afficherTous() const {
    cout << "\n--- LISTE DES MANGAS ---\n";

    afficher(bibliotheque.getMangas());
}

// Affichage apres un tri
void Application::afficherTrie(int choix) const {
    afficher(bibliotheque.trier(choix));
}

// Sous-menu de recherche
void Application::menuRecherche() {
    int choix;

    do {
        cout << "\n========== RECHERCHE ==========\n";
        cout << "1. Rechercher par identifiant\n";
        cout << "2. Rechercher par titre\n";
        cout << "0. Retour au menu principal\n";

        choix = lireChoix(0, 2);

        switch (choix) {
            case 1: rechercherParId(); break;
            case 2: rechercherParTitre(); break;
        }

    } while (choix != 0 && choix != -1);
}

// Recherche par identifiant
void Application::rechercherParId() {
    cout << "\nSaisir l'identifiant du manga.\n";

    int id = lireChoix(1, numeric_limits<int>::max());

    if (id == -1) {
        return;
    }

    const Manga* manga = bibliotheque.rechercherParId(id);

    if (manga != nullptr) {
        vector<Manga> resultat;
        resultat.push_back(*manga);

        afficher(resultat);
    }
    else {
        cout << "Aucun manga trouve.\n";
    }
}

// Recherche par titre
void Application::rechercherParTitre() {
    string titre;

    cout << "\nSaisir le titre ou une partie du titre : ";

    if (!getline(cin, titre)) {
        return;
    }

    // Refuser une recherche vide ou uniquement des espaces
    if (titre.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Erreur : le titre ne peut pas etre vide.\n";
        return;
    }

    vector<Manga> resultats =
        bibliotheque.rechercherParTitre(titre);

    cout << "\n--- RESULTATS DE LA RECHERCHE ---\n";

    afficher(resultats);
}

// Affichage des cinq meilleurs mangas
void Application::afficherTop5() const {
    cout << "\n========== TOP 5 ==========\n";

    afficher(bibliotheque.top5());
}

// Sous-menu de tri
void Application::menuTri() {
    int choix;

    do {
        cout << "\n========== TRI ==========\n";
        cout << "1. Trier par identifiant\n";
        cout << "2. Trier par nombre de chapitres\n";
        cout << "3. Trier par score\n";
        cout << "0. Retour au menu principal\n";

        choix = lireChoix(0, 3);

        switch (choix) {
            case 1:
                cout << "\n--- Tri par ID ---\n";
                afficherTrie(1);
                break;

            case 2:
                cout << "\n--- Tri par chapitres ---\n";
                afficherTrie(2);
                break;

            case 3:
                cout << "\n--- Tri par score ---\n";
                afficherTrie(3);
                break;
        }

    } while (choix != 0 && choix != -1);
}

// Filtrage selon un score minimal
void Application::filtrerParScore() {
    cout << "\n========== FILTRAGE ==========\n";

    double minimum = lireScore();

    if (minimum == -1) {
        return;
    }

    vector<Manga> resultats =
        bibliotheque.filtrerParScore(minimum);

    cout << "\n--- Mangas avec un score superieur "
         << "ou egal a "
         << fixed << setprecision(2)
         << minimum << " ---\n";

    afficher(resultats);
}

// Consultation des details d'un manga
void Application::consulterDetails() {
    cout << "\n========== DETAILS ==========\n";
    cout << "Saisir l'identifiant du manga.\n";

    int id = lireChoix(1, numeric_limits<int>::max());

    if (id == -1) {
        return;
    }

    const Manga* manga = bibliotheque.rechercherParId(id);

    if (manga == nullptr) {
        cout << "Aucun manga trouve.\n";
        return;
    }

    // Afficher une valeur par defaut si le texte est vide
    auto afficherTexte = [](const string& valeur) {
        return valeur.empty() ? string("Non renseigne") : valeur;
    };

    cout << "\n========================================\n";
    cout << "             FICHE MANGA\n";
    cout << "========================================\n";

    cout << "ID : " << manga->getId() << "\n";
    cout << "Titre : " << manga->getTitre() << "\n";

    cout << "Titre original : "
         << afficherTexte(manga->getTitreOriginal()) << "\n";

    // Un seul titre alternatif, selectionne dans le JSON.
    cout << "Titres alternatifs : ";
    if (manga->getTitresAlternatifs().empty()) {
        cout << "Non renseigne";
    } else {
        cout << manga->getTitresAlternatifs().front();
    }

    cout << "\nAuteur : "
         << afficherTexte(manga->getAuteur()) << "\n";

    cout << "Date de publication : "
         << afficherTexte(manga->getDatePublication()) << "\n";

    cout << "Statut : "
         << afficherTexte(manga->getStatut()) << "\n";

    cout << "Chapitres : "
         << (manga->getChapitres() < 0
             ? string("Inconnu")
             : to_string(manga->getChapitres()))
         << "\n";

    cout << "Score : "
         << fixed << setprecision(2)
         << manga->getScore() << "/10\n";

    // Affichage des genres
    cout << "\n--- GENRES ---\n";

    if (manga->getGenres().empty()) {
        cout << "Non renseigne\n";
    }
    else {
        // Afficher au maximum trois genres, sans modifier le JSON.
        const auto& genres = manga->getGenres();
        size_t limite = min(genres.size(), size_t(3));
        for (size_t i = 0; i < limite; ++i) {
            cout << "- " << genres[i] << "\n";
        }
        
    }

    // Affichage du synopsis
    cout << "\n--- SYNOPSIS ---\n";
    cout << afficherTexte(manga->getSynopsis()) << "\n";

    // Informations multimedia
    cout << "\n--- MULTIMEDIA ---\n";

    cout << "Couverture : "
         << afficherTexte(manga->getCouverture()) << "\n";

    cout << "Bande-annonce : "
         << afficherTexte(manga->getBandeAnnonce()) << "\n";
cout << "Bande-annonce en ligne : "
     << afficherTexte(manga->getBandeAnnonceUrl()) << "\n";
    cout << "Audio : "
         << afficherTexte(manga->getAudio()) << "\n";

    // Nombre de personnages enregistres
    cout << "\n--- PERSONNAGES ---\n";

    cout << "Nombre de personnages enregistres : "
         << manga->getPersonnages().size() << "\n";

    cout << "========================================\n";
    menuMultimedia(*manga);
}

// Sous-menu multimedia du manga selectionne (etape 7)
void Application::menuMultimedia(const Manga& manga) {
    while (true) {
        cout << "\n========== MULTIMEDIA ==========\n";
        cout << "Manga : " << manga.getTitre() << "\n";
        cout << "1. Afficher la couverture\n";
        cout << "2. Visionner la bande-annonce\n";
        cout << "3. Gestion du son\n";
        cout << "4. Consulter les personnages\n";
        cout << "0. Retour au menu principal\n";

       int choix = lireChoix(0, 4);

        if (choix == 0 || choix == -1) return;

        if (choix == 1) {
            ouvrirMedia(manga.getCouverture(), true);
        }

        if (choix == 2) {

            // Recuperer le chemin local et le lien Internet
            string chemin = manga.getBandeAnnonce();
            string url = manga.getBandeAnnonceUrl();

            error_code erreur;

            // Priorite au fichier video local
            if (!chemin.empty() &&
                filesystem::is_regular_file(
                    filesystem::u8path(chemin), erreur)) {

                ouvrirMedia(chemin, false);
            }

            // Solution de repli : bande-annonce en ligne
            else if (!url.empty()) {
                cout << "Video locale absente.\n";
                cout << "Ouverture de la bande-annonce en ligne...\n";

                ouvrirLien(url);
            }
            else {
                cout << "Aucune bande-annonce disponible.\n";
            }
        }

        // Acces au menu audio
        if (choix == 3) {
            menuAudio(manga);
        }
        if (choix == 4) {
    menuPersonnages(manga);
}
    }
}

// Verifier et ouvrir un fichier local avec son application Windows.
void Application::ouvrirMedia(const string& chemin, bool image) const {
    namespace fs = std::filesystem;
    if (chemin.empty()) {
        cout << "Aucune ressource renseignee pour ce manga.\n";
        return;
    }

    try {
        fs::path relatif = fs::u8path(chemin);
        if (relatif.has_root_path()) {
            cout << "Erreur : un chemin relatif est attendu.\n";
            return;
        }
        // Restreindre l'ouverture au dossier multimedia approprie.
        fs::path dossier = fs::canonical(image ? "assets/images" : "assets/videos");
        fs::path fichier = fs::weakly_canonical(relatif);
        fs::path sousChemin = fichier.lexically_relative(dossier);
        if (sousChemin.empty() || sousChemin.has_root_path() ||
            *sousChemin.begin() == "..") {
            cout << "Erreur : chemin hors du dossier multimedia autorise.\n";
            return;
        }
        if (!fs::is_regular_file(fichier)) {
            cout << "Erreur : fichier introuvable : " << chemin << "\n";
            return;
        }

        // Refuser les extensions qui ne correspondent pas au media attendu.
        string extension = fichier.extension().u8string();
        transform(extension.begin(), extension.end(), extension.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
        bool valide = image
            ? (extension == ".jpg" || extension == ".jpeg" || extension == ".png" || extension == ".webp")
            : (extension == ".mp4" || extension == ".avi" || extension == ".mkv" || extension == ".wmv" || extension == ".webm");
        if (!valide) {
            cout << "Erreur : format multimedia non autorise.\n";
            return;
        }

        // ShellExecuteW ouvre le fichier sans construire de commande shell.
        HINSTANCE resultat = ShellExecuteW(nullptr, L"open", fichier.c_str(),
                                           nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<std::intptr_t>(resultat) <= 32) {
            cout << "Erreur : impossible d'ouvrir le media. Verifiez le lecteur Windows.\n";
            return;
        }
        cout << "Demande d'ouverture envoyee. Revenez au terminal apres consultation.\n";
    } catch (const std::exception& e) {
        cout << "Erreur multimedia : " << e.what() << "\n";
    }
}

// Sous-menu de gestion
void Application::menuGestion() {
    int choix;

    do {
        cout << "\n========== GESTION ==========\n";
        cout << "1. Ajouter un manga\n";
        cout << "2. Modifier un manga\n";
        cout << "3. Supprimer un manga\n";
        cout << "0. Retour au menu principal\n";

        choix = lireChoix(0, 3);

        switch (choix) {
            case 1: ajouterManga(); break;
            case 2: modifierManga(); break;
            case 3: supprimerManga(); break;
        }

    } while (choix != 0 && choix != -1);
}

// Fonctionnalites prevues pour l'etape 12
void Application::ajouterManga() {
    cout << "\nL'ajout interactif sera developpe a l'etape 12.\n";
}

void Application::modifierManga() {
    cout << "\nLa modification interactive sera developpee a l'etape 12.\n";
}

void Application::supprimerManga() {
    cout << "\nLa suppression interactive sera developpee a l'etape 12.\n";
}

// Sous-menu des parametres
void Application::menuParametres() {
    int choix;

    do {
        cout << "\n========== PARAMETRES ==========\n";

        cout << "Affichage des chapitres : "
             << (afficherChapitres ? "Active" : "Desactive")
             << "\n\n";

        cout << "1. Afficher les chapitres\n";
        cout << "2. Masquer les chapitres\n";
        cout << "0. Retour au menu principal\n";

        choix = lireChoix(0, 2);

        switch (choix) {
            case 1:
                afficherChapitres = true;
                cout << "Affichage des chapitres active.\n";
                break;

            case 2:
                afficherChapitres = false;
                cout << "Affichage des chapitres desactive.\n";
                break;
        }

    } while (choix != 0 && choix != -1);
}
// Ouvrir une bande-annonce officielle dans le navigateur
void Application::ouvrirLien(const string& url) const {

    // Autoriser uniquement les liens HTTPS de Glénat
    // et de YouTube
    if (url.rfind("https://www.glenat.com/", 0) != 0 &&
        url.rfind("https://www.youtube.com/", 0) != 0 &&
        url.rfind("https://youtu.be/", 0) != 0) {

        cout << "Erreur : lien Internet non autorise.\n";
        return;
    }

    // Refuser les espaces et caracteres non ASCII
    for (unsigned char c : url) {
        if (c <= 32 || c >= 127) {
            cout << "Erreur : lien Internet invalide.\n";
            return;
        }
    }

    // Conversion du lien pour ShellExecuteW
    wstring lien(url.begin(), url.end());

    // Ouvrir le navigateur sans utiliser system()
    HINSTANCE resultat = ShellExecuteW(
        nullptr,
        L"open",
        lien.c_str(),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );

    if (reinterpret_cast<intptr_t>(resultat) <= 32) {
        cout << "Erreur : impossible d'ouvrir le lien.\n";
        return;
    }

    cout << "Demande d'ouverture envoyee au navigateur.\n";
    cout << "Revenez au terminal apres consultation.\n";
}
// Menu de gestion du son
void Application::menuAudio(const Manga& manga) {

    audioService.charger(manga.getAudio());

    while (true) {

        cout << "\n========== MENU AUDIO ==========\n";
        cout << "Manga : " << manga.getTitre() << "\n";

        cout << "Son : "
             << (audioService.estActive()
                 ? "Active" : "Desactive") << "\n";

        cout << "Etat : "
             << audioService.getEtat() << "\n";

        cout << "Volume global : "
             << audioService.getVolumeGlobal() << "%\n";

        cout << "Volume piste : "
             << audioService.getVolumePiste() << "%\n";

        cout << "\n1. Lecture\n";
        cout << "2. Pause\n";
        cout << "3. Reprendre\n";
        cout << "4. Arreter\n";
        cout << "5. Activer / Desactiver le son\n";
        cout << "6. Modifier le volume global\n";
        cout << "7. Modifier le volume de la piste\n";
        cout << "0. Retour\n";

        int choix = lireChoix(0, 7);

        switch (choix) {

            case 1:
                audioService.lire();
                break;

            case 2:
                audioService.pause();
                break;

            case 3:
                audioService.reprendre();
                break;

            case 4:
                audioService.arreter();
                break;

            case 5:
                audioService.setActive(
                    !audioService.estActive()
                );
                break;

            case 6: {
                cout << "Nouveau volume global (0 a 100)\n";
                int volume = lireChoix(0, 100);

                if (volume != -1) {
                    audioService.setVolumeGlobal(volume);
                }
                break;
            }

            case 7: {
                cout << "Nouveau volume piste (0 a 100)\n";
                int volume = lireChoix(0, 100);

                if (volume != -1) {
                    audioService.setVolumePiste(volume);
                }
                break;
            }

            case -1:
            case 0:
                audioService.fermer();
                return;

            default:
                cout << "Choix invalide.\n";
        }
    }
}
// ==================== MENU PERSONNAGES ====================

void Application::menuPersonnages(const Manga& manga) {

    const auto& personnages = manga.getPersonnages();

    if (personnages.empty()) {
        cout << "\nAucun personnage renseigne.\n";
        return;
    }

    while (true) {

        cout << "\n========== PERSONNAGES ==========\n";
        cout << "Manga : " << manga.getTitre() << "\n\n";

        // Affichage de la liste des personnages
        for (size_t i = 0; i < personnages.size(); i++) {
            cout << i + 1 << ". "
                 << personnages[i].getNom() << "\n";
        }

        cout << "0. Retour\n";

        int choix = lireChoix(
            0, static_cast<int>(personnages.size())
        );

        if (choix == 0 || choix == -1) {
            return;
        }

        // Affichage du personnage selectionne
        afficherFichePersonnage(personnages[choix - 1]);
    }
}

// ==================== FICHE PERSONNAGE ====================

void Application::afficherFichePersonnage(
    const Personnage& personnage) const {

    auto afficherTexte = [](const string& texte) {
        return texte.empty() ? string("Non renseigne") : texte;
    };

    cout << "\n========================================\n";
    cout << "           FICHE PERSONNAGE\n";
    cout << "========================================\n";

    cout << "ID : ";
    if (personnage.getId() > 0) {
        cout << personnage.getId();
    } else {
        cout << "Non renseigne";
    }

    cout << "\nNom : " << personnage.getNom() << "\n";

    // Age facultatif
    cout << "Age : ";

    if (personnage.getAge().has_value()) {
        cout << personnage.getAge().value() << " ans\n";
    } else {
        cout << "Inconnu\n";
    }

    // Taille facultative
    cout << "Taille : ";

    if (personnage.getTaille().has_value()) {
        cout << personnage.getTaille().value() << " cm\n";
    } else {
        cout << "Inconnue\n";
    }

    cout << "Role : "
         << afficherTexte(personnage.getRole()) << "\n";

    cout << "\n--- DESCRIPTION ---\n";
    cout << afficherTexte(personnage.getDescription()) << "\n";

    cout << "\n--- CAPACITES ---\n";

    if (personnage.getCapacites().empty()) {
        cout << "Non renseignees\n";
    } else {
        for (const auto& capacite : personnage.getCapacites()) {
            cout << "- " << capacite << "\n";
        }
    }

    cout << "\n--- IMAGE ---\n";
    cout << afficherTexte(personnage.getImage()) << "\n";

    cout << "========================================\n";
}