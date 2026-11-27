#include "arborescence.h"

/*
 * Retourne la somme des tailles de tous les fichiers du sous-arbre.
 * Les dossiers ont une taille de 0 et ne contribuent pas.
 */
int taille_totale(t_noeud *n)
{
    int total;
    int i;

    if (!n)
        return 0;

    total = n->taille; /* 0 si dossier */

    for (i = 0; i < n->nb_enfants; i++)
        total += taille_totale(n->enfants[i]);

    return total;
}
