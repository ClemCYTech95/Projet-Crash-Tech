#include <stdio.h>
#include <stdlib.h>
#include "crashData.h"

Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite){//ajoute victime en début de la liste chainée 
    Victime *n = malloc(sizeof(Victime));
    if (n == NULL){
        printf("ERREUR : allocation de la memoire");
        exit(1);
    }
    n->age = age;
    n->genre = genre;
    n->gravite = gravite;
    n->suivant = liste;
    return n;
}


Vehicule *ajouterVehicule(Vehicule *liste, int id, int type_trajet){//ajoute véhicule en début de la liste chainée
    Vehicule *n = malloc(sizeof(Vehicule));
    if (n == NULL){
        printf("ERREUR : allocation de la memoire");
        exit(1);
    }
    n->vehicule_id = id;
    n->type_trajet = type_trajet;
    n->victimes = NULL;
    n->suivant = liste;
    return n;
}


Accident *creerAccident(int annee, int collision_id){//Création nœud de l'arbre (Accident)
    Accident *n = malloc(sizeof(Accident));
    if (n == NULL){
        printf("ERREUR : allocation de la memoire");
        exit(1);
    }
    n->annee = annee;
    n->collision_id = collision_id;
    n->cle = annee * 100000000LL + collision_id;
    n->vehicules = NULL;
    n->eq = 0;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

void viderBuffer2(){//si la réponse est un char
    while (getchar() != '\n') {}
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

//fonctions de gestion de l'avl

Accident* rotationGauche(Accident* a) {
    if (a == NULL || a->fd == NULL) {
        exit(1);
    }
    Accident* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

    a = pivot;
    return a;
}

Accident* rotationDroite(Accident* a) {
    if (a == NULL || a->fg == NULL) {
        exit(1);
    }
    Accident* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eq_a = a->eq;
    int eq_p = pivot->eq;
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);

    a = pivot;
    return a;
}

Accident* doubleRotationDroite(Accident* a) {
    if (a == NULL || a->fg == NULL) {
        exit(1);
    }
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

Accident* doubleRotationGauche(Accident* a) {
    if (a == NULL || a->fd == NULL) {
        exit(1);
    }
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

Accident* equilibrageAVL(Accident* a) {
    if (a == NULL) {
        return NULL;
    }
    if (a->eq >= 2) {
        if (a->fd->eq >= 0) {
            return rotationGauche(a);
        }
        return doubleRotationGauche(a);
    } else if (a->eq <= -2) {
        if (a->fg->eq <= 0) {
            return rotationDroite(a);
        }
        return doubleRotationDroite(a);
    }
    return a;
}

Accident* insertionAVL(Accident* a, Accident *n, int *h) {
    if (a == NULL) {
        *h = 1;
        return n;
    } else if (n->cle < a->cle) {
        a->fg = insertionAVL(a->fg, n, h);
        *h = -*h;
    } else if (n->cle > a->cle) {
        a->fd = insertionAVL(a->fd, n, h);
    } else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->eq = a->eq + *h;
        a = equilibrageAVL(a);
        if (a->eq == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}


Accident *obtenirAccident(Accident *a, long long cle){//recherche un accident dans l'avl avec la clé
    if (a == NULL)
        return NULL;
    if (cle == a->cle)
        return a;
    if (cle < a->cle)
        return obtenirAccident(a->fg, cle);
    return obtenirAccident(a->fd, cle);
}

Vehicule *obtenirVehicule(Accident *a, int id){//recherche un véhicule dans la liste, avec id de l'accident en entrée
    if (a == NULL){
        return NULL;
    }
    Vehicule *v = a->vehicules;
    while (v != NULL) {
        if (v->vehicule_id == id)
            return v;
        v = v->suivant;
    }
    return NULL;
}

//Insérer Accident dans arbre AVL
Accident *ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet, int age, int genre, int gravite) {
    long long cle = annee * 100000000LL + collision_id;
    int h = 0;
    Accident *a = obtenirAccident(arbre, cle);
    if (a == NULL ) {// si il n'existe pas
        a = creerAccident(annee, collision_id);//on le crée
        arbre = insertionAVL(arbre, a, &h);// puis insertion
    }

    Vehicule *v = obtenirVehicule(a, vehicule_id);
    if (v == NULL ) {// si il n'existe pas 
        a->vehicules = ajouterVehicule(a->vehicules, vehicule_id, type_trajet);//on le crée
        v = a->vehicules;// et on l'insère
    }

    //ajoute victime au véhicule concerné
    v->victimes = ajouterVictime(v->victimes, age, genre, gravite);//sinon on ajoute directement victime

    return arbre;
}

//affiche toutes les données d'un accident (véhicule,victime)
void affichage(Accident *a, int reponse_collision, int reponse_annee){
    if (a == NULL ){
        printf("Aucun accident existe.");
        return;
    }

    long long cle = reponse_annee * 100000000LL + reponse_collision;
    Accident *n = obtenirAccident(a, cle);
    if ( n == NULL ){
        printf("\nERREUR : Aucun accident trouve.\n");
        return;
    }
    
    printf("\n================================\n");
    printf("ACCIDENT %d | ANNEE : %d \n", reponse_collision, reponse_annee);
    printf("================================\n");
    
    Vehicule *v = n->vehicules;
    while ( v != NULL ){
        printf("\n--------------------\nPour le vehicule : %d\n\n", v->vehicule_id);
        Victime *victime = v->victimes;
        if ( v->type_trajet == 0 || v->type_trajet == -1){
            printf("type de trajet : NON RENSEIGNE.\n");
        } else if ( v->type_trajet == 1 ){
            printf("type de trajet : DOMICILE - TRAVAIL.\n");
        } else if ( v->type_trajet == 2 ){
            printf("type de trajet : DOMICILE - ECOLE.\n");
        } else if ( v->type_trajet == 3 ){
            printf("type de trajet : COURSES.\n");
        } else if ( v->type_trajet == 4 ){
            printf("type de trajet : DEPLACEMENT PROFESSIONNEL.\n");
        } else if ( v->type_trajet == 5 ){
            printf("type de trajet : LOISIRS.\n");
        } else {
            printf("type de trajet : AUTRES.\n");
        }
        while (victime != NULL ) {
            printf("\nage : %2d | ",victime->age);

            if ( victime->genre == 1 ){
                printf("genre : MASCULIN | ");
            } else if ( victime->genre == 2){
                printf("genre : FEMININ  | ");
            } else {
                printf("genre : NON RENSEIGNE | ");
            }

            if ( victime->gravite == 1 ){
                printf("gravite : INDEMNE\n");
            } else if ( victime->gravite == 2){
                printf("gravite : TUE\n");
            } else if ( victime->gravite == 3){
                printf("gravite : BLESSE GRAVE\n");
            } else if ( victime->gravite == 4 ){
                printf("gravite : BLESSE LEGER\n");
            } else {
                printf("gravite : NON RENSEIGNE\n");
            }

            victime = victime->suivant;
        }
        v = v->suivant;
    }
}

Accident *lireCSV(Accident *arbre, char *nomFichier){//Lecture des champs de chaque ligne du fichier pour créer l'arbre
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur ouverture fichier\n");
        return NULL;
    }

    char ligne[1024];
    int annee, collision_id, vehicule_id;
    int a, b, gravite, genre;
    int annee_naissance, type_trajet;

    fgets(ligne, sizeof(ligne), fichier);
    while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &collision_id, &vehicule_id, &a,
            &b, &gravite, &genre, &annee_naissance, &type_trajet)==9) {
        
        int age = annee - annee_naissance;
        arbre = ajouterLigne(arbre, annee, collision_id, vehicule_id, type_trajet, age, genre, gravite);
        
    }
    fclose(fichier);
    return arbre;
}

