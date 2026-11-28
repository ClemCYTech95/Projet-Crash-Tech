#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Faire un fichier .h */

#define PREMIERE_ANNEE 2005
#define NB_ANNEES 20
#define NB_ACCIDENTS_MAX 1286097
#define NB_ACCIDENTS_ANNEE 100000

typedef struct {
    int annee;
    char tab[NB_ACCIDENTS_ANNEE]; /* Pour comparer avec le numéro de la ligne lue */
    int accidents; /* Nombre d'accidents */
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} Annee;

int yearData(char* nomFichier, int annee);
void affichage(Annee tableau[], int annee);
int menu(char* nomFichier);

int yearData(char* nomFichier, int annee) {  
    
    FILE* fichier = fopen(nomFichier, "r");

    if (fichier == NULL) {
        printf("Fichier incorrect.\n");
        return 1;
    }

    /* On saute la première ligne */
    char ligne[256]; 
    if (fgets(ligne, 255, fichier) == NULL) {
        printf("Fichier vide.\n");
        fclose(fichier);
        return 1;
    }

    /* Initialisation du tableau */
    Annee tableau[NB_ANNEES] = {0};
    for (int i = 0; i < NB_ANNEES; ++i) {
        tableau[i].annee = PREMIERE_ANNEE + i;
        tableau[i].accidents = 0;
        for (int j = 0; j < NB_ACCIDENTS_ANNEE; j++) tableau[i].tab[j] = 0;
    }

    int a, b, c, d, e, f;
    int nombre_accidents_max = 0;
    int numero_ligne = 2;
    int annee_lue;
    int numero_accident;
    int severite;
    int nombre_lignes_ko = 0;
    int retour;

    while ((retour = fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee_lue, &numero_accident,
                  &a, &b, &c, &severite, &d, &e, &f)) == 9) {
        
        if (annee_lue < PREMIERE_ANNEE || annee_lue >= PREMIERE_ANNEE + NB_ANNEES) {
            printf("Ligne %d ignoree : annee incorrecte.\n", numero_ligne);
            nombre_lignes_ko++;
            continue; /* on ne traite pas cette ligne */
        }

        if (numero_accident >= NB_ACCIDENTS_ANNEE) {
            printf("Relancez le programme en augmentant NB_ACCIDENTS_ANNEE.\n");
            return 1;

        }

        /* On se positionne sur la bonne case du tableau entre 0 et 19 */
        Annee *resultat = &tableau[annee_lue - PREMIERE_ANNEE];

        /* On compte le nombre d'accidents total par année */
        if (resultat->tab[numero_accident] != 1) {
            resultat->tab[numero_accident] = 1;
            resultat->accidents++;
        }

        // KO : if (numero_accident > resultat->accidents) resultat->accidents = numero_accident;
        // Il manque des numéros d'accidents entre 2005 et 2010
        // Faire un tableau avec les numéros précédents et si différent alors resultat->accidents++

        if (severite < 1 || severite > 4) {
            // printf("Ligne %d ignoree : %d severite incorrecte.\n", numero_ligne, severite);
            nombre_lignes_ko++;
            continue; /* on ne traite pas cette ligne */
        }

        /* On compte les nombres des différents types de sévérités par année */
        switch (severite) {
        case 1:
            resultat->indemnes++;
            break;
        case 2:
            resultat->morts++;
            break;
        case 3:
            resultat->blesses_graves++;
            break;
        case 4:
            resultat->blesses_legers++;
            break;
        }

        numero_ligne++;
    }

    if (retour != -1) {
        printf("Format ligne incorrect.\n", numero_ligne);
        return 1;
    }

    if (nombre_lignes_ko != 0) printf("\nControle : Nombre de lignes incorrectes = %d ?\n\n", nombre_lignes_ko);

    for (int i = 0; i < NB_ANNEES; ++i) nombre_accidents_max+=tableau[i].accidents;

    printf("Controle : Nombre d'accidents max : %d / ", NB_ACCIDENTS_MAX);
    printf("Nombre total d'accidents comptes : %d\n", nombre_accidents_max);

    if (fclose(fichier) == -1) {
    printf("Erreur lors de la fermeture du fichier.\n");
    }

    affichage(tableau, annee);
    return 0;
}

