#include <QApplication>
#include <algorithm>
#include <cstddef>
#include <utility>
#include <limits>
#include <set>
#include <QDir>
#include <QTimer>
#include <QPainter>
#include <QSizePolicy>
#include <QGridLayout>
#include <QSignalBlocker>
#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QLineEdit>
#include <QPixmap>
#include <QShortcut>
#include <QKeySequence>
#include <QMessageBox>
#include <QComboBox>
#include <QIcon>
#include <QSize>

#include <QDialog>
#include <QTextBrowser>
#include <QScrollArea>
#include <QFormLayout>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QColor>
#include <QStringList>
#include <QStackedWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QDoubleSpinBox>
#include <QAbstractItemView>

#include "AudioService.h"





#include "Bibliotheque.h"
#include "GestionJson.h"
#include <QSpinBox>
#include <QPlainTextEdit>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QVariant>
// Afficher une valeur inconnue si le texte est vide
QString texteOuInconnu(const std::string& valeur) {

    if (valeur.empty()) {
        return "Inconnu";
    }

    return QString::fromStdString(valeur);
}

// Transformer une liste de textes en QString
QString listeTextes(
    const std::vector<std::string>& valeurs
) {

    QStringList liste;

    for (const auto& valeur : valeurs) {
        liste << QString::fromStdString(valeur);
    }

    return liste.isEmpty()
        ? QString("Inconnu")
        : liste.join(", ");
}

// Afficher la fiche detaillee d'un manga
void afficherFicheManga(
    const Manga& manga,
    QWidget* parent
) {

    QDialog fiche(parent);

    fiche.setWindowTitle(
        QString::fromStdString(manga.getTitre())
    );

    fiche.resize(850, 650);

    QVBoxLayout* disposition =
        new QVBoxLayout(&fiche);

    // Titre du manga
    QLabel* titre = new QLabel(
        QString::fromStdString(manga.getTitre())
    );

    titre->setWordWrap(true);

    titre->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #b69af5;"
    );

    disposition->addWidget(titre);

    // Zone de defilement
    QScrollArea* defilement = new QScrollArea;

    defilement->setWidgetResizable(true);

    QWidget* contenu = new QWidget;

    QVBoxLayout* zone =
        new QVBoxLayout(contenu);

    QHBoxLayout* presentation =
        new QHBoxLayout;

    // Couverture
    QLabel* couverture = new QLabel;

    couverture->setFixedSize(200, 300);
    couverture->setAlignment(Qt::AlignCenter);

    QPixmap image(
        QString::fromStdString(
            manga.getCouverture()
        )
    );

    if (!image.isNull()) {

        couverture->setPixmap(
            image.scaled(
                200, 300,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );

    } else {

        couverture->setText(
            "Couverture\nindisponible"
        );

        couverture->setStyleSheet(
            "background-color: #353945;"
            "border-radius: 8px;"
        );
    }

    presentation->addWidget(
        couverture, 0, Qt::AlignTop
    );

    // Informations generales
    QFormLayout* informations =
        new QFormLayout;

    auto ajouterInformation =
        [&](const QString& nom,
            const QString& valeur) {

        QLabel* texte = new QLabel(valeur);

        texte->setWordWrap(true);

        texte->setTextFormat(Qt::PlainText);

        texte->setTextInteractionFlags(
            Qt::TextSelectableByMouse
        );

        informations->addRow(nom, texte);
    };

    ajouterInformation(
        "Identifiant :",
        QString::number(manga.getId())
    );

    ajouterInformation(
        "Titre original :",
        texteOuInconnu(manga.getTitreOriginal())
    );

    ajouterInformation(
        "Titre alternatif :",
        listeTextes(manga.getTitresAlternatifs())
    );

    ajouterInformation(
        "Auteur :",
        texteOuInconnu(manga.getAuteur())
    );

    ajouterInformation(
        "Chapitres :",
        manga.getChapitres() < 0
            ? QString("Inconnu")
            : QString::number(manga.getChapitres())
    );

    ajouterInformation(
        "Score :",
        QString::number(manga.getScore(), 'f', 2)
        + " / 10"
    );

    ajouterInformation(
        "Genres :",
        listeTextes(std::vector<std::string>(manga.getGenres().begin(),
            manga.getGenres().begin() + std::min<std::size_t>(3, manga.getGenres().size())))
    );

    ajouterInformation(
        "Publication :",
        texteOuInconnu(manga.getDatePublication())
    );

    ajouterInformation(
        "Statut :",
        texteOuInconnu(manga.getStatut())
    );

    presentation->addLayout(informations, 1);

    zone->addLayout(presentation);

    // Synopsis
    QLabel* titreSynopsis =
        new QLabel("Synopsis");

    titreSynopsis->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        "color: #b69af5;"
        "padding-top: 15px;"
    );

    zone->addWidget(titreSynopsis);

    QLabel* synopsis = new QLabel(
        texteOuInconnu(manga.getSynopsis())
    );

    synopsis->setWordWrap(true);
    synopsis->setTextFormat(Qt::PlainText);

    zone->addWidget(synopsis);

    // Liste des personnages
    QLabel* titrePersonnages =
        new QLabel("Personnages");

    titrePersonnages->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        "color: #b69af5;"
        "padding-top: 15px;"
    );

    zone->addWidget(titrePersonnages);

    const auto& personnages =
        manga.getPersonnages();

    if (personnages.empty()) {

        zone->addWidget(
            new QLabel("Aucun personnage renseigne.")
        );

    } else {

        for (const Personnage& personnage :
             personnages) {

            QPushButton* bouton =
                new QPushButton(
                    QString::fromStdString(
                        personnage.getNom()
                    )
                );

            zone->addWidget(bouton);

            // Ouverture de la fiche du personnage
            QObject::connect(
                bouton,
                &QPushButton::clicked,
                &fiche,
                [personnage, &fiche]() {

                    QString details;

                    details += "Identifiant : ";

                    details += personnage.getId() > 0
                        ? QString::number(personnage.getId())
                        : QString("Inconnu");

                    details += "\nAge : ";

                    details += personnage.getAge().has_value()
                        ? QString::number(
                            personnage.getAge().value()
                          ) + " ans"
                        : QString("Inconnu");

                    details += "\nTaille : ";

                    details += personnage.getTaille().has_value()
                        ? QString::number(
                            personnage.getTaille().value()
                          ) + " cm"
                        : QString("Inconnu");

                    details += "\nRole : "
                        + texteOuInconnu(
                            personnage.getRole()
                          );

                    details += "\n\nDescription :\n"
                        + texteOuInconnu(
                            personnage.getDescription()
                          );

                    details += "\n\nCapacites :\n"
                        + listeTextes(
                            personnage.getCapacites()
                          );

                    QMessageBox message(&fiche);

                    message.setWindowTitle(
                        QString::fromStdString(
                            personnage.getNom()
                        )
                    );

                    message.setTextFormat(Qt::PlainText);
                    message.setText(details);
                    message.exec();
                }
            );
        }
    }
