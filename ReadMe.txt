Pour compiler, il suffit de taper "make".

make va lancer les commandes de compilation suivantes :

- Compiler les fichiers sources (.c) en fichiers objet (.o)

Exemple : "gcc -c yearData.c -o yearData.o"

- Assembler les fichiers objets (édition de liens) pour créer un fichier exécutable (.exe)

Exemple : "gcc main.o yearData.o ageData.o -o crashTech.exe"

Pour exécuter le programme, il suffit de taper la ligne de commande suivante :

Syntaxe ./crashTech type_de_traitement nom_fichier_à_traiter

Exemple : "./crashTech YEAR_DATA cy_crash_tech_big_shuffled.csv"

Les fichiers disponibles :

cy_crash_tech_big_shuffled.csv
cy_crash_tech_big_sorted.csv
cy_crash_tech_small_shuffled.csv
cy_crash_tech_small_sorted.csv
cy_crash_tech_small2_shuffled.csv
cy_crash_tech_small2_sorted.csv

Le fichier à traiter doit être stocké au même endroit que le programme.

Type de traitement :

YEAR_DATA

Pour chaque année entre 2005 et 2024 (comprises), le programme affiche le nombre d’accidents total et les nombres des différents types de sévérités (morts, ...). Le choix de l'année est demandé à l'utilisateur. Il peut afficher plusieurs années, une à la fois.

AGE_DATA

Pour chaque âge lors de l’accident, on pourra obtenir les statistiques liées aux types de personnes (piéton, passager ou conducteur) et au genre. Une pyramide des âges sera affichée (visualisation des pourcentages par âge).

L’utlisateur peut choisir s’il veut consulter les statistiques des types de personnes ou de genres par âge.
Il peut également rajouter des filtres (n’afficher qu’un type de victime ou qu’un seul genre).
Exemple : Consulter la répartition pour les différents âges des femmes qui était piétonnes.

CRASH_DATA

L’utilisateur doit indiquer l’année et l’ID de l’accident et le programme doit pouvoir lui fournir un récapitulatif de l’accident : La liste des véhicules impliqués et leurs types de trajets.Pour chaque vehicule impliqué, la liste des victimes associée à ce véhicule avec leur âge, leur genre et la severité de la blessure.

Pour faire le ménage, il suffit de taper "make clean".

Cette commande va supprimer tous les fichiers objets (.o) et exécutables (.exe).