#include "ageData.h"

void ajoutStat(Chainon *p, int type, int genre){//Sert à ajouter les stats plutot que de mettre dans insertion
    if ( type == 1 ){
        p->e.nbr_type1++;
    } else if ( type == 2 ){
        p->e.nbr_type2++;
    } else if ( type == 3 ){
        p->e.nbr_type3++;
    } else {
        printf("ERREUR : Le type est non renseigne.\n");
    }

    if ( genre == 1 ){
        p->e.nbr_gender1++;
    } else if ( genre == 2){
        p->e.nbr_gender2++;
    } else {
        printf("ERREUR : Le genre est non renseigne.\n");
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

    //au milieu et à la ageMax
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
        printf("ERREUR : le total des personnes est inferieur ou egal a 0.\n");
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
        printf("ERREUR : le total des genres est inferieur ou egal a 0.\n");
    }
    if ( genre == 1 ){
        return (((float)p->e.nbr_gender1) / total ) * 100; //rajoute des floats, sinon c'est une division entière
    } else {
        return (((float)p->e.nbr_gender2) / total ) * 100;
    }
}

void affichageAge(Chainon *p, int reponse_tranche, int ageMin, int ageMax, int pas) {
    Chainon *actuel = p;

    printf("\n=============== PYRAMIDE DES AGES ===============\n\n");
    printf("|-----------|------------|----------|--------|--------|--------|\n");
    printf("|    AGE    | CONDUCTEUR | PASSAGER | PIETON | HOMME  | FEMME  |\n");
    printf("|-----------|------------|----------|--------|--------|--------|\n");

    while (actuel != NULL && actuel->e.age < ageMin) { //avance jusqu'auu premier age donc ageMin
        actuel = actuel->suivant;
    }

    for (int debut = ageMin; debut <= ageMax; debut += pas) {
        int fin = debut + pas - 1;
        if ( fin > ageMax ) {
            fin = ageMax;
        }

        Chainon temp;
        temp.e.nbr_type1 = 0;
        temp.e.nbr_type2 = 0;
        temp.e.nbr_type3 = 0;
        temp.e.nbr_gender1 = 0;
        temp.e.nbr_gender2 = 0;

        while (actuel != NULL && actuel->e.age <= fin ){// on ajoute toutes les données
            temp.e.nbr_type1 += actuel->e.nbr_type1;
            temp.e.nbr_type2 += actuel->e.nbr_type2;
            temp.e.nbr_type3 += actuel->e.nbr_type3;
            temp.e.nbr_gender1 += actuel->e.nbr_gender1;
            temp.e.nbr_gender2 += actuel->e.nbr_gender2;
            actuel = actuel->suivant;
        }

        int totalType = temp.e.nbr_type1 + temp.e.nbr_type2 + temp.e.nbr_type3;
        int totalGender = temp.e.nbr_gender1 + temp.e.nbr_gender2;

        if ( totalType > 0 && totalGender > 0){//évite les divisions par 0
            if (reponse_tranche == 1 ){// On affiche toutes les tranches
                printf("| %3d - %3d |   %6.2f%%  | %6.2f%%  |%6.2f%% |%6.2f%% |%6.2f%% |\n", debut, fin,
                statType(&temp, 1),
                statType(&temp, 2),
                statType(&temp, 3),
                statGender(&temp, 1),
                statGender(&temp, 2));
            } else{
                printf("| %9d |   %6.2f%%  | %6.2f%%  |%6.2f%% |%6.2f%% |%6.2f%% |\n", debut,
                statType(&temp, 1),
                statType(&temp, 2),
                statType(&temp, 3),
                statGender(&temp, 1),
                statGender(&temp, 2));
            }
        }
    }

    printf("|-----------|------------|----------|--------|--------|--------|\n\n"); 
}

void affichageAge2(Chainon *p, int reponse_genre, int reponse_type, int reponse_tranche, int ageMin, int ageMax, int pas){
    Chainon *actuel = p;

    printf("\n");
    if ( reponse_type == 1 ){
        printf("--- POURCENTAGE DE CONDUCTEURS PAR AGE ---\n\n");
    } else if ( reponse_type == 2){
        printf("--- POURCENTAGE DE PASSAGERS PAR AGE ---\n\n");
    } else {
        printf("--- POURCENTAGE DE PIETONS PAR AGE ---\n\n");
    }

    printf("|-----------|-------------|\n");
    if ( reponse_genre == 1 ){
        printf("|    AGE    |    HOMME    |\n");
    } else {
        printf("|    AGE    |    FEMME    |\n");
    }
    printf("|-----------|-------------|\n");
    
    while (actuel != NULL && actuel->e.age < ageMin) {
        actuel = actuel->suivant;
    }

    for (int debut = ageMin; debut <= ageMax; debut += pas) {
        int fin = debut + pas - 1;
        if (fin > ageMax) {
            fin = ageMax;
        }

        Chainon temp;
        temp.e.nbr_type1 = 0;
        temp.e.nbr_type2 = 0;
        temp.e.nbr_type3 = 0;
        temp.e.nbr_gender1 = 0;
        temp.e.nbr_gender2 = 0;

        while (actuel != NULL && actuel->e.age <= fin ){ //ajoute toute les données
            temp.e.nbr_type1 += actuel->e.nbr_type1;
            temp.e.nbr_type2 += actuel->e.nbr_type2;
            temp.e.nbr_type3 += actuel->e.nbr_type3;
            temp.e.nbr_gender1 += actuel->e.nbr_gender1;
            temp.e.nbr_gender2 += actuel->e.nbr_gender2;
            actuel = actuel->suivant;
        }

        int totalGender = temp.e.nbr_gender1 + temp.e.nbr_gender2;

        if (totalGender > 0) {
            if (reponse_tranche == 1) {
                printf("| %3d - %3d |   %7.2f%%  |\n", debut, fin,
                    statGender(&temp, reponse_genre));
            } else {
                printf("|    %3d    |   %7.2f%%  |\n", debut,
                    statGender(&temp, reponse_genre));
            }
        }
    }

    printf("|-----------|-------------|\n"); 
}