// ==========================
// RESSOURCES MULTIMEDIAS
// ==========================

QLabel* titreMedia = new QLabel("Multimedia");

titreMedia->setStyleSheet(
    "font-size: 20px;"
    "font-weight: bold;"
    "color: #b69af5;"
    "padding-top: 15px;"
);

zone->addWidget(titreMedia);

// Bande-annonce
QPushButton* video =
    new QPushButton("Regarder la bande-annonce");

zone->addWidget(video);

QObject::connect(
    video, &QPushButton::clicked,
    &fiche,
    [&]() {

        QString chemin = QString::fromStdString(
            manga.getBandeAnnonce()
        );

        QString lien = QString::fromStdString(
            manga.getBandeAnnonceUrl()
        );

        bool ouvert = false;

        const QFileInfo fichier(chemin);
        const QString racine = QFileInfo("assets/videos").canonicalFilePath();
        const QString canon = fichier.canonicalFilePath();
        const QStringList extensions{"mp4", "avi", "mkv", "wmv", "webm"};
        if (QDir::isRelativePath(chemin) && fichier.isFile() &&
            !racine.isEmpty() && canon.startsWith(racine + "/", Qt::CaseInsensitive) &&
            extensions.contains(fichier.suffix().toLower())) {

            ouvert = QDesktopServices::openUrl(
                QUrl::fromLocalFile(
                    canon
                )
            );

        } else if (!lien.isEmpty()) {

            QUrl url(lien);

            if (url.isValid() &&
                url.scheme() == "https" &&
                QStringList{"www.glenat.com", "www.youtube.com", "youtu.be"}.contains(url.host())) {

                ouvert = QDesktopServices::openUrl(url);
            }
        }

        if (!ouvert) {
            QMessageBox::information(
                &fiche,
                "Bande-annonce",
                "Bande-annonce indisponible."
            );
        }
    }
);

// Service audio
AudioService audio;

bool audioDisponible = false;

if (!manga.getAudio().empty()) {
    audioDisponible = audio.charger(manga.getAudio());
}

QLabel* etatAudio = new QLabel(
    audioDisponible
        ? "Audio disponible"
        : "Aucune piste audio disponible"
);

zone->addWidget(etatAudio);

// Boutons de lecture
QHBoxLayout* commandes = new QHBoxLayout;

QPushButton* lecture = new QPushButton("Lecture");
QPushButton* pause = new QPushButton("Pause");
QPushButton* reprendre = new QPushButton("Reprendre");
QPushButton* arret = new QPushButton("Arret");

commandes->addWidget(lecture);
commandes->addWidget(pause);
commandes->addWidget(reprendre);
commandes->addWidget(arret);

zone->addLayout(commandes);

lecture->setEnabled(audioDisponible);
pause->setEnabled(audioDisponible);
reprendre->setEnabled(audioDisponible);
arret->setEnabled(audioDisponible);

// Actualisation de l'etat audio
auto actualiserAudio = [&]() {

    etatAudio->setText(
        "Etat : " +
        QString::fromStdString(audio.getEtat())
    );
};

QObject::connect(
    lecture, &QPushButton::clicked,
    &fiche,
    [&]() {
        audio.lire();
        actualiserAudio();
    }
);

QObject::connect(
    pause, &QPushButton::clicked,
    &fiche,
    [&]() {
        audio.pause();
        actualiserAudio();
    }
);

QObject::connect(
    reprendre, &QPushButton::clicked,
    &fiche,
    [&]() {
        audio.reprendre();
        actualiserAudio();
    }
);

QObject::connect(
    arret, &QPushButton::clicked,
    &fiche,
    [&]() {
        audio.arreter();
        actualiserAudio();
    }
);
// Activation et desactivation du son
QPushButton* activation =
    new QPushButton("Desactiver le son");

zone->addWidget(activation);

QObject::connect(
    activation, &QPushButton::clicked,
    &fiche,
    [&]() {

        audio.setActive(!audio.estActive());

        activation->setText(
            audio.estActive()
                ? "Desactiver le son"
                : "Activer le son"
        );

        lecture->setEnabled(
            audioDisponible && audio.estActive()
        );

        reprendre->setEnabled(
            audioDisponible && audio.estActive()
        );

        actualiserAudio();
    }
);

// Reglages du volume
QFormLayout* volumes = new QFormLayout;

QDoubleSpinBox* volumeGlobal = new QDoubleSpinBox;
QDoubleSpinBox* volumePiste = new QDoubleSpinBox;

volumeGlobal->setRange(0, 100);
volumeGlobal->setDecimals(0);
volumeGlobal->setSuffix(" %");
volumeGlobal->setValue(audio.getVolumeGlobal());

volumePiste->setRange(0, 100);
volumePiste->setDecimals(0);
volumePiste->setSuffix(" %");
volumePiste->setValue(audio.getVolumePiste());

volumes->addRow("Volume global :", volumeGlobal);
volumes->addRow("Volume de la piste :", volumePiste);

zone->addLayout(volumes);

