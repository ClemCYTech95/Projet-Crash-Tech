#include <stdio.h>
#include <string.h>
#include "yearData.h"
#include "ageData.h"
#include "crashData.h"

int main(int argc, char** argv) {

    Accident *arbre = NULL;

    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        printf("\nSyntaxe ./crashTech type_de_traitement nom_fichier_a_traiter\n\n");
        return 0;
    }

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

    if (strcmp(argv[1],"YEAR_DATA") == 0) retour=menuYearData(nomFichier);
    if (strcmp(argv[1],"AGE_DATA") == 0) menuAge(nomFichier);
    if (strcmp(argv[1],"CRASH_DATA") == 0) {
        arbre = lireCSV(arbre, "cy_crash_tech_big_sorted.csv");
        menuCrash(arbre);
    }       
            
    if (retour != 0) {
        printf("Erreur traitement.\n");
        return 1;
    }
    
    return 0;
} 