void ouvrirFichier(char* nomFichier, int t1, int t2, int g1, int g2, int reponse_genre, int reponse_pyramide, int reponse_type, int reponse_tranche, int ageMin, int ageMax, int pas){
    FILE *f = fopen(nomFichier, "r");
    
    if (f == NULL) {
        printf("ERREUR : impossible d'ouvrir le fichier '%s'.\n", nomFichier);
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
        affichageAge(p, reponse_tranche, ageMin, ageMax, pas);
    } else {
        affichageAge2(p, reponse_genre, reponse_type, reponse_tranche, ageMin, ageMax, pas); 
    }
    fclose(f);
    while (p != NULL){//libérer mémoire après fermeture du fichier
        Chainon *suivant = p->suivant;
        free(p);
        p = suivant;
    }
}

void viderBuffer(){//si la réponse est un char
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int menuAge(char *nomFichier){
    int reponse_pyramide = 0, reponse_genre = 0, reponse_type = 0, reponse_tranche;//initialisation des variables
    int ageMin = -1, ageMax = 0, pas = 0;

    printf("\nVoulez-vous afficher par tranche d'age ? (1 = Oui / 2 = Non) : ");
    scanf("%d", &reponse_tranche);
    while ( reponse_tranche != 1 && reponse_tranche != 2 ){
        viderBuffer();
        printf("Saisie invalide. Veuillez entrer 1 (Oui) ou 2 (Non) : ");
        scanf("%d", &reponse_tranche);
    }

    if ( reponse_tranche == 1 ){
        printf("\nSelectionnez un age ageMinimum (entre 0 et 150) : ");
        scanf("%d", &ageMin);
        while ( ageMin < 0 || ageMin > 150 ){
            viderBuffer();
            printf("Saisie invalide. Veuillez entrer un age entre 0 et 150 : ");
            scanf("%d", &ageMin);
        }

        printf("\nSelectionnez un age ageMaximum (entre 0 et 150) : ");
        scanf("%d", &ageMax);
        while ( ageMax < 0 || ageMax > 150 || ageMin == ageMax || ageMax < ageMin){
            viderBuffer();
            printf("Saisie invalide. Veuillez entrer un age entre 0 et 150 : ");
            scanf("%d", &ageMax);
        }

        printf("\nSelectionnez un pas (entre 1 et 150) : ");
        scanf("%d", &pas);
        while ( pas <= 0 || pas > 150 ){
            viderBuffer();
            printf("Saisie invalide. Veuillez entrer un pas positif (plus grand que 1) : ");
            scanf("%d", &pas);
        }
    } else {
        ageMin = 0;
        ageMax = 150;
        pas = 1;
    }

    printf("\nVoulez-vous afficher la pyramide des ages ? (1 = Oui / 2 = Non) : ");
    scanf("%d", &reponse_pyramide);
    while ( reponse_pyramide != 1 && reponse_pyramide != 2 ){
        viderBuffer();
        printf("Saisie invalide. Veuillez entrer 1 (Oui) ou 2 (Non) : ");
        scanf("%d", &reponse_pyramide);
    }

    if ( reponse_pyramide == 1 ){
        ouvrirFichier(nomFichier, 0, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        reponse_pyramide = 2;
    }
    
    printf("\nQuel genre souhaitez-vous analyser ? (1 = Homme / 2 = Femme) : ");
    scanf("%d", &reponse_genre); 
    while ( reponse_genre != 1 && reponse_genre != 2 ){
        viderBuffer();
        printf("Saisie invalide. Veuillez entrer 1 (Homme) ou 2 (Femme) : ");
        scanf("%d", &reponse_genre);
    }

    printf("\nQuel type d'usager ? (1 = Conducteur / 2 = Passager / 3 = Pieton) : ");
    scanf("%d", &reponse_type);
    while ( reponse_type != 1 && reponse_type != 2 && reponse_type != 3 ){
        viderBuffer();
        printf("Saisie invalide. Veuillez entrer 1, 2 ou 3 : ");
        scanf("%d", &reponse_type);
    }
    
    if ( reponse_genre == 1 ){
        if ( reponse_type == 1 ){
            ouvrirFichier(nomFichier, 0, 2, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        } else if ( reponse_type == 2){
            ouvrirFichier(nomFichier, 1, 3, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        } else {
            ouvrirFichier(nomFichier, 2, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        }
    } else {
        if ( reponse_type == 1 ){
            ouvrirFichier(nomFichier, 0, 2, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        } else if ( reponse_type == 2){
            ouvrirFichier(nomFichier, 1, 3, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        } else {
            ouvrirFichier(nomFichier, 2, 4, 1, 2, reponse_genre, reponse_pyramide, reponse_type, reponse_tranche, ageMin, ageMax, pas);
        }
    }
    return 0;
}
