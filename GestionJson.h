#ifndef GESTION_JSON_H
#define GESTION_JSON_H

#include "json.hpp"
#include <QFile>
#include <QSaveFile>
#include <QLockFile>
#include <QDir>
#include <QString>
#include <QByteArray>
#include <set>
#include <limits>
#include <cmath>
#include <stdexcept>

// Service de persistance : conserve les champs JSON que l'interface ne modifie pas.
// Une transaction contient une copie de l'original et un document modifiable.
class GestionJson {
public:
    using Json = nlohmann::json;
    Json document;

    bool charger(QString& erreur) {
        chemin_ = QDir::current().absoluteFilePath("mangas.json");
        if (!lire(chemin_, original_, erreur)) return false;
        try {
            document = Json::parse(original_.constData(), original_.constData() + original_.size());
            valider(document, false);
            // Migration des anciennes fiches : uniquement des IDs manquants.
            // Elle reste en memoire jusqu'a la prochaine operation sauvegardee.
            normaliserIdentifiants(document);
            valider(document, true);
            return true;
        } catch (const std::exception& e) {
            erreur = QString("JSON invalide : ") + QString::fromUtf8(e.what());
            return false;
        }
    }

    Json* manga(int id) {
        for (auto& entree : document.at("data"))
            if (entree.at("mal_id") == id) return &entree;
        return nullptr;
    }

    bool sauvegarder(QString& erreur) {
        QByteArray nouveau;
        try {
            valider(document, true);
            const std::string texte = document.dump(4) + "\n";
            nouveau = QByteArray::fromStdString(texte);
            // Verification de la serialisation avant toute ecriture.
            valider(Json::parse(texte), true);
        } catch (const std::exception& e) {
            erreur = QString("Donnees invalides : ") + QString::fromUtf8(e.what());
            return false;
        }

        // Evite que deux instances de Manga Manager sauvegardent simultanement.
        QLockFile verrou(chemin_ + ".lock");
        if (!verrou.tryLock(0)) {
            erreur = "Sauvegarde occupee ou dossier non accessible. Reessayez.";
            return false;
        }
        QByteArray actuel;
        if (!lire(chemin_, actuel, erreur)) return false;
        if (actuel != original_) {
            erreur = "Le JSON a change depuis l'ouverture du formulaire. Fermez-le et redemarrez Manga Manager.";
            return false;
        }
        if (nouveau == original_) return true;

        // QSaveFile ecrit dans un fichier temporaire, puis le remplace atomiquement.
        // directWriteFallback=false : jamais d'ecriture directe risquee sur l'original.
        if (!ecrire(chemin_ + ".bak", original_, erreur)) {
            erreur = "Sauvegarde de secours impossible : " + erreur;
            return false;
        }
        if (!ecrire(chemin_, nouveau, erreur)) {
            erreur = "Ecriture impossible. L'ancien JSON est conserve. " + erreur;
            return false;
        }
        original_ = nouveau;
        return true;
    }

    static bool entierPositif(const Json& v) {
        return v.is_number_integer() && v >= 1 &&
            v <= std::numeric_limits<int>::max();
    }

private:
    QString chemin_;
    QByteArray original_;

    static bool lire(const QString& chemin, QByteArray& contenu, QString& erreur) {
        QFile fichier(chemin);
        if (!fichier.open(QIODevice::ReadOnly)) {
            erreur = fichier.errorString();
            return false;
        }
        contenu = fichier.readAll();
        if (fichier.error() != QFileDevice::NoError) {
            erreur = fichier.errorString();
            return false;
        }
        return true;
    }

    static bool ecrire(const QString& chemin, const QByteArray& contenu, QString& erreur) {
        QSaveFile fichier(chemin);
        fichier.setDirectWriteFallback(false);
        if (!fichier.open(QIODevice::WriteOnly)) {
            erreur = fichier.errorString();
            return false;
        }
        if (fichier.write(contenu) != contenu.size()) {
            erreur = fichier.errorString();
            fichier.cancelWriting();
            return false;
        }
        if (!fichier.commit()) {
            erreur = fichier.errorString();
            return false;
        }
        return true;
    }

    static void normaliserIdentifiants(Json& doc) {
        for (auto& m : doc.at("data")) {
            if (!m.contains("characters") || !m.at("characters").is_array()) continue;
            auto& personnes = m["characters"];
            std::set<int> utilises;
            for (const auto& p : personnes)
                if (p.contains("id") && entierPositif(p.at("id")))
                    utilises.insert(p.at("id").get<int>());
            int candidat = 1;
            for (auto& p : personnes) {
                if (p.contains("id") && entierPositif(p.at("id"))) continue;
                while (utilises.count(candidat)) {
                    if (candidat == std::numeric_limits<int>::max())
                        throw std::runtime_error("Aucun identifiant de personnage disponible.");
                    ++candidat;
                }
                p["id"] = candidat;
                utilises.insert(candidat);
            }
        }
    }

    static void valider(const Json& doc, bool exigerIdPersonnage) {
        if (!doc.is_object() || !doc.contains("data") || !doc.at("data").is_array())
            throw std::runtime_error("Tableau data absent.");
        std::set<int> ids;
        for (const auto& m : doc.at("data")) {
            if (!m.is_object() || !m.contains("mal_id") || !entierPositif(m.at("mal_id")))
                throw std::runtime_error("Identifiant manga invalide.");
            if (!ids.insert(m.at("mal_id").get<int>()).second)
                throw std::runtime_error("Identifiant manga en double.");
            if (!m.contains("title") || !m.at("title").is_string() ||
                QString::fromStdString(m.at("title").get<std::string>()).trimmed().isEmpty())
                throw std::runtime_error("Titre manga vide ou invalide.");
            if (!m.contains("score") || !m.at("score").is_number())
                throw std::runtime_error("Score absent ou invalide.");
            double score = m.at("score").get<double>();
            if (!std::isfinite(score) || score < 0 || score > 10)
                throw std::runtime_error("Score hors limites.");
            if (m.contains("chapters") && !m.at("chapters").is_null()) {
                const auto& c = m.at("chapters");
                if (!c.is_number_integer() || c < 0 || c > std::numeric_limits<int>::max())
                    throw std::runtime_error("Nombre de chapitres invalide.");
            }
            if (m.contains("characters") && m.at("characters").is_array()) {
                std::set<int> personnages;
                for (const auto& p : m.at("characters")) {
                    if (!p.is_object() || !p.contains("name") || !p.at("name").is_string() ||
                        QString::fromStdString(p.at("name").get<std::string>()).trimmed().isEmpty())
                        throw std::runtime_error("Nom de personnage invalide.");
                    // Les anciennes fiches peuvent ne pas encore avoir d'ID.
                    if (!p.contains("id") || p.at("id").is_null() || p.at("id") == 0) {
                        if (exigerIdPersonnage)
                            throw std::runtime_error("Identifiant de personnage manquant.");
                        continue;
                    }
                    if (!entierPositif(p.at("id")) ||
                        !personnages.insert(p.at("id").get<int>()).second)
                        throw std::runtime_error("Identifiant de personnage invalide ou en double.");
                }
            }
        }
    }
};

#endif
