#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H
#include "livre.h"




extern Livre bibliotheque[];
extern int nbLivres;
extern int prochainId;

void chargerLivres();
void sauvegarderLivres();
void ajouterLivre();
void afficherTousLesLivres();
void afficherLivre(Livre livre);
void rechercherLivre();
void emprunterLivre();
void retournerLivre();
void afficherLivresDisponibles();
void afficherLivresEmpruntes();
void modifierLivre();
void supprimerLivre();
void trierLivresParTitre();

#endif
