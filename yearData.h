#define PREMIERE_ANNEE 2005
#define NB_ANNEES 20
#define NB_ACCIDENTS_MAX 1286097
#define NB_ACCIDENTS_ANNEE 100000 /* A AUGMENTER SI BESOIN */

typedef struct {
    int annee;                      /* Case année */
    char tab[NB_ACCIDENTS_ANNEE];   /* Pour comparer avec le numéro de la ligne lue */
    int accidents;                  /* Nombre d'accidents */
    int indemnes;                   /* Nombre de personnes indemnes */
    int morts;                      /* Nombre de morts */
    int blesses_graves;             /* Nombre de blessés graves */
    int blesses_legers;             /* Nombre de blessés légers */
} Annee;

int yearData(char* nomFichier, int annee);
void affichageAnnee(Annee tableau[], int annee);
int menuYearData(char* nomFichier);
void vide_buffer();