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

Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite);
Vehicule *ajouterVehicule(Vehicule *liste, int id, int type_trajet);
Accident *creerAccident(int annee, int collision_id);
void viderBuffer();
int min(int a, int b);
int max(int a, int b);
Accident* rotationGauche(Accident* a);
Accident* rotationDroite(Accident* a);
Accident* doubleRotationDroite(Accident* a);
Accident* doubleRotationGauche(Accident* a);
Accident* equilibrageAVL(Accident* a);
Accident* insertionAVL(Accident* a, Accident *n, int *h);
int hauteur(Accident* a);
Accident *obtenirAccident(Accident *a, long long cle);
Vehicule *obtenirVehicule(Accident *a, int id);
Accident *ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet, int age, int genre, int gravite);
Accident *rechercheAVL(Accident *a, long long cle);
void affichage(Accident *a, int reponse_collision, int reponse_annee);
void afficherAVL(Accident *a );
Accident *lireCSV(Accident *arbre, char *nomFichier);
void menuCrash(Accident *arbre);