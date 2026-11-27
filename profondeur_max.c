#include "arborescence.h"

/*
 * Retourne la profondeur maximale sous le noeud n.
 * La profondeur est le nombre de niveaux d'enfants en dessous de n.
 * Un noeud sans enfants a une profondeur de 0.
 */
int profondeur_max(t_noeud *n)
{
    int max;
    int prof;
    int i;

    if (!n || n->nb_enfants == 0)
        return 0;

    max = 0;
    for (i = 0; i < n->nb_enfants; i++)
    {
        prof = 1 + profondeur_max(n->enfants[i]);
        if (prof > max)
            max = prof;
    }

    return max;
}
