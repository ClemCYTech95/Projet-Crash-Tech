#include <stdio.h>
#include "yearData.h"

void vide_buffer() {
    while (getchar() != '\n') ;
}

int yearData(char* nomFichier, int annee) {  
    
    FILE* fichier = fopen(nomFichier, "r");

    if (fichier == NULL) {
        printf("Fichier incorrect. ");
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

    int a, b, c, d, e, f;   /* Champs inutilsés */
    int annee_lue;          /* Champ 1 */
    int numero_accident;    /* Champ 2*/
    int severite;           /* Champ 6 */
    int nombre_accidents_max = 0;
    int numero_ligne = 2;   /* On a sauté la première ligne */
    int nombre_lignes_ko_annee = 0;
    int nombre_lignes_ko_severite = 0;
    int retour;

    while ((retour = fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee_lue, &numero_accident,
                  &a, &b, &c, &severite, &d, &e, &f)) == 9) {
        
        if (annee_lue < PREMIERE_ANNEE || annee_lue >= PREMIERE_ANNEE + NB_ANNEES) {
            // printf("Ligne %d ignoree : %d annee incorrecte.\n", numero_ligne, annee_lue);
            nombre_lignes_ko_annee++;
            continue; /* on ne traite pas cette ligne */
        }

        if (numero_accident >= NB_ACCIDENTS_ANNEE) {
            printf("Relancez le programme en augmentant NB_ACCIDENTS_ANNEE.\n");
            return 1;
        }

        /* On se positionne sur la bonne case du tableau entre 0 et 19 */
        Annee *resultat = &tableau[annee_lue - PREMIERE_ANNEE];

        /* On compte le nombre d'accidents total par année : 1 = déjà compté */
        if (resultat->tab[numero_accident] != 1) {
            resultat->tab[numero_accident] = 1;
            resultat->accidents++;
        }

        // Méthode KO : if (numero_accident > resultat->accidents) resultat->accidents = numero_accident;
        // Il manque des numéros d'accidents entre 2005 et 2010
        // Solution = Faire un tableau avec les numéros déjà lus et resultat->accidents++ seulement si c'est un nouveau accident

        if (severite < 1 || severite > 4) {
            // printf("Ligne %d ignoree : %d severite incorrecte.\n", numero_ligne, severite);
            nombre_lignes_ko_severite++;
            continue; /* on ne traite pas cette ligne */
        }

        /* On compte le nombres des différents types de sévérités par année */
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
        printf("Format ligne %d incorrect. Verifiez fichier en entree.\n", numero_ligne);
        return 1;
    }

    if (nombre_lignes_ko_annee != 0) 
        printf("\n *** Attention : Nombre de lignes avec une annee incorrecte = %d ***\n", nombre_lignes_ko_annee);

    if (nombre_lignes_ko_severite != 0) 
        printf("\n *** Attention : Nombre de lignes avec une severite incorrecte = %d ***\n", nombre_lignes_ko_severite);

    for (int i = 0; i < NB_ANNEES; ++i) nombre_accidents_max+=tableau[i].accidents;

    /* Le nombre d'accidents comptés n'est pas bon */
    if (nombre_accidents_max == 0) { 
        printf("\n *** Attention : Aucun accident compte, verifiez fichier en entree ***\n");
        return 1;
    }
    
    if (nombre_accidents_max != NB_ACCIDENTS_MAX) 
        printf("\n *** Attention : Verifez nombre total d'accidents comptes : %d ***\n", nombre_accidents_max);

    if (fclose(fichier) == -1) 
        printf("Erreur lors de la fermeture du fichier.\n");

    affichageAnnee(tableau, annee);
    return 0;
}

void affichageAnnee(Annee* tableau, int annee) {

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
    printf("%d Meilleure annee avec %d accidents\n\n", tableau[k].annee, meilleure);
    printf("%d Pire annee avec %d accidents\n", tableau[j].annee, pire);

}

int menuYearData(char* nomFichier) {

    int reponse;
    int verif;
  
    do {
        printf("\n");
        printf("Pour quelle annee souhaitez-vous consulter les statistiques ?\n");
        printf("Pour terminer, tapez 0. A vous : ");
        verif=scanf("%d",&reponse);
        vide_buffer();
        if (((reponse != 0) && (reponse < 2005 || reponse > 2024)) || verif != 1) {
            printf("L'annee doit etre comprise entre 2005 et 2024.\n");
        }
        else if (reponse != 0) {
            if (yearData(nomFichier,reponse) == 1) return 1;
        }
    } while (reponse != 0); 

    return 0;
}