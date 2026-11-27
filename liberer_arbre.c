#include <stdlib.h>
#include "arborescence.h"

/*
 * Libere recursivement tous les noeuds du sous-arbre.
 * Libere d'abord les enfants, puis le noeud lui-meme (post-ordre).
 */
void liberer_arbre(t_noeud *n)
{
    int i;

    if (!n)
        return;

    for (i = 0; i < n->nb_enfants; i++)
        liberer_arbre(n->enfants[i]);

    free(n);
}
