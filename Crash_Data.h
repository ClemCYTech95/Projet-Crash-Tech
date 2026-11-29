#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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
    struct Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
}Accident;

Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite);
Vehicule *ajouterVehicule(Vehicule *liste, int id, int type_trajet);
Accident *creerAccident(int annee, int collision_id);
Accident *insererAccident(Accident *a, Accident *n);
Accident *obtenirAccident(Accident *a, long long cle);
Vehicule *obtenirVehicule(Accident *a, int id);
void lireCSV(Accident **arbre, char *nomFichier);
int main();
