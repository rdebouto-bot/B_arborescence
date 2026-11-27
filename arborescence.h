#ifndef ARBORESCENCE_H
#define ARBORESCENCE_H

#define NOM_MAX     64
#define LIGNE_MAX   128
#define ENFANTS_MAX 32

typedef struct s_noeud
{
    char            nom[NOM_MAX];
    int             est_dossier;
    int             taille;              /* 0 pour un dossier */
    struct s_noeud *enfants[ENFANTS_MAX];
    int             nb_enfants;
} t_noeud;

/* parsing */
t_noeud *parser_arborescence(char lignes[][LIGNE_MAX], int nb_lignes,
                              int *index, int niveau);

/* statistiques (toutes recursives) */
int  compter_fichiers(t_noeud *n);
int  profondeur_max(t_noeud *n);
int  taille_totale(t_noeud *n);
void afficher_arbre(t_noeud *n, int niveau);

/* memoire */
void liberer_arbre(t_noeud *n);

#endif
