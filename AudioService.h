#ifndef AUDIOSERVICE_H
#define AUDIOSERVICE_H

#include <string>

class AudioService {
private:
    bool active = true;
    bool charge = false;

    int volumeGlobal = 70;
    int volumePiste = 100;

    // Executer une commande multimedia Windows
    bool executerCommande(const std::wstring& commande) const;

    // Appliquer le volume effectif
    bool appliquerVolume() const;

public:
    AudioService() = default;
    ~AudioService();

    // Gestion de la piste audio
    bool charger(const std::string& chemin);
    bool lire();
    bool pause();
    bool reprendre();
    bool arreter();
    void fermer();

    // Activation et desactivation du son
    void setActive(bool valeur);
    bool estActive() const;

    // Gestion du volume
    bool setVolumeGlobal(int volume);
    bool setVolumePiste(int volume);

    int getVolumeGlobal() const;
    int getVolumePiste() const;

    // Etat de la lecture
    std::string getEtat() const;
};

#endif