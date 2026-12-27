#include "AudioService.h"

#include <iostream>
#include <filesystem>

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <mmsystem.h>

using namespace std;

// Destructeur : liberation des ressources
AudioService::~AudioService() {
    fermer();
}

// Execution d'une commande MCI
bool AudioService::executerCommande(
    const wstring& commande) const {

    MCIERROR erreur = mciSendStringW(
        commande.c_str(), nullptr, 0, nullptr
    );

    if (erreur != 0) {
        wchar_t message[256] = {};

        mciGetErrorStringW(erreur, message, 256);

        wcerr << L"Erreur audio : "
              << message << endl;

        return false;
    }

    return true;
}

// Chargement d'une piste audio
bool AudioService::charger(const string& chemin) {

    fermer();

    if (chemin.empty()) {
        cout << "Aucune piste audio disponible.\n";
        return false;
    }

    try {
        namespace fs = filesystem;

        fs::path relatif = fs::u8path(chemin);

        if (relatif.has_root_path()) {
            cout << "Chemin audio non autorise.\n";
            return false;
        }

        fs::path dossier = fs::canonical("assets/audio");
        fs::path fichier = fs::weakly_canonical(relatif);

        fs::path verification =
            fichier.lexically_relative(dossier);

        if (verification.empty() ||
            verification.has_root_path() ||
            *verification.begin() == "..") {

            cout << "Chemin audio non autorise.\n";
            return false;
        }

        if (!fs::is_regular_file(fichier)) {
            cout << "Fichier audio introuvable.\n";
            return false;
        }

        wstring commande =
            L"open \"" + fichier.wstring() +
            L"\" type mpegvideo alias manga_audio";

        charge = executerCommande(commande);

        if (!charge) {
            return false;
        }

        if (!appliquerVolume()) {
            fermer();
            return false;
        }

        cout << "Piste audio chargee.\n";

        return true;

    } catch (const exception& e) {

        cout << "Erreur de chargement audio : "
             << e.what() << endl;

        return false;
    }
}

// Lecture depuis le debut
bool AudioService::lire() {

    if (!active) {
        cout << "Le son est desactive.\n";
        return false;
    }

    if (!charge) {
        cout << "Aucune piste chargee.\n";
        return false;
    }

    return executerCommande(
        L"play manga_audio from 0"
    );
}

// Mise en pause
bool AudioService::pause() {

    if (!charge || getEtat() != "Lecture") {
        cout << "Aucune lecture en cours.\n";
        return false;
    }

    return executerCommande(L"pause manga_audio");
}

// Reprise apres une pause
bool AudioService::reprendre() {

    if (!active || !charge ||
        getEtat() != "Pause") {

        cout << "Reprise impossible.\n";
        return false;
    }

    return executerCommande(L"resume manga_audio");
}

// Arret et retour au debut
bool AudioService::arreter() {

    if (!charge) {
        cout << "Aucune piste chargee.\n";
        return false;
    }

    if (!executerCommande(L"stop manga_audio")) {
        return false;
    }

    return executerCommande(
        L"seek manga_audio to start"
    );
}

// Liberation de la piste
void AudioService::fermer() {

    if (charge) {
        executerCommande(L"close manga_audio");
        charge = false;
    }
}

// Activation ou desactivation du son
void AudioService::setActive(bool valeur) {

    active = valeur;

    if (!active && charge) {
        arreter();
    }
}

bool AudioService::estActive() const {
    return active;
}

// Calcul et application du volume effectif
bool AudioService::appliquerVolume() const {

    if (!charge) {
        return true;
    }

    // MCI utilise une echelle de 0 a 1000
    int volumeEffectif =
        volumeGlobal * volumePiste / 10;

    wstring commande =
        L"setaudio manga_audio volume to " +
        to_wstring(volumeEffectif);

    return executerCommande(commande);
}

// Modification du volume global
bool AudioService::setVolumeGlobal(int volume) {

    if (volume < 0 || volume > 100) {
        cout << "Volume invalide : 0 a 100.\n";
        return false;
    }

    int ancien = volumeGlobal;
    volumeGlobal = volume;

    if (!appliquerVolume()) {
        volumeGlobal = ancien;
        return false;
    }

    return true;
}

// Modification du volume de la piste
bool AudioService::setVolumePiste(int volume) {

    if (volume < 0 || volume > 100) {
        cout << "Volume invalide : 0 a 100.\n";
        return false;
    }

    int ancien = volumePiste;
    volumePiste = volume;

    if (!appliquerVolume()) {
        volumePiste = ancien;
        return false;
    }

    return true;
}

// Getters
int AudioService::getVolumeGlobal() const {
    return volumeGlobal;
}

int AudioService::getVolumePiste() const {
    return volumePiste;
}

// Recuperation de l'etat reel du lecteur
string AudioService::getEtat() const {

    if (!charge) {
        return "Non charge";
    }

    wchar_t resultat[128] = {};

    MCIERROR erreur = mciSendStringW(
        L"status manga_audio mode",
        resultat,
        128,
        nullptr
    );

    if (erreur != 0) {
        return "Erreur";
    }

    wstring etat = resultat;

    if (etat == L"playing") {
        return "Lecture";
    }

    if (etat == L"paused") {
        return "Pause";
    }

    if (etat == L"stopped") {
        return "Arret";
    }

    return "Autre";
}