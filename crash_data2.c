#include <stdio.h>
#include <stdlib.h>
#include <string.h>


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
    if (n == NULL)
        return liste;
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
    n->eq = 0;
    n->vehicules = NULL;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

int max(int a, int b){
    return (a>b) ? a : b;
}

Accident *rotationGauche(Accident *a){
    Accident *pivot=a->fd;
    a->fd= pivot->fg;
    pivot->fg=a;
    return pivot;
}

Accident *rotationDroite(Accident *a){

    Accident *pivot=a->fg;
    a->fg= pivot->fd;
    pivot->fd=a;
    return pivot;
}

Accident *doubleRotationDroite(Accident *a){
    a->fg=rotationGauche(a->fg);
    a=rotationDroite(a);
    return a;
}

Accident *doubleRotationGauche(Accident *a){
    a->fd=rotationDroite(a->fd);
    a=rotationGauche(a);
    return a;
}

Accident *equilibrage(Accident *a){
    
    if(a->eq == 2){  // sous arbre droit plus profond
            if(a->fd->eq == -1){
                return doubleRotationGauche(a);
            }
            else{
                return rotationGauche(a);
            }
    }
    else if(a->eq == -2){ // sous arbre gauche plus profond
            if(a->fg->eq == 1){
                return doubleRotationDroite(a); 
            }
            else {
                return rotationDroite(a);
            }
    }
    return a;
}

Accident *insererAccident(Accident *a, Accident *n, int *h){
    
    if (a == NULL){
     //  *h = 1;
        return n;
    } else if (n->cle < a->cle){
       printf("Bonjour gauche\n");
        a->fg = insererAccident(a->fg, n, h);
       // *h = -*h;
    } else if (n->cle > a->cle){
        printf("Bonjour droite \n");
        a->fd = insererAccident(a->fd, n, h);
    } 

   /* if ( *h != 0){
        a->eq = a->eq + *h;
        a = equilibrage(a);
        if ( a->eq == 0){
            *h = 0;
        } else {
            *h = 1;
        }
    }*/
    return a;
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

Accident * ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet, int age, int genre, int gravite){
    int h = 0;
    long long cle = annee * 1000000LL + collision_id;
    if (arbre == NULL) {
        arbre = creerAccident(annee, collision_id);
        return arbre;
    }
    Accident *a = obtenirAccident(arbre, cle);
   // printf("\n adresse retour %p \n", a);
    int b;
   
        scanf("%d",&b);
    if(a==NULL){
        Accident *n=creerAccident(annee, collision_id);
        arbre = insererAccident(arbre,n, &h);
    }
    return arbre;
    /*Vehicule *v = obtenirVehicule(a, vehicule_id);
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
        return arbre;*/
    return arbre;
}

void afficheAVL(Accident * arbre ){
    if(arbre!=NULL){
        afficheAVL(arbre->fg);
        printf("%lld \n",arbre->cle);
        afficheAVL(arbre->fd);
    }
}

void lireCSV(Accident **arbre, FILE *f){
    fopen("f", "r");
    if (f == NULL) {
        printf("Erreur ouverture fichier\n");
        return;
    }
    char ligne[1024];
    int annee, collision_id, vehicule_id;
    int location, user_type, gravite, genre;
    int annee_naissance, type_trajet;
    int b;
    fgets(ligne, sizeof(ligne), f);
    while ( fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &collision_id, &vehicule_id, &location,
            &user_type, &gravite, &genre, &annee_naissance, &type_trajet)==9) {
         
        int age = annee - annee_naissance;
        *arbre = ajouterLigne(*arbre, annee, collision_id, vehicule_id, type_trajet, age, genre, gravite);
              
 
    }
    afficheAVL(* arbre );
    fclose(f);
}


//int hauteur(Accident *a)



int main(){
    FILE *f = fopen("cy_crash_tech_big_sorted.csv", "r");


    Accident *arbre = NULL;

    lireCSV(&arbre, f);

    return 0;
}
