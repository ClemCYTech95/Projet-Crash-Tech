#include <stdio.h>
#include <string.h>
#include "yearData.h"

int main(int argc, char** argv) {
  
    if (argc != 3) {
        printf("Ligne de commande incorrecte.\n");
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") != 0 &&
        strcmp(argv[1], "AGE_DATA") != 0 &&
        strcmp(argv[1], "CRASH_DATA") != 0) {
        printf("Parametre traitement incorrect.\n");
        return 1;
    }

    char* nomFichier = argv[2];
    int retour=0;

    if (strcmp(argv[1],"YEAR_DATA") == 0) retour=menu(nomFichier);
    // if (strcmp(argv[1],"AGE_DATA") == 0) retour=ageData(nomFichier);
    // if (strcmp(argv[1],"CRASH_DATA") == 0) retour=crashData(nomFichier);
      
    if (retour != 0) {
        printf("Erreur traitement.\n");
        return 1;
    }
    
    return 0;
} 