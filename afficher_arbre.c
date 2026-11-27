#include <stdio.h>
#include "arborescence.h"

/*
 * Reaffiche l'arbre avec l'indentation d'origine (2 espaces par niveau).
 * niveau = 0 pour la racine.
 */
void afficher_arbre(t_noeud *n, int niveau)
{
    int i;

    if (!n)
        return;

    /* Indentation : 2 espaces par niveau */
    for (i = 0; i < niveau * 2; i++)
        printf(" ");

    if (n->est_dossier)
        printf("%s\n", n->nom);
    else
        printf("%s (%d)\n", n->nom, n->taille);

    /* Delegation recursive a chaque enfant */
    for (i = 0; i < n->nb_enfants; i++)
        afficher_arbre(n->enfants[i], niveau + 1);
}
