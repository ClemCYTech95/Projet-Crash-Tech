#include <stdio.h>
#include <stdlib.h>

typedef struct Age{
    int age;
    int nbr_type1;   // 1 = conducteur
    int nbr_type2;   // 2 = passager
    int nbr_type3;   // 3 = pieton
    int nbr_gender1; // 1 = homme
    int nbr_gender2; // 2 = femme
}Age;

typedef struct Chainon{
    Age e;
    struct Chainon *suivant;
}Chainon;

void ajoutStat(Chainon *p, int type, int genre);
Chainon *creationChainon(int age, int type, int genre);
int calculAge(int annee, int naissance);
Chainon *insertion(Chainon *p, int age,int type, int genre);
float statType(Chainon *p, int type);
float statGender(Chainon *p, int genre);
void affichageAge(Chainon *p, int reponse_tranche, int ageMin, int ageMax, int pas);
void affichageAge2(Chainon *p, int reponse_genre, int reponse_type, int reponse_tranche, int ageMin, int ageMax, int pas);
void ouvrirFichier(char* nomFichier, int t1, int t2, int g1, int g2, int reponse_genre, int reponse_pyramide, int reponse_type, int reponse_tranche, int ageMin, int ageMax, int pas);
void viderBuffer();
int menuAge(char *nomFichier);
