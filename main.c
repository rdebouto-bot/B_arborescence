#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arborescence.h"

#define NB_LIGNES_MAX 256

int main(int argc, char *argv[])
{
    FILE   *f;
    char    lignes[NB_LIGNES_MAX][LIGNE_MAX];
    int     nb_lignes;
    int     index;
    t_noeud *racine;

    /* Verification des arguments */
    if (argc != 2)
    {
        fprintf(stderr, "Usage : %s <fichier>\n", argv[0]);
        return 1;
    }

    /* Ouverture du fichier */
    f = fopen(argv[1], "r");
    if (!f)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'\n", argv[1]);
        return 1;
    }

    /* Lecture de toutes les lignes */
    nb_lignes = 0;
    while (nb_lignes < NB_LIGNES_MAX &&
           fgets(lignes[nb_lignes], LIGNE_MAX, f))
    {
        /* Ignorer les lignes vides */
        if (lignes[nb_lignes][0] != '\n' && lignes[nb_lignes][0] != '\0')
            nb_lignes++;
    }
    fclose(f);

    if (nb_lignes == 0)
    {
        fprintf(stderr, "Erreur : fichier vide ou illisible\n");
        return 1;
    }

    /* Parsing : la racine est toujours la premiere ligne (niveau 0) */
    index  = 0;
    racine = parser_arborescence(lignes, nb_lignes, &index, 0);

    if (!racine)
    {
        fprintf(stderr, "Erreur : echec du parsing\n");
        return 1;
    }

    /* Affichage de l'arbre */
    afficher_arbre(racine, 0);
    printf("\n");

    /* Statistiques */
    printf("Nombre de fichiers : %d\n", compter_fichiers(racine));
    printf("Profondeur maximale : %d\n", profondeur_max(racine));
    printf("Taille totale : %d octets\n", taille_totale(racine));

    /* Liberation memoire */
    liberer_arbre(racine);

    return 0;
}
