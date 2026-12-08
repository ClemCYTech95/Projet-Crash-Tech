#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h> 

    //utilisateur choisi annee et colision id
    //cherche accident avec obteniraccident
    //liberer memoire


typedef struct Victime{
    int age;
    int genre;
    int gravite;
    struct Victime *suivant;
}Victime;


typedef struct Vehicule{
    int vehicule_id;
    int type_trajet;
    struct Victime *victimes;
    struct Vehicule *suivant;
}Vehicule;


typedef struct Accident{
    long long cle;
    int annee;
    int collision_id;
    int hauteur;
    int eq;
    struct Vehicule *vehicules;
    struct Accident *fg;
    struct Accident *fd;
}Accident;


Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite){
    Victime *n = malloc(sizeof(Victime));
    if (n == NULL)
        return liste;
    n->age = age;
    n->genre = genre;
    n->gravite = gravite;
    n->suivant = liste;
    return n;
}


Vehicule *ajouterVehicule(Vehicule *liste, int id, int type_trajet){
    Vehicule *n = malloc(sizeof(Vehicule));
    if (n == NULL){
        return liste;
    }
    n->vehicule_id = id;
    n->type_trajet = type_trajet;
    n->victimes = NULL;
    n->suivant = liste;
    return n;
}


Accident *creerAccident(int annee, int collision_id){
    Accident *n = malloc(sizeof(Accident));
    if (n == NULL)
        return NULL;
    n->annee = annee;
    n->collision_id = collision_id;
    n->cle = annee * 1000000LL + collision_id;
    n->hauteur = 1;
    n->vehicules = NULL;
    n->eq = 0;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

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

/*
Accident *insererAccident(Accident *a, Accident *n){
    if (a == NULL)
        return n;
    if (n->cle < a->cle)
        a->fg = insererAccident(a->fg, n);
    else if (n->cle > a->cle)
        a->fd = insererAccident(a->fd, n);
    return a;
}
*/

int hauteur(Accident* a) {
    if (a == NULL) {
        return -1;
    }
    return 1 + max(hauteur(a->fg), hauteur(a->fd));
}

Accident *obtenirAccident(Accident *a, long long cle){
    if (a == NULL)
        return NULL;
    if (cle == a->cle)
        return a;
    if (cle < a->cle)
        return obtenirAccident(a->fg, cle);
    return obtenirAccident(a->fd, cle);
}

Vehicule *obtenirVehicule(Accident *a, int id){
    if (a == NULL)
        return NULL;
    Vehicule *v = a->vehicules;
    while (v != NULL) {
        if (v->vehicule_id == id)
            return v;
        v = v->suivant;
    }
    return NULL;
}

//à modifier
/*
Accident *ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet, int age, int genre, int gravite){
    long long cle = annee * 1000000LL + collision_id;
    int *h = NULL;
    *h = 0;
    Accident *a = obtenirAccident(arbre, cle);
    if (a == NULL) {
        a = creerAccident(annee, collision_id);
        if (a == NULL)
            return arbre;
        arbre = insertionAVL(arbre, a, h);
    }
    
    Vehicule *v = obtenirVehicule(a, vehicule_id);
    if (v == NULL) {
        Vehicule *ancienneListe = a->vehicules;
        a->vehicules = ajouterVehicule(a->vehicules, vehicule_id, type_trajet);
        if (a->vehicules == ancienneListe)
            return arbre;
        v = a->vehicules;
    }
    Victime *ancienneListe = v->victimes;
    v->victimes = ajouterVictime(v->victimes, age, genre, gravite);
    if (v->victimes == ancienneListe)
        return arbre;
    return arbre;
}

*/
Accident *ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet,
                       int age, int genre, int gravite) {

    long long cle = annee * 1000000LL + collision_id;

    // Initialisation de la hauteur pour l'insertion AVL
    int h = 0;

    // Recherche de l'accident
    Accident *a = obtenirAccident(arbre, cle);

    // Si l'accident n'existe pas, on le crée et on l'insère
    if (a == NULL) {
        a = creerAccident(annee, collision_id);

        if (a == NULL)
            return arbre;

        arbre = insertionAVL(arbre, a, &h);

        // Récupération de l'accident dans l'arbre
        a = obtenirAccident(arbre, cle);
    }

    // Recherche du véhicule dans l'accident
    Vehicule *v = obtenirVehicule(a, vehicule_id);

    // Si le véhicule n'existe pas, on le crée
    if (v == NULL) {
        Vehicule *ancienneListe = a->vehicules;

        a->vehicules = ajouterVehicule(a->vehicules,
                                       vehicule_id, type_trajet);

        // Vérification de l'allocation mémoire
        if (a->vehicules == ancienneListe)
            return arbre;

        v = a->vehicules;
    }

    // Ajout de la victime au véhicule
    Victime *ancienneListe = v->victimes;

    v->victimes = ajouterVictime(v->victimes,
                                 age, genre, gravite);

    // Vérification de l'allocation mémoire
    if (v->victimes == ancienneListe)
        return arbre;

    return arbre;
}

Accident *rechercheAVL(Accident *a, long long cle){
    if ( a == NULL ){
        exit(1);
    }
    Accident *actuel = a;
    if ( actuel->cle == cle ){
        return actuel;
    } else if ( cle < actuel->cle ){
        return rechercheAVL(actuel->fg, cle);
    } else {
        return rechercheAVL(actuel->fd, cle);
    }
}

void affichage(Accident *a, long long cle){
    Accident *actuel = obtenirAccident(a, cle);
    if (actuel != NULL){
        printf("accident %lld, annee : %d \n", actuel->cle, actuel->annee);
    }
}


// à modifier
Accident *lireCSV(Accident *arbre, char *nomFichier){
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur ouverture fichier\n");
        return NULL;
    }

    char ligne[1024];
    int annee, collision_id, vehicule_id;
    int location, user_type, gravite, genre;
    int annee_naissance, type_trajet;

    fgets(ligne, sizeof(ligne), fichier);
    while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &collision_id, &vehicule_id, &location,
            &user_type, &gravite, &genre, &annee_naissance, &type_trajet)==9) {
        
        int age = annee - annee_naissance;
        arbre = ajouterLigne(arbre, annee, collision_id, vehicule_id, type_trajet, age, genre, gravite);
        long long cle = annee * 1000000LL + collision_id;
        affichage(arbre, arbre->cle);
    }
    fclose(fichier);
    return arbre;
}


int main(){
    Accident *arbre = NULL;

    arbre = lireCSV(arbre, "cy_crash_tech_small_sorted.csv");
    
    return 0;
}
