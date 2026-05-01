#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bibliotheque.h"
#include "interface.h"



Livre bibliotheque[MAX_LIVRES];
int nbLivres = 0;
int prochainId = 1;


void afficherLivre(Livre livre) {
    printf("ID: %d\n", livre.id);
    printf("Titre: %s\n", livre.titre);
    printf("Auteur: %s\n", livre.auteur);
    printf("Annee: %d\n", livre.annee);
    printf("Statut: %s\n", livre.disponible ? "Disponible" : "Emprunte");
    printf("----------------------------------------\n");
}

void ajouterLivre() {
    if (nbLivres >= MAX_LIVRES) {
        printf("La bibliotheque est pleine !\n");
        return;
    }
    Livre nouveau;
    nouveau.id = prochainId++;
    saisieChaine(nouveau.titre, MAX_CHAINE, "Titre du livre : ");
    saisieChaine(nouveau.auteur, MAX_CHAINE, "Auteur : ");
    int anneeValide = 0;
    while (!anneeValide) {
        nouveau.annee = saisieEntier("Annee de publication : ");
        if (nouveau.annee <= 2026) {
            anneeValide = 1;
        } else {
            printf("Erreur : l'annee doit etre 2026 ou moins.\n");
        }
    }
    nouveau.disponible = 1;
    bibliotheque[nbLivres++] = nouveau;
    printf("\nLivre ajoute avec succes ! (ID: %d)\n", nouveau.id);
}


void afficherTousLesLivres() {
	int i ;
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }
    printf("=== LISTE DE TOUS LES LIVRES ===\n");
    printf("Total : %d livre(s)\n\n", nbLivres);
    for (i = 0; i < nbLivres; i++) {
        afficherLivre(bibliotheque[i]);
    }
}



void rechercherLivre() {
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }
    int choix;
    printf("=== RECHERCHE DE LIVRE ===\n");
    printf("1. Rechercher par titre\n");
    printf("2. Rechercher par auteur\n");
    printf("Choix : ");
    scanf("%d", &choix);
    viderBuffer();
    char recherche[MAX_CHAINE];
    int trouve = 0;
    int i ;
    switch(choix) {
        case 1:
            saisieChaine(recherche, MAX_CHAINE, "Entrez le titre (ou partie) : ");
            printf("\nResultats pour \"%s\" :\n", recherche);
            for (i = 0; i < nbLivres; i++) {
                if (strstr(bibliotheque[i].titre, recherche) != NULL) {
                    afficherLivre(bibliotheque[i]);
                    trouve = 1;
                }
            }
            break;
            
        case 2:
            saisieChaine(recherche, MAX_CHAINE, "Entrez le nom de l'auteur (ou partie) : ");
            printf("\nResultats pour \"%s\" :\n", recherche);
            
            for (i = 0; i < nbLivres; i++) {
                if (strstr(bibliotheque[i].auteur, recherche) != NULL) {
                    afficherLivre(bibliotheque[i]);
                    trouve = 1;
                }
            }
            break;
            
        default:
            printf("Choix invalide.\n");
            return;
    }
    
    if (!trouve) {
        printf("Aucun livre trouve.\n");
    }
}

void emprunterLivre() {
	int i ;
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }
    int id;
    printf("=== EMPRUNT DE LIVRE ===\n");
    id = saisieEntier("ID du livre a emprunter : ");
    for (i = 0; i < nbLivres; i++) {
        if (bibliotheque[i].id == id) {
            if (bibliotheque[i].disponible) {
                bibliotheque[i].disponible = 0;
                printf("Livre \"%s\" emprunte avec succes !\n", bibliotheque[i].titre);
            } else {
                printf("Ce livre est deja emprunte.\n");
            }
            return;
        }
    }
    printf("Livre avec ID %d non trouve.\n", id);
}

void retournerLivre() {
	int i ;
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }
    int id;
    printf("=== RETOUR DE LIVRE ===\n");
    id = saisieEntier("ID du livre a retourner : ");
    for (i = 0; i < nbLivres; i++) {
        if (bibliotheque[i].id == id) {
            if (!bibliotheque[i].disponible) {
                bibliotheque[i].disponible = 1;
                printf("Livre \"%s\" retourne avec succes !\n", bibliotheque[i].titre);
            } else {
                printf("Ce livre etait deja disponible.\n");
            }
            return;
        }
    }
    printf("Livre avec ID %d non trouve.\n", id);
}

void afficherLivresDisponibles() {
    int count = 0;
    int i; 
    printf("=== LIVRES DISPONIBLES ===\n");
    for (i = 0; i < nbLivres; i++) {
        if (bibliotheque[i].disponible) {
            afficherLivre(bibliotheque[i]);
            count++;
        }
    }
    if (count == 0) {
        printf("Aucun livre disponible pour le moment.\n");
    } else {
        printf("Total disponible(s) : %d\n", count);
    }
}

void afficherLivresEmpruntes() {
    int count = 0;
    int i;
    printf("=== LIVRES EMPRUNTES ===\n");
    for (i = 0; i < nbLivres; i++) {
        if (!bibliotheque[i].disponible) {
            afficherLivre(bibliotheque[i]);
            count++;
        }
    }
    if (count == 0) {
        printf("Aucun livre emprunte pour le moment.\n");
    } else {
        printf("Total emprunte(s) : %d\n", count);
    }
}

