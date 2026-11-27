#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arborescence.h"

/* Retourne le nombre d'espaces en debut de ligne (= niveau * 2). */
static int indentation(const char *ligne)
{
    int i = 0;
    while (ligne[i] == ' ')
        i++;
    return i;
}

/*
 * Analyse une ligne et remplit le noeud :
 *   - "dossier/"       -> est_dossier = 1, taille = 0
 *   - "fichier (N)"    -> est_dossier = 0, taille = N
 * Retourne 0 si la ligne est valide, -1 sinon.
 */
static int analyser_ligne(const char *ligne, t_noeud *n)
{
    int    debut = indentation(ligne);
    int    len;
    char   contenu[LIGNE_MAX];
    char   nom_tmp[NOM_MAX];
    int    taille_tmp;

    strncpy(contenu, ligne + debut, LIGNE_MAX - 1);
    contenu[LIGNE_MAX - 1] = '\0';

    /* Supprimer le \n final s'il existe */
    len = (int)strlen(contenu);
    if (len > 0 && contenu[len - 1] == '\n')
        contenu[--len] = '\0';

    /* Dossier : se termine par '/' */
    if (len > 0 && contenu[len - 1] == '/')
    {
        strncpy(n->nom, contenu, NOM_MAX - 1);
        n->nom[NOM_MAX - 1] = '\0';
        n->est_dossier = 1;
        n->taille      = 0;
        n->nb_enfants  = 0;
        return 0;
    }

    /* Fichier : format "nom (taille)" */
    if (sscanf(contenu, "%63s (%d)", nom_tmp, &taille_tmp) == 2)
    {
        strncpy(n->nom, nom_tmp, NOM_MAX - 1);
        n->nom[NOM_MAX - 1] = '\0';
        n->est_dossier = 0;
        n->taille      = taille_tmp;
        n->nb_enfants  = 0;
        return 0;
    }

    return -1; /* ligne mal formee */
}

/*
 * Construit recursivement l'arbre.
 * - lignes[]  : tableau de toutes les lignes du fichier
 * - nb_lignes : nombre total de lignes
 * - *index    : indice de la ligne courante (modifie en place)
 * - niveau    : indentation attendue pour les enfants directs
 */
t_noeud *parser_arborescence(char lignes[][LIGNE_MAX], int nb_lignes,
                              int *index, int niveau)
{
    t_noeud *n;
    int      ind_enfant;

    if (*index >= nb_lignes)
        return NULL;

    /* L'appelant a deja verifie que cette ligne appartient a ce niveau */
    n = malloc(sizeof(t_noeud));
    if (!n)
    {
        fprintf(stderr, "Erreur : allocation memoire echouee\n");
        exit(1);
    }

    if (analyser_ligne(lignes[*index], n) != 0)
    {
        fprintf(stderr, "Erreur : ligne mal formee : %s", lignes[*index]);
        free(n);
        exit(1);
    }
    (*index)++;

    /* Si c'est un dossier, consommer les enfants plus profonds */
    if (n->est_dossier)
    {
        while (*index < nb_lignes)
        {
            ind_enfant = indentation(lignes[*index]);
            /* Un enfant direct a exactement niveau + 2 espaces */
            if (ind_enfant <= niveau)
                break; /* fin du sous-arbre de ce dossier */

            if (n->nb_enfants >= ENFANTS_MAX)
            {
                fprintf(stderr, "Erreur : trop d'enfants (max %d)\n",
                        ENFANTS_MAX);
                exit(1);
            }
            /* Appel recursif pour chaque enfant direct */
            n->enfants[n->nb_enfants] =
                parser_arborescence(lignes, nb_lignes, index, ind_enfant);
            if (n->enfants[n->nb_enfants])
                n->nb_enfants++;
        }
    }

    return n;
}
