# Manga Manager

Projet universitaire de programmation C++17.

## Fonctionnalites

- Catalogue de 100 mangas
- Recherche, tri et filtrage
- Interface graphique Qt 6
- Consultation des couvertures et bandes-annonces
- Gestion du son et des personnages
- Ajout, modification et suppression
- Sauvegarde persistante JSON

## Prerequis

- Windows
- MSYS2 UCRT64
- Compilateur g++
- Qt 6 Widgets
- pkg-config

## Compilation dans PowerShell

    $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
    $flags = (pkg-config --cflags --libs Qt6Widgets) -split '\s+'
    g++ -std=c++17 -Wall -Wextra -pedantic InterfaceQt.cpp Bibliotheque.cpp Manga.cpp Personnage.cpp AudioService.cpp -o MangaManagerQt.exe $flags -lwinmm

## Lancement

    $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
    .\MangaManagerQt.exe

## Raccourcis

- F11 : plein ecran
- Echap : retour au mode normal

## Sources des donnees

Kitsu, MangaDex, AniList et enrichissement manuel.
Certaines ressources restent indisponibles.