void affichage(Annee tableau[], int annee) {

    int pire = 0; /* Année avec le plus d'accidents */
    int meilleure = NB_ACCIDENTS_ANNEE; /* Année avec le moins d'accidents */
   
    printf("\n");
    printf("Ci-dessous, les statistiques de l'annee %d :\n\n", annee);
    printf("+-----------------------------------------------------------------------------------+\n");
    printf("| %-6s | %-13s | %-10s | %-7s | %-15s | %-15s |\n",
           "Annee", "Nb Accidents", "Indemnes", "Morts", "Blesses graves", "Blesses legers");
    printf("+-----------------------------------------------------------------------------------+\n");

    for (int i = 0; i < NB_ANNEES; ++i) {
        if (tableau[i].annee == annee) {
        printf("| %-6d | %13d | %10d | %7d | %15d | %15d |\n",
               tableau[i].annee,
               tableau[i].accidents, 
               tableau[i].indemnes,
               tableau[i].morts,
               tableau[i].blesses_graves,
               tableau[i].blesses_legers);
        }
    }
    printf("+-----------------------------------------------------------------------------------+\n\n");

    /* BONUS */

    int j, k;
    for (int i = 0; i < NB_ANNEES; ++i) {

        if (tableau[i].accidents > pire) {
            pire = tableau[i].accidents;
            j=i;
        }

        if (tableau[i].accidents < meilleure) {
            meilleure = tableau[i].accidents;
            k=i;
        }
    }

    printf("BONUS\n");
    printf("-----\n\n");
    printf("%d meilleure annee [%d accidents]\n\n", tableau[k].annee, meilleure);
    printf("%d pire annee [%d accidents]\n", tableau[j].annee, pire);


 /*   printf("+-----------------------------------------------------------------------------------+\n");
    printf("| %-6s | %-13s | %-10s | %-7s | %-15s | %-15s |\n",
           "Annee", "Nb Accidents", "Indemnes", "Morts", "Blesses graves", "Blesses legers");
    printf("+-----------------------------------------------------------------------------------+\n");

    for (int i = 0; i < NB_ANNEES; ++i) {
        printf("| %-6d | %13d | %10d | %7d | %15d | %15d |\n",
               tableau[i].annee,
               tableau[i].accidents, 
               tableau[i].indemnes,
               tableau[i].morts,
               tableau[i].blesses_graves,
               tableau[i].blesses_legers);
        }
    printf("+-----------------------------------------------------------------------------------+\n\n");
    */
}

int menu(char* nomFichier) {

    char reponse[64];
    int annee;
    char* fin;
    int retour = 0;

    do {
        printf("\n\n");
        printf("Entrez l'annee pour laquelle vous souhaitez voir les statistiques.\n");
        printf("Pour terminer, tapez Exit. A vous : ");
        scanf("%s",reponse); 
        if (strcmp(reponse,"Exit") == 0) break; 
        annee = (int) strtol(reponse, &fin, 10); /* Conversion en entier */
        if (*fin != '\0') {
            printf("Saisie invalide.\n");
            retour = 1;
            continue;;
        }
        if (annee < 2005 || annee > 2024) {
            printf("L'annee doit etre comprise entre 2005 et 2024.\n");
            retour = 1;
            continue;;
        }
        if (yearData(nomFichier,annee) == 1) return 1;
    } while (strcmp(reponse,"Exit") != 0); 

    return retour;
}

int main(int argc, char** argv) {
  
    /* if (argc != 3) {
        printf("Ligne de commande incorrecte.\n");
        return 1;
    }*/

    // char* nomFichier = "cy_crash_tech_big_sorted.csv";
    char* nomFichier = "cy_crash_tech_big_shuffled.csv";
    // char* nomFichier = "cy_crash_tech_small_shuffled.csv";
    // char* nomFichier = "cy_crash_tech_small_sorted.csv";
    // char* nomFichier = "cy_crash_tech_small2_shuffled.csv";
    // char* nomFichier = "cy_crash_tech_small2_sorted.csv";

    /* char* nomFichier = argv[2]; */

    /*
    if (strcmp(argv[1],"YEAR_DATA") == 0) return(yearData(nomFichier));
    if (strcmp(argv[1],"AGE_DATA") == 0) return(ageData(nomFichier));
    if (strcmp(argv[1],"CRASH_DATA") == 0) return(crashData(nomFichier));
    */
      
    return(menu(nomFichier));

    /* printf("Traitement incorrect.\n");
    return 1;*/
} 