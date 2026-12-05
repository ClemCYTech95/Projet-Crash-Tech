#include <stdio.h>
#include <stdlib.h>
#include "ageData.h"

void ajoutStat(Chainon *p, int type, int genre){//Sert à ajouter les stats plutot que de mettre dans insertion
    if ( type == 1 ){
        p->e.nbr_type1++;
    } else if ( type == 2 ){
        p->e.nbr_type2++;
    } else if ( type == 3 ){
        p->e.nbr_type3++;
    } else {
        printf("ERREUR - Le type est non renseigné");
    }

    if ( genre == 1 ){
        p->e.nbr_gender1++;
    } else if ( genre == 2){
        p->e.nbr_gender2++;
    } else {
        printf("ERREUR - Le genre est non renseigné");
    }
}

Chainon *creationChainon(int age, int type, int genre){
    Chainon *n = malloc(sizeof(Chainon));

    if (n == NULL){
        exit(1);
    }

    //initialisation 
    n->e.nbr_gender1 = 0;
    n->e.nbr_gender2 = 0;
    n->e.nbr_type1 = 0;
    n->e.nbr_type2 = 0;
    n->e.nbr_type3 = 0;
    ajoutStat(n, type, genre);
    n->e.age = age;
    n->suivant = NULL;    
    
    return n;
}

int calculAge(int annee, int naissance){
    return annee - naissance;//calcul l'âge de chaque personne
}

Chainon *insertion(Chainon *p, int age,int type, int genre){
    Chainon *n = creationChainon(age, type, genre); 

    if ( p == NULL ){
        return n;
    }

    //au début
    if ( n->e.age <= p->e.age ){
        if ( n->e.age == p->e.age ){
            ajoutStat(p, type, genre);
            free(n);
            return p;
        }
        n->suivant = p;
        return n;
    }

    //au milieu et à la fin
    Chainon *actuel = p;
    while ( actuel->suivant != NULL && n->e.age > actuel->suivant->e.age ){
        actuel = actuel->suivant;
    }

    if ( actuel->suivant != NULL && n->e.age == actuel->suivant->e.age ){ //si l'age existe déjà
        ajoutStat(actuel->suivant, type, genre);
        free(n);
        return p;
    }

    n->suivant = actuel->suivant;
    actuel->suivant = n;
    return p;
}

float statType(Chainon *p, int type){//Permet de calculer les pourcentages des types

    int total = p->e.nbr_type1 + p->e.nbr_type2 + p->e.nbr_type3; 
    
    if( total <= 0 ){
        printf("ERREUR, le total est inférieur ou égale à 0");
    }
    if ( type == 1 ){
        return (((float)p->e.nbr_type1) / total ) * 100; //rajoute des floats, sinon c'est une division entière
    } else if ( type == 2 ){
        return (((float)p->e.nbr_type2) / total ) * 100;
    } else {
        return (((float)p->e.nbr_type3) / total ) * 100;
    }
}

float statGender(Chainon *p, int genre){//Permet de calculer les pourcentages des genres
    int total = p->e.nbr_gender1 + p->e.nbr_gender2; 
    
    if( total <= 0 ){
        printf("ERREUR, le total est inférieur ou égale à 0");
    }
    if ( genre == 1 ){
        return (((float)p->e.nbr_gender1) / total ) * 100; //rajoute des floats, sinon c'est une division entière
    } else {
        return (((float)p->e.nbr_gender2) / total ) * 100;
    }
}

void affichageAge(Chainon *p) {
    Chainon *actuel = p;

    printf("_______________AFFICHAGE PYRAMIDE DES AGES_______________\n\n");
    printf("|-----|------------|----------|--------|--------|--------|\n");
    printf("| AGE | CONDUCTEUR | PASSAGER | PIETON | HOMME  | FEMME  |\n");
    printf("|-----|------------|----------|--------|--------|--------|\n");

    while (actuel != NULL) {
        printf("| %3d |   %6.2f%%  | %6.2f%%  |%6.2f%% |%6.2f%% |%6.2f%% |\n", //%3d pour 3 caractères et %6.2f pour 6 caractères 2 décimaux
            actuel->e.age,
            statType(actuel, 1),
            statType(actuel, 2),
            statType(actuel, 3),
            statGender(actuel, 1),
            statGender(actuel, 2));
            
        actuel = actuel->suivant;
    }

    printf("|-----|------------|----------|--------|--------|--------|\n"); 
}