QObject::connect(
    volumeGlobal,
    &QDoubleSpinBox::valueChanged,
    &fiche,
    [&](double valeur) {

        audio.setVolumeGlobal(
            static_cast<int>(valeur)
        );
    }
);

QObject::connect(
    volumePiste,
    &QDoubleSpinBox::valueChanged,
    &fiche,
    [&](double valeur) {

        audio.setVolumePiste(
            static_cast<int>(valeur)
        );
    }
);

activation->setEnabled(audioDisponible);
volumeGlobal->setEnabled(audioDisponible);
volumePiste->setEnabled(audioDisponible);
    // Actualiser aussi l'etat lorsque la piste se termine naturellement.
    QTimer* suiviAudio = new QTimer(&fiche);
    QObject::connect(suiviAudio, &QTimer::timeout, &fiche, [&]() {
        if (audioDisponible) {
            actualiserAudio();
        }
    });
    suiviAudio->start(250);
    zone->addStretch();

    defilement->setWidget(contenu);

    disposition->addWidget(defilement, 1);

    // Bouton de retour
    QPushButton* fermer =
        new QPushButton("Retour au catalogue");

    disposition->addWidget(fermer);

    QObject::connect(
        fermer,
        &QPushButton::clicked,
        &fiche,
        &QDialog::accept
    );

    fiche.exec();
    suiviAudio->stop();
    audio.fermer();
}
// ===================== ETAPE 12 : GESTION ET SAUVEGARDE =====================
using Json = GestionJson::Json;

static QString champTexte(const Json& obj, const char* cle) {
    if (obj.is_object() && obj.contains(cle) && obj.at(cle).is_string())
        return QString::fromStdString(obj.at(cle).get<std::string>());
    return {};
}

static QString champListe(const Json& obj, const char* cle, int limite = -1) {
    QStringList valeurs;
    if (obj.is_object() && obj.contains(cle) && obj.at(cle).is_array()) {
        for (const auto& v : obj.at(cle)) {
            if (v.is_string()) valeurs << QString::fromStdString(v.get<std::string>());
            if (limite >= 0 && valeurs.size() >= limite) break;
        }
    }
    return valeurs.join("; ");
}

static Json lireListe(const QString& texte) {
    Json valeurs = Json::array();
    for (const QString& v : texte.split(';', Qt::SkipEmptyParts)) {
        if (!v.trimmed().isEmpty()) valeurs.push_back(v.trimmed().toStdString());
    }
    return valeurs;
}

static void modifierTexte(Json& obj, const char* cle, const QString& texte) {
    // Un champ non modifie conserve sa valeur originale (meme null).
    if (obj.contains(cle) && champTexte(obj, cle) == texte) return;
    obj[cle] = texte.trimmed().isEmpty() ? Json(nullptr) : Json(texte.toStdString());
}

static int idDisponible(const Json& objets, const char* cle) {
    std::set<int> ids;
    int maximum = 0;
    for (const auto& obj : objets) {
        if (obj.is_object() && obj.contains(cle) && GestionJson::entierPositif(obj.at(cle))) {
            int id = obj.at(cle).get<int>();
            ids.insert(id);
            maximum = std::max(maximum, id);
        }
    }
    if (maximum < std::numeric_limits<int>::max()) return maximum + 1;
    int id = 1;
    while (ids.count(id)) ++id;
    return id;
}

// Formulaire defilant pour les petits ecrans.
class FormulaireGestion : public QDialog {
public:
    QFormLayout* champs;
    QDialogButtonBox* actions;

    FormulaireGestion(QWidget* parent, const QString& titre)
        : QDialog(parent) {
        setWindowTitle(titre);
        resize(650, 640);
        auto* disposition = new QVBoxLayout(this);
        auto* scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        auto* corps = new QWidget;
        champs = new QFormLayout(corps);
        champs->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        champs->setRowWrapPolicy(QFormLayout::WrapLongRows);
        scroll->setWidget(corps);
        disposition->addWidget(scroll, 1);
        actions = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
        actions->button(QDialogButtonBox::Save)->setText("Enregistrer");
        actions->button(QDialogButtonBox::Cancel)->setText("Annuler");
        disposition->addWidget(actions);
        connect(actions, &QDialogButtonBox::rejected, this, &QDialog::reject);
    }
    QLineEdit* ligne(const QString& nom, const QString& texte) {
        auto* champ = new QLineEdit(texte);
        champs->addRow(nom, champ);
        return champ;
    }
    QPlainTextEdit* texte(const QString& nom, const QString& valeur) {
        auto* champ = new QPlainTextEdit(valeur);
        champ->setMinimumHeight(95);
        champs->addRow(nom, champ);
        return champ;
    }
    QSpinBox* entier(const QString& nom, int mini, int maxi, int valeur) {
        auto* champ = new QSpinBox;
        champ->setRange(mini, maxi);
        champ->setValue(valeur);
        champs->addRow(nom, champ);
        return champ;
    }
    QDoubleSpinBox* decimal(const QString& nom, double mini, double maxi, double valeur) {
        auto* champ = new QDoubleSpinBox;
        champ->setRange(mini, maxi);
        champ->setDecimals(2);
        champ->setValue(valeur);
        champs->addRow(nom, champ);
        return champ;
    }
};

