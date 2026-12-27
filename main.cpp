#include "Application.h"
#include <windows.h>

int main()
{
    // Configuration de la console en UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Lancement de l'application
    Application application;
    return application.executer();
}