void affichageAge2(Chainon *p, int reponse_genre, int reponse_type){
    Chainon *actuel = p;

    if ( reponse_type == 1 ){
        printf("POURCENTAGE DE CONDUCTEUR PAR AGE\n");
    } else if ( reponse_type == 2){
        printf("POURCENTAGE DE PASSAGER PAR AGE\n");
    } else {
        printf("POURCENTAGE DE PIETON PAR AGE\n");
    }
    printf("|-----|-------------|\n");
    if ( reponse_genre == 1 ){
        printf("| AGE |    HOMME    |\n");
    } else {
        printf("| AGE |    FEMME    |\n");
    }
    printf("|-----|-------------|\n");

    while (actuel != NULL) {
        printf("| %3d |   %7.2f%%  |\n", //%3d pour 3 caractères et %6.2f pour 6 caractères 2 décimaux
            actuel->e.age,
            statGender(actuel, reponse_genre));
            
        actuel = actuel->suivant;
    }

    printf("|-----|-------------|\n"); 
}

void ouvrirFichier(char* nomFichier, int t1, int t2, int g1, int g2, int reponse_genre, int reponse_pyramide, int reponse_type){
    FILE *f = fopen(nomFichier, "r");
    
    if (f == NULL) {
        printf("Fichier incorrect. ");
        exit(1);
    }
    
    int year, gender, type, birth_year;
    int a,b,c,d,e;

    Chainon *p = NULL;
    char tmp[1000];// char pour sauter première ligne
    fgets(tmp, 999, f);//saute la première ligne

    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &a, &b, &c, &type, &d, &gender, &birth_year, &e) == 9){       
        //printf("\n%d", calculAge(birth_year));
        int age = calculAge(year, birth_year);

        if ( birth_year > 1900 && age >= 0 && age <= 150
            && (type > t1 && type < t2) && (gender == g1 || gender == g2)) {
            //pour ignorer les valeurs incohérentes.

            p = insertion(p, age, type, gender);
        }
    }
    if ( reponse_pyramide == 1){
        affichageAge(p);
    } else {
        affichageAge2(p, reponse_genre, reponse_type); 
    }
    fclose(f);    
}

void viderBuffer(){//si la réponse est un char
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int menuAge(char *nomFichier){
    int reponse_pyramide = 0, reponse_genre = 0, reponse_type = 0;//initialisation des variables
    
    printf("Voulez-vous afficher la pyramide des ages ( oui = 1 / non = 2): ");
    scanf("%d", &reponse_pyramide);
    while ( reponse_pyramide != 1 && reponse_pyramide != 2 ){
        viderBuffer();
        printf("Veuillez entrer un nombre valide ( oui = 1 / non = 2): ");
        scanf("%d", &reponse_pyramide);
    }

    if ( reponse_pyramide == 1 ){
        ouvrirFichier(nomFichier, 0, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        reponse_pyramide = 2;
    }
    
    printf("Quel genre (homme = 1/ femme = 2) : ");
    scanf("%d", &reponse_genre); 
    while ( reponse_genre != 1 && reponse_genre != 2 ){
        viderBuffer();
        printf("Veuillez entrer un nombre valide (homme = 1/ femme = 2): ");
        scanf("%d", &reponse_genre);
    }

    printf("Quel type (conducteur = 1 / passager = 2 / pieton = 3) : ");
    scanf("%d", &reponse_type);
    while ( reponse_type != 1 && reponse_type != 2 && reponse_type != 3 ){
        viderBuffer();
        printf("Veuillez entrer un nombre valide (conducteur = 1 / passager = 2 / pieton = 3): ");
        scanf("%d", &reponse_type);
    }
    
    if ( reponse_genre == 1 ){
        if ( reponse_type == 1 ){
            ouvrirFichier(nomFichier, 0, 2, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        } else if ( reponse_type == 2){
            ouvrirFichier(nomFichier, 1, 3, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        } else {
            ouvrirFichier(nomFichier, 2, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        }
    } else {
        if ( reponse_type == 1 ){
            ouvrirFichier(nomFichier, 0, 2, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        } else if ( reponse_type == 2){
            ouvrirFichier(nomFichier, 1, 3, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        } else {
            ouvrirFichier(nomFichier, 2, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type);
        }
    }
    return 0;
}