static bool editerManga(Json& m, GestionJson& gestion, bool ajout, QWidget* parent) {
    FormulaireGestion dialogue(parent, ajout ? "Ajouter un manga" : "Modifier un manga");
    const Json vide = Json::object();
    const Json& media = (m.contains("media") && m.at("media").is_object()) ? m.at("media") : vide;
    const int idInitial = ajout ? idDisponible(gestion.document.at("data"), "mal_id") : m.at("mal_id").get<int>();
    auto* id = dialogue.entier("Identifiant :", 1, std::numeric_limits<int>::max(), idInitial);
    id->setReadOnly(!ajout);
    auto* titre = dialogue.ligne("Titre * :", champTexte(m, "title"));
    auto* original = dialogue.ligne("Titre original :", champTexte(m, "original_title"));
    const QString altInitial = champListe(m, "alternative_titles", 1);
    auto* alternatif = dialogue.ligne("Titre alternatif :", altInitial);
    auto* auteur = dialogue.ligne("Auteur :", champTexte(m, "author"));
    auto* date = dialogue.ligne("Date de publication :", champTexte(m, "publication_date"));
    date->setPlaceholderText("AAAA ou AAAA-MM-JJ");
    auto* statut = dialogue.ligne("Statut :", champTexte(m, "status"));
    auto* chapitres = dialogue.entier("Chapitres :", -1, std::numeric_limits<int>::max(),
        m.contains("chapters") && m.at("chapters").is_number_integer() ? m.at("chapters").get<int>() : -1);
    chapitres->setSpecialValueText("Inconnu");
    auto* score = dialogue.decimal("Score / 10 :", 0, 10,
        m.contains("score") && m.at("score").is_number() ? m.at("score").get<double>() : 0);
    const QString genresInitiaux = champListe(m, "genres", 3);
    auto* genres = dialogue.ligne("Genres (3 max.) :", genresInitiaux);
    genres->setPlaceholderText("Action; Adventure; Fantasy");
    auto* synopsis = dialogue.texte("Synopsis :", champTexte(m, "synopsis"));
    auto* couverture = dialogue.ligne("Couverture :", champTexte(media, "cover"));
    couverture->setPlaceholderText("assets/images/couverture.jpg");
    auto* trailer = dialogue.ligne("Video locale :", champTexte(media, "trailer"));
    auto* url = dialogue.ligne("Video en ligne :", champTexte(media, "trailer_url"));
    auto* audio = dialogue.ligne("Audio :", champTexte(media, "audio"));

    QObject::connect(dialogue.actions, &QDialogButtonBox::accepted, &dialogue, [&]() {
        if (titre->text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialogue, "Saisie invalide", "Le titre est obligatoire.");
            return;
        }
        if (ajout && gestion.manga(id->value())) {
            QMessageBox::warning(&dialogue, "Identifiant en double", "Cet identifiant existe deja.");
            return;
        }
        Json listeGenres = lireListe(genres->text());
        Json listeAlternatifs = lireListe(alternatif->text());
        if (listeGenres.size() > 3 || listeAlternatifs.size() > 1) {
            QMessageBox::warning(&dialogue, "Saisie invalide", "Maximum : 3 genres et 1 titre alternatif.");
            return;
        }
        QUrl adresse(url->text().trimmed());
        if (!url->text().trimmed().isEmpty() &&
            (!adresse.isValid() || adresse.host().isEmpty() ||
             (adresse.scheme() != "http" && adresse.scheme() != "https"))) {
            QMessageBox::warning(&dialogue, "Lien invalide", "Saisissez une adresse http ou https.");
            return;
        }

        // Mise a jour de la copie en memoire, sans supprimer les champs de provenance.
        m["mal_id"] = id->value();
        m["title"] = titre->text().trimmed().toStdString();
        m["chapters"] = chapitres->value() < 0 ? Json(nullptr) : Json(chapitres->value());
        m["score"] = score->value();
        modifierTexte(m, "original_title", original->text());
        if (ajout || alternatif->text() != altInitial)
            m["alternative_titles"] = listeAlternatifs;
        modifierTexte(m, "author", auteur->text());
        modifierTexte(m, "publication_date", date->text());
        modifierTexte(m, "status", statut->text());
        if (ajout || genres->text() != genresInitiaux) m["genres"] = listeGenres;
        modifierTexte(m, "synopsis", synopsis->toPlainText());
        if (!m.contains("media") || !m.at("media").is_object()) m["media"] = Json::object();
        auto& ressources = m["media"];
        modifierTexte(ressources, "cover", couverture->text());
        modifierTexte(ressources, "trailer", trailer->text());
        modifierTexte(ressources, "trailer_url", url->text());
        modifierTexte(ressources, "audio", audio->text());
        if (ajout) m["characters"] = Json::array();
        dialogue.accept();
    });
    return dialogue.exec() == QDialog::Accepted;
}

static bool editerPersonnage(Json& p, const Json& personnages, bool ajout, QWidget* parent) {
    FormulaireGestion dialogue(parent, ajout ? "Ajouter un personnage" : "Modifier un personnage");
    auto* id = dialogue.entier("Identifiant :", 1, std::numeric_limits<int>::max(),
        ajout ? idDisponible(personnages, "id") : p.at("id").get<int>());
    id->setReadOnly(!ajout);
    auto* nom = dialogue.ligne("Nom * :", champTexte(p, "name"));
    auto* age = dialogue.entier("Age (ans) :", -1, std::numeric_limits<int>::max(),
        p.contains("age") && p.at("age").is_number_integer() ? p.at("age").get<int>() : -1);
    age->setSpecialValueText("Inconnu");
    auto* taille = dialogue.decimal("Taille (cm) :", 0, 100000,
        p.contains("height") && p.at("height").is_number() ? p.at("height").get<double>() : 0);
    taille->setSpecialValueText("Inconnue");
    auto* role = dialogue.ligne("Role :", champTexte(p, "role"));
    auto* description = dialogue.texte("Description :", champTexte(p, "description"));
    auto* capacites = dialogue.ligne("Capacites (separees par ;) :", champListe(p, "abilities"));
    auto* image = dialogue.ligne("Image locale :", champTexte(p, "image"));

    QObject::connect(dialogue.actions, &QDialogButtonBox::accepted, &dialogue, [&]() {
        if (nom->text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialogue, "Saisie invalide", "Le nom est obligatoire.");
            return;
        }
        if (ajout) {
            for (const auto& autre : personnages) {
                if (autre.contains("id") && autre.at("id") == id->value()) {
                    QMessageBox::warning(&dialogue, "Identifiant en double",
                        "Cet identifiant existe deja pour ce manga.");
                    return;
                }
            }
        }
        p["id"] = id->value();
        p["name"] = nom->text().trimmed().toStdString();
        p["age"] = age->value() < 0 ? Json(nullptr) : Json(age->value());
        p["height"] = taille->value() <= 0 ? Json(nullptr) : Json(taille->value());
        modifierTexte(p, "role", role->text());
        modifierTexte(p, "description", description->toPlainText());
        p["abilities"] = lireListe(capacites->text());
        modifierTexte(p, "image", image->text());
        dialogue.accept();
    });
    return dialogue.exec() == QDialog::Accepted;
}

