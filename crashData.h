#include <stdio.h>
#include <stdlib.h>

//Liste chainée représentant une victime dans un véhicule
typedef struct Victime{
    int age;
    int genre;
    int gravite;
    struct Victime *suivant;
}Victime;

//Liste chainée représentant un véhicule dans un accident
typedef struct Vehicule{
    int vehicule_id;
    int type_trajet;
    struct Victime *victimes;  //tête de la liste des victimes du véhicule
    struct Vehicule *suivant;
}Vehicule;

//Noeud de l'AVL représentant un accident
typedef struct Accident{
    long long cle;              //Identifiant unique de l'accident
    int annee;
    int collision_id;
    int eq;
    struct Vehicule *vehicules; //tête de la liste des véhicules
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
Accident *obtenirAccident(Accident *a, long long cle);
Vehicule *obtenirVehicule(Accident *a, int id);
Accident *ajouterLigne(Accident *arbre, int annee, int collision_id, int vehicule_id, int type_trajet, int age, int genre, int gravite);
void affichage(Accident *a, int reponse_collision, int reponse_annee);
Accident *lireCSV(Accident *arbre, char *nomFichier);
void libererAccidents(Accident *arbre);
void menuCrash(Accident *arbre);