void modifierLivre() {
    int i;
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }
    int id;
    printf("=== MODIFICATION DE LIVRE ===\n");
    id = saisieEntier("ID du livre a modifier : ");
    for (i = 0; i < nbLivres; i++) {
        if (bibliotheque[i].id == id) {

            printf("Livre trouvee :\n");
            afficherLivre(bibliotheque[i]);

            char ancienTitre[MAX_CHAINE];
            char ancienAuteur[MAX_CHAINE];
            int ancienneAnnee = bibliotheque[i].annee;

            strcpy(ancienTitre, bibliotheque[i].titre);
            strcpy(ancienAuteur, bibliotheque[i].auteur);

            printf("\n Nouvelles informations :\n");

            printf("Nouveau titre (click Entree pour garder) : ");
            fgets(bibliotheque[i].titre, MAX_CHAINE, stdin);
            bibliotheque[i].titre[strcspn(bibliotheque[i].titre, "\n")] = 0;

            if (strlen(bibliotheque[i].titre) == 0) {
                strcpy(bibliotheque[i].titre, ancienTitre);
            }

            printf("Nouvel auteur (click Entree pour garder) : ");
            fgets(bibliotheque[i].auteur, MAX_CHAINE, stdin);
            bibliotheque[i].auteur[strcspn(bibliotheque[i].auteur, "\n")] = 0;

            if (strlen(bibliotheque[i].auteur) == 0) {
                strcpy(bibliotheque[i].auteur, ancienAuteur);
            }

            char buffer[20];
            int annee;
            int ok = 0;

            while (!ok) {
                printf("Nouvelle annee (click Entree pour garder) : ");
                fgets(buffer, sizeof(buffer), stdin);

                if (buffer[0] == '\n') {
                    bibliotheque[i].annee = ancienneAnnee;
                    ok = 1;
                } else if (sscanf(buffer, "%d", &annee) == 1 && annee <= 2026) {
                    bibliotheque[i].annee = annee;
                    ok = 1;
                } else {
                    printf("Annee invalide \n");
                }
            }
			int modification = 0;

            if (strcmp(bibliotheque[i].titre, ancienTitre) != 0)
                modification = 1;

            if (strcmp(bibliotheque[i].auteur, ancienAuteur) != 0)
                modification = 1;

            if (bibliotheque[i].annee != ancienneAnnee)
                modification = 1;

            if (modification) {
                printf("Livre modifie avec succes !\n");
            } else {
                printf("Aucune modification effectuee.\n");
            }

            return;
        }
    }

    printf("Livre avec ID %d non trouve.\n", id);
}


void supprimerLivre() {
	int i,j;
    if (nbLivres == 0) {
        printf("Aucun livre dans la bibliotheque.\n");
        return;
    }

    int id;
    printf("=== SUPPRESSION DE LIVRE ===\n");
    id = saisieEntier("ID du livre a supprimer : ");

    for (i = 0; i < nbLivres; i++) {
        if (bibliotheque[i].id == id) {
            if (bibliotheque[i].disponible == 0) {
                printf("Impossible de supprimer ce livre car il est actuellement emprunte.\n");
                return;
            }
            for (j = i; j < nbLivres - 1; j++) {
                bibliotheque[j] = bibliotheque[j + 1];
            }

            nbLivres--;
            sauvegarderLivres();

            printf("Livre supprime avec succes.\n");
            return;
        }
    }

    printf("Livre avec ID %d non trouve.\n", id);
}


void sauvegarderLivres() {
	int i;
    FILE *fichier = fopen(FICHIER_LIVRES, "w");
    
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }
    
    fprintf(fichier, "%d\n", prochainId);
    for (i = 0; i < nbLivres; i++) {
        fprintf(fichier, "%d;%s;%s;%d;%d\n",
                bibliotheque[i].id,
                bibliotheque[i].titre,
                bibliotheque[i].auteur,
                bibliotheque[i].annee,
                bibliotheque[i].disponible);
    }
    
    fclose(fichier);
    printf(" sauvegardes fait dans %s\n", FICHIER_LIVRES);
}

void chargerLivres() {
    FILE *fichier = fopen(FICHIER_LIVRES, "r");
    
    if (fichier == NULL) {
        printf("Aucune donnee trouvee \n");
        return;
    }
    
    fscanf(fichier, "%d\n", &prochainId);
    
    nbLivres = 0;
    char ligne[500];
    
    while (fgets(ligne, sizeof(ligne), fichier) && nbLivres < MAX_LIVRES) {
        Livre livre;
        if (sscanf(ligne, "%d;%99[^;];%99[^;];%d;%d",
                   &livre.id,
                   livre.titre,
                   livre.auteur,
                   &livre.annee,
                   &livre.disponible) == 5) {
            bibliotheque[nbLivres++] = livre;
        }
    }
    
    fclose(fichier);
    printf("%d livre(s) charges depuis %s\n", nbLivres, FICHIER_LIVRES);
}

void trierLivresParTitre() {
	int i,j;
    for (i = 0; i < nbLivres - 1; i++) {
        for (j = 0; j < nbLivres - i - 1; j++) {
            if (strcmp(bibliotheque[j].titre, bibliotheque[j + 1].titre) > 0) {
                Livre temp = bibliotheque[j];
                bibliotheque[j] = bibliotheque[j + 1];
                bibliotheque[j + 1] = temp;
            }
        }
    }
}