static bool gererPersonnages(Json& manga, QWidget* parent) {
    // Copie de travail : le bouton Annuler conserve tous les anciens personnages.
    Json personnages = Json::array();
    if (manga.contains("characters") && manga.at("characters").is_array())
        personnages = manga.at("characters");
    const Json original = personnages;
    // Attribuer un ID local aux anciennes fiches qui n'en ont pas encore.
    for (auto& p : personnages) {
        if (!p.contains("id") || !GestionJson::entierPositif(p.at("id")))
            p["id"] = idDisponible(personnages, "id");
    }

    QDialog dialogue(parent);
    dialogue.setWindowTitle("Gerer les personnages - " + champTexte(manga, "title"));
    dialogue.resize(640, 470);
    auto* disposition = new QVBoxLayout(&dialogue);
    auto* info = new QLabel("Les identifiants des personnages sont uniques dans ce manga.");
    info->setWordWrap(true);
    disposition->addWidget(info);
    auto* liste = new QListWidget;
    disposition->addWidget(liste, 1);
    auto* outils = new QHBoxLayout;
    auto* ajouter = new QPushButton("Ajouter");
    auto* modifier = new QPushButton("Modifier");
    auto* supprimer = new QPushButton("Supprimer");
    outils->addWidget(ajouter);
    outils->addWidget(modifier);
    outils->addWidget(supprimer);
    disposition->addLayout(outils);
    auto* boutons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    boutons->button(QDialogButtonBox::Save)->setText("Enregistrer");
    boutons->button(QDialogButtonBox::Cancel)->setText("Annuler");
    disposition->addWidget(boutons);

    auto actualiser = [&]() {
        liste->clear();
        for (const auto& p : personnages)
            liste->addItem(QString::number(p.at("id").get<int>()) + " - " + champTexte(p, "name"));
        if (liste->count() > 0) liste->setCurrentRow(0);
        modifier->setEnabled(liste->count() > 0);
        supprimer->setEnabled(liste->count() > 0);
    };
    QObject::connect(ajouter, &QPushButton::clicked, &dialogue, [&]() {
        Json p = Json::object();
        if (editerPersonnage(p, personnages, true, &dialogue)) {
            personnages.push_back(p);
            actualiser();
            liste->setCurrentRow(liste->count() - 1);
        }
    });
    QObject::connect(modifier, &QPushButton::clicked, &dialogue, [&]() {
        int ligne = liste->currentRow();
        if (ligne < 0) return;
        if (editerPersonnage(personnages.at(static_cast<std::size_t>(ligne)),
                             personnages, false, &dialogue)) {
            actualiser();
            liste->setCurrentRow(ligne);
        }
    });
    QObject::connect(supprimer, &QPushButton::clicked, &dialogue, [&]() {
        int ligne = liste->currentRow();
        if (ligne < 0) return;
        if (QMessageBox::question(&dialogue, "Confirmer la suppression",
            "Supprimer " + champTexte(personnages.at(static_cast<std::size_t>(ligne)), "name") + " ?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        personnages.erase(personnages.begin() + ligne);
        actualiser();
    });
    QObject::connect(boutons, &QDialogButtonBox::accepted, &dialogue, &QDialog::accept);
    QObject::connect(boutons, &QDialogButtonBox::rejected, &dialogue, &QDialog::reject);
    actualiser();
    if (dialogue.exec() != QDialog::Accepted || personnages == original) return false;
    manga["characters"] = personnages;
    return true;
}


int main(int argc, char *argv[]) {

    QApplication app(argc, argv);

    // Chargement du catalogue
    Bibliotheque bibliotheque;

    if (!bibliotheque.charger()) {
        QMessageBox::critical(
            nullptr, "Erreur",
            "Impossible de charger mangas.json"
        );
        return 1;
    }

    // Fenetre principale
    QMainWindow fenetre;
    fenetre.setWindowTitle("Manga Manager");
    fenetre.resize(1250, 800);

    QWidget* central = new QWidget;
    QHBoxLayout* disposition = new QHBoxLayout(central);

    // Theme sombre
    app.setStyleSheet(R"(
        QWidget {
            background-color: #181a20;
            color: #eeeeee;
            font-family: Segoe UI;
            font-size: 14px;
        }

        QPushButton {
            background-color: #292c35;
            border: none;
            border-radius: 6px;
            padding: 12px;
            text-align: left;
        }

        QPushButton:disabled { color: #777985; }
        QPushButton:focus { border: 1px solid #b69af5; }
        QTableWidget { background: #181a20; alternate-background-color: #242630; gridline-color: #414654; }
        QHeaderView::section { background: #292c35; color: #eeeeee; padding: 6px; }
        QPushButton:hover {
            background-color: #414654;
        }

        QPushButton:pressed {
            background-color: #7952b3;
        }

        QLineEdit, QComboBox, QPlainTextEdit, QSpinBox, QDoubleSpinBox {
            background-color: #292c35;
            border: 1px solid #414654;
            border-radius: 6px;
            padding: 10px;
        }

        QListWidget {
            background-color: #181a20;
            border: none;
            outline: none;
        }

        QListWidget::item {
            border-radius: 8px;
            padding: 5px;
        }

        QListWidget::item:hover {
            background-color: #292c35;
        }

        QListWidget::item:selected {
            background-color: #7952b3;
        }

        QScrollBar:vertical {
            background: #181a20;
            width: 10px;
        }

        QScrollBar::handle:vertical {
            background: #555967;
            border-radius: 5px;
            min-height: 25px;
        }
    )");

    // ==========================
    // MENU LATERAL
    // ==========================

    QWidget* menu = new QWidget;
    menu->setFixedWidth(210);

    menu->setStyleSheet(
        "QWidget { background-color: #21232b; }"
    );

    QVBoxLayout* navigation = new QVBoxLayout(menu);

    QLabel* logo = new QLabel("MANGA\nMANAGER");

    logo->setAlignment(Qt::AlignCenter);

    logo->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #b69af5;"
        "padding: 20px;"
    );

    navigation->addWidget(logo);

    QPushButton* catalogue =
        new QPushButton("Catalogue");

    QPushButton* top5 =
        new QPushButton("Top 5");

    QPushButton* ajouter =
        new QPushButton("Ajouter un manga");

    QPushButton* modifier =
        new QPushButton("Modifier un manga");

    QPushButton* supprimer =
        new QPushButton("Supprimer un manga");

    QPushButton* personnages = new QPushButton("Gerer les personnages");

    QPushButton* parametres =
        new QPushButton("Parametres");

    QPushButton* quitter =
        new QPushButton("Quitter");

    navigation->addWidget(catalogue);
    navigation->addWidget(top5);
    navigation->addWidget(ajouter);
    navigation->addWidget(modifier);
    navigation->addWidget(supprimer);
    navigation->addWidget(personnages);
    navigation->addStretch();
    navigation->addWidget(parametres);
    navigation->addWidget(quitter);

    // Toutes les fonctions de gestion sont disponibles.
    top5->setEnabled(true);
    ajouter->setEnabled(true);
    modifier->setEnabled(true);
    supprimer->setEnabled(true);
    parametres->setEnabled(true);
    parametres->setText("Menu horizontal");

    disposition->addWidget(menu);

    // ==========================
    // CONTENU PRINCIPAL
    // ==========================

    QWidget* contenu = new QWidget;
    QVBoxLayout* zone = new QVBoxLayout(contenu);

    QLabel* titre = new QLabel("Ma bibliotheque");

    titre->setStyleSheet(
        "font-size: 30px;"
        "font-weight: bold;"
        "padding: 10px;"
    );

    zone->addWidget(titre);

    // Barre de recherche et tri
    QHBoxLayout* outils = new QHBoxLayout;

    QLineEdit* recherche = new QLineEdit;
    recherche->setPlaceholderText("Rechercher un manga...");

    QComboBox* tri = new QComboBox;

    tri->addItems({
        "Identifiant",
        "Nombre de chapitres",
        "Meilleur score"
    });

    outils->addWidget(recherche, 1);
    outils->addWidget(tri);
    // Filtre par score minimum
QLabel* labelScore = new QLabel("Score min. :");

QDoubleSpinBox* scoreMinimum = new QDoubleSpinBox;

scoreMinimum->setRange(0.0, 10.0);
scoreMinimum->setDecimals(2);
scoreMinimum->setSingleStep(0.1);
scoreMinimum->setValue(0.0);
scoreMinimum->setMinimumWidth(90);

outils->addWidget(labelScore);
outils->addWidget(scoreMinimum);
// Choix du mode d'affichage
QComboBox* modeAffichage = new QComboBox;

modeAffichage->addItem("Galerie");
modeAffichage->addItem("Tableau");

outils->addWidget(modeAffichage);

    // Deux rangees pour limiter la largeur minimale de la fenetre.
    outils->removeWidget(labelScore);
    outils->removeWidget(scoreMinimum);
    outils->removeWidget(modeAffichage);
    zone->addLayout(outils);
    QHBoxLayout* options = new QHBoxLayout;
    options->addWidget(labelScore);
    options->addWidget(scoreMinimum);
    options->addStretch();
    options->addWidget(modeAffichage);
    zone->addLayout(options);

    // ==========================
    // GALERIE DES MANGAS
    // ==========================

    QListWidget* galerie = new QListWidget;

    galerie->setViewMode(QListView::IconMode);
    galerie->setResizeMode(QListView::Adjust);
    galerie->setMovement(QListView::Static);
    galerie->setWrapping(true);
    galerie->setWordWrap(true);
    galerie->setSpacing(12);
    galerie->setIconSize(QSize(145, 205));
    galerie->setGridSize(QSize(180, 270));

    // Vue tabulaire et galerie partageant les memes resultats.
    QTableWidget* tableau = new QTableWidget;
    tableau->setColumnCount(4);
    tableau->setHorizontalHeaderLabels({"ID", "Titre", "Chapitres", "Score"});
    tableau->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableau->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableau->setSelectionMode(QAbstractItemView::SingleSelection);
    tableau->setAlternatingRowColors(true);
    tableau->verticalHeader()->hide();
    tableau->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    tableau->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    QStackedWidget* affichages = new QStackedWidget;
    affichages->addWidget(galerie);
    affichages->addWidget(tableau);
    zone->addWidget(affichages, 1);
    QObject::connect(modeAffichage, &QComboBox::currentIndexChanged,
                     affichages, &QStackedWidget::setCurrentIndex);

    QLabel* compteur = new QLabel;
    zone->addWidget(compteur);

    // Fonction de remplissage de la galerie
    auto afficherMangas =
        [&](const std::vector<Manga>& mangas) {

        galerie->clear();
        tableau->setRowCount(0);
        tableau->setRowCount(static_cast<int>(mangas.size()));
        int ligne = 0;

        for (const Manga& manga : mangas) {

            QString nom =
                QString::fromStdString(manga.getTitre());

            QString score =
                QString::number(manga.getScore(), 'f', 2);

            QListWidgetItem* element =
                new QListWidgetItem(nom + "\nScore : " + score);

            // Chargement de la couverture
            QPixmap image(
                QString::fromStdString(
                    manga.getCouverture()
                )
            );

            // Image de remplacement si couverture absente
            if (image.isNull()) {
                image = QPixmap(145, 205);
                image.fill(QColor("#353945"));
                QPainter peintre(&image);
                peintre.setPen(Qt::white);
                peintre.drawText(image.rect(), Qt::AlignCenter | Qt::TextWordWrap,
                                 "Couverture\nindisponible");
            }

            element->setIcon(
                QIcon(image.scaled(
                    145, 205,
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                ))
            );

            // Association de l'identifiant au manga
            element->setData(
                Qt::UserRole,
                manga.getId()
            );

            element->setToolTip(nom);

            element->setTextAlignment(Qt::AlignCenter);

            galerie->addItem(element);
            auto* celluleId = new QTableWidgetItem(QString::number(manga.getId()));
            celluleId->setData(Qt::UserRole, manga.getId());
            tableau->setItem(ligne, 0, celluleId);
            tableau->setItem(ligne, 1, new QTableWidgetItem(nom));
            tableau->setItem(ligne, 2, new QTableWidgetItem(
                manga.getChapitres() < 0 ? QString("Inconnu") : QString::number(manga.getChapitres())));
            tableau->setItem(ligne, 3, new QTableWidgetItem(score));
            ++ligne;
        }

        compteur->setText(
            QString("%1 manga(s) affiche(s)")
            .arg(static_cast<int>(mangas.size()))
        );
    };

    QObject::connect(tableau, &QTableWidget::cellActivated, &fenetre,
        [&](int ligne, int) {
            const auto* cellule = tableau->item(ligne, 0);
            if (!cellule) return;
            const Manga* manga = bibliotheque.rechercherParId(cellule->data(Qt::UserRole).toInt());
            if (manga) afficherFicheManga(*manga, &fenetre);
        });

    // Deux dispositions de navigation, sans recharger le catalogue.
    bool horizontal = false;
    QObject::connect(parametres, &QPushButton::clicked, &fenetre, [&]() {
        horizontal = !horizontal;
        disposition->setDirection(horizontal ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
        navigation->setDirection(horizontal ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
        if (horizontal) {
            menu->setMinimumWidth(0);
            menu->setMaximumWidth(QWIDGETSIZE_MAX);
            menu->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            logo->setText("MANGA MANAGER");
            logo->hide();
            ajouter->setText("Ajouter");
            modifier->setText("Modifier");
            supprimer->setText("Supprimer");
            personnages->setText("Personnages");
            parametres->setText("Menu vertical");
        } else {
            menu->setFixedWidth(210);
            menu->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
            logo->setText("MANGA\nMANAGER");
            logo->show();
            ajouter->setText("Ajouter un manga");
            modifier->setText("Modifier un manga");
            supprimer->setText("Supprimer un manga");
            personnages->setText("Gerer les personnages");
            parametres->setText("Menu horizontal");
        }
    });
    // Ouvrir la fiche du manga selectionne
QObject::connect(
    galerie,
    &QListWidget::itemActivated,
    &fenetre,
    [&](QListWidgetItem* element) {

        // Recuperation de l'identifiant
        int id = element->data(Qt::UserRole).toInt();

        // Recherche du manga dans la bibliotheque
        const Manga* manga =
            bibliotheque.rechercherParId(id);

        if (manga != nullptr) {

            afficherFicheManga(*manga, &fenetre);

        } else {

            QMessageBox::warning(
                &fenetre,
                "Erreur",
                "Manga introuvable."
            );
        }
    }
);

    disposition->addWidget(contenu, 1);

    fenetre.setCentralWidget(central);

    // ==========================
    // RECHERCHE ET TRI
    // ==========================
// Afficher les cinq mangas les mieux notes
QObject::connect(
    top5, &QPushButton::clicked,
    &fenetre,
    [&]() {

        const QSignalBlocker blocRecherche(recherche);
        const QSignalBlocker blocScore(scoreMinimum);
        const QSignalBlocker blocTri(tri);
        recherche->clear();
        scoreMinimum->setValue(0.0);
        tri->setCurrentIndex(2);
        titre->setText("Top 5 des meilleurs mangas");

        afficherMangas(bibliotheque.top5());
    }
);
    auto actualiser = [&]() {
        // Retour a l'affichage du catalogue
titre->setText("Ma bibliotheque");

        std::vector<Manga> mangas =
            bibliotheque.trier(tri->currentIndex() + 1);

        QString texte = recherche->text().trimmed();

        std::vector<Manga> resultats;

        for (const Manga& manga : mangas) {

            QString nom =
                QString::fromStdString(manga.getTitre());

          // Verifier si la recherche correspond a un identifiant
bool estIdentifiant = false;

int idRecherche = texte.toInt(&estIdentifiant);

// Recherche par ID exact ou par titre
if (texte.isEmpty() ||
    (estIdentifiant && manga.getId() == idRecherche) ||
    (!estIdentifiant &&
     nom.contains(texte, Qt::CaseInsensitive))) {

    // Ajouter uniquement les mangas respectant le score minimum
if (manga.getScore() >= scoreMinimum->value()) {
    resultats.push_back(manga);
}
}
        }

        afficherMangas(resultats);
    };
    // Actualiser la galerie lorsque le score minimum change
QObject::connect(
    scoreMinimum,
    &QDoubleSpinBox::valueChanged,
    &fenetre,
    [&](double) {
        actualiser();
    }
);

// Appliquer le tri initial au lancement
actualiser();

    QObject::connect(
        recherche, &QLineEdit::textChanged,
        [&]() {
            actualiser();
        }
    );

    QObject::connect(
        tri, &QComboBox::currentIndexChanged,
        [&]() {
            actualiser();
        }
    );

    QObject::connect(
        catalogue, &QPushButton::clicked,
        [&]() {
            const QSignalBlocker blocRecherche(recherche);
            const QSignalBlocker blocScore(scoreMinimum);
            recherche->clear();
            scoreMinimum->setValue(0.0);
            actualiser();
        }
    );

    // ========================== ETAPE 12 : CRUD ==========================
    // L'identifiant est celui de la ligne active, jamais l'indice du vecteur.
    // Sans selection, proposer un choix parmi tous les mangas.
    auto choisirManga = [&]() -> int {
        if (affichages->currentIndex() == 0) {
            const auto selection = galerie->selectedItems();
            if (!selection.isEmpty()) return selection.first()->data(Qt::UserRole).toInt();
        } else if (!tableau->selectedItems().isEmpty()) {
            const auto* cellule = tableau->item(tableau->currentRow(), 0);
            if (cellule) return cellule->data(Qt::UserRole).toInt();
        }

        const auto& mangas = bibliotheque.getMangas();
        if (mangas.empty()) {
            QMessageBox::information(&fenetre, "Catalogue vide", "Aucun manga disponible.");
            return 0;
        }
        QStringList choix;
        for (const auto& m : mangas)
            choix << QString::number(m.getId()) + " - " + QString::fromStdString(m.getTitre());
        bool ok = false;
        const QString selection = QInputDialog::getItem(&fenetre, "Choisir un manga",
            "Manga :", choix, 0, false, &ok);
        if (!ok) return 0;
        const int index = choix.indexOf(selection);
        return index < 0 ? 0 : mangas.at(static_cast<std::size_t>(index)).getId();
    };

    auto ouvrirTransaction = [&](GestionJson& gestion) -> bool {
        QString erreur;
        if (gestion.charger(erreur)) return true;
        QMessageBox::critical(&fenetre, "Impossible de modifier le JSON", erreur);
        return false;
    };

    auto sauvegarder = [&](GestionJson& gestion, int idSelection) {
        QString erreur;
        if (!gestion.sauvegarder(erreur)) {
            QMessageBox::critical(&fenetre, "Echec de la sauvegarde",
                erreur + "\nAucune modification de cette operation n'a ete enregistree.");
            return;
        }

        // Recharger depuis le disque, comme au prochain demarrage.
        Bibliotheque nouvelle;
        if (!nouvelle.charger()) {
            QMessageBox::critical(&fenetre, "Rechargement impossible",
                "Le JSON a ete enregistre, mais le catalogue n'a pas pu etre recharge. Redemarrez.");
            return;
        }
        bibliotheque = std::move(nouvelle);

        // Remettre le catalogue complet pour rendre l'ajout visible.
        const QSignalBlocker blocRecherche(recherche);
        const QSignalBlocker blocScore(scoreMinimum);
        recherche->clear();
        scoreMinimum->setValue(0);
        actualiser();

        if (idSelection > 0) {
            for (int i = 0; i < galerie->count(); ++i) {
                auto* item = galerie->item(i);
                if (item->data(Qt::UserRole).toInt() == idSelection) {
                    galerie->setCurrentItem(item);
                    galerie->scrollToItem(item);
                    break;
                }
            }
            for (int i = 0; i < tableau->rowCount(); ++i) {
                auto* item = tableau->item(i, 0);
                if (item && item->data(Qt::UserRole).toInt() == idSelection) {
                    tableau->selectRow(i);
                    tableau->scrollToItem(item);
                    break;
                }
            }
        }
        QMessageBox::information(&fenetre, "Sauvegarde", "Modifications enregistrees dans mangas.json.");
    };

    QObject::connect(ajouter, &QPushButton::clicked, &fenetre, [&]() {
        GestionJson gestion;
        if (!ouvrirTransaction(gestion)) return;
        Json m = Json::object();
        if (!editerManga(m, gestion, true, &fenetre)) return;
        const int id = m.at("mal_id").get<int>();
        gestion.document.at("data").push_back(m);
        sauvegarder(gestion, id);
    });

    QObject::connect(modifier, &QPushButton::clicked, &fenetre, [&]() {
        int id = choisirManga();
        if (id == 0) return;
        GestionJson gestion;
        if (!ouvrirTransaction(gestion)) return;
        Json* m = gestion.manga(id);
        if (!m) {
            QMessageBox::warning(&fenetre, "Manga introuvable", "Redemarrez pour recharger le catalogue.");
            return;
        }
        if (editerManga(*m, gestion, false, &fenetre)) sauvegarder(gestion, id);
    });

    QObject::connect(supprimer, &QPushButton::clicked, &fenetre, [&]() {
        int id = choisirManga();
        if (id == 0) return;
        GestionJson gestion;
        if (!ouvrirTransaction(gestion)) return;
        const Json* m = gestion.manga(id);
        if (!m) {
            QMessageBox::warning(&fenetre, "Manga introuvable", "Redemarrez pour recharger le catalogue.");
            return;
        }
        if (QMessageBox::question(&fenetre, "Confirmer la suppression",
            "Supprimer le manga " + champTexte(*m, "title") + " et ses fiches personnages ?\n"
            "Les fichiers multimedia du dossier assets ne seront pas effaces.",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        auto& mangas = gestion.document.at("data");
        for (auto it = mangas.begin(); it != mangas.end(); ++it) {
            if (it->at("mal_id") == id) {
                mangas.erase(it);
                break;
            }
        }
        sauvegarder(gestion, 0);
    });

    QObject::connect(personnages, &QPushButton::clicked, &fenetre, [&]() {
        int id = choisirManga();
        if (id == 0) return;
        GestionJson gestion;
        if (!ouvrirTransaction(gestion)) return;
        Json* m = gestion.manga(id);
        if (!m) {
            QMessageBox::warning(&fenetre, "Manga introuvable", "Redemarrez pour recharger le catalogue.");
            return;
        }
        if (gererPersonnages(*m, &fenetre)) sauvegarder(gestion, id);
    });


    // ==========================
    // RACCOURCIS CLAVIER
    // ==========================

    QShortcut* pleinEcran =
        new QShortcut(
            QKeySequence(Qt::Key_F11), &fenetre
        );

    QObject::connect(
        pleinEcran, &QShortcut::activated,
        [&]() {

            if (fenetre.isFullScreen()) {
                fenetre.showNormal();
            } else {
                fenetre.showFullScreen();
            }
        }
    );

    QShortcut* retour =
        new QShortcut(
            QKeySequence(Qt::Key_Escape), &fenetre
        );

    QObject::connect(
        retour, &QShortcut::activated,
        [&]() {

            if (fenetre.isFullScreen()) {
                fenetre.showNormal();
            }
        }
    );

    QObject::connect(
        quitter, &QPushButton::clicked,
        [&]() {
            fenetre.close();
        }
    );

    fenetre.show();

    return app.exec();
}