#ifndef LIVRE_H
#define LIVRE_H

#define MAX_LIVRES 1000
#define MAX_CHAINE 100
#define FICHIER_LIVRES "bibliotheque.txt"

typedef struct {
    int id;
    char titre[MAX_CHAINE];
    char auteur[MAX_CHAINE];
    int annee;
    int disponible; // 1=dispo, 0=lee
} Livre;

#endif