void libererAccidents(Accident *arbre){//libère en récursif l'avl ainsi que les listes chainées
    if (arbre == NULL){
        return;
    }

    libererAccidents(arbre->fg);
    libererAccidents(arbre->fd);

    Vehicule *vehicule = arbre->vehicules;
    while (vehicule != NULL){
        //libère liste chainée des victimes
        Vehicule *vehiculeSuivant = vehicule->suivant;
        Victime *victime = vehicule->victimes;
        while (victime != NULL){
            Victime *victimeSuivante = victime->suivant;
            free(victime);
            victime = victimeSuivante;
        }
        //libère véhicule après avoir liberé toutes les victimes
        free(vehicule);
        vehicule = vehiculeSuivant;
    }
    free(arbre);
}

void menuCrash(Accident *arbre){//Interface utilisateur
    int reponse_collision = 0, reponse_annee = 0;

    printf("Indiquez l'annee: ");
    scanf("%d", &reponse_annee);
    while ( reponse_annee < 2005 || reponse_annee > 2024 ){
        viderBuffer2();
        printf("Veuillez entrer une annee valide : ");
        scanf("%d", &reponse_annee);
    }

    printf("Indiquez le collision ID: ");
    scanf("%d", &reponse_collision);
    while ( reponse_collision < 1 ){
        viderBuffer2();
        printf("Veuillez entrer un collision ID valide : ");
        scanf("%d", &reponse_collision);
    }

    affichage(arbre, reponse_collision, reponse_annee);
    libererAccidents(arbre);
}
