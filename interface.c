#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void afficherMenu() {
    clearScreen();
    printf("========================================\n");
    printf("    GESTION DE BIBLIOTHEQUE\n");
    printf("========================================\n");
    printf("1. Ajouter un nouveau livre\n");
    printf("2. Afficher tous les livres\n");
    printf("3. Rechercher un livre\n");
    printf("4. Modifier un livre\n");
    printf("5. Supprimer un livre\n");
    printf("6. Emprunter un livre\n");
    printf("7. Retourner un livre\n");
    printf("8. Afficher les livres disponibles\n");
    printf("9. Afficher les livres empruntes\n");
    printf("10. Trier les livres par titre\n");
    printf("0. Sauvegarder et quitter\n");
    printf("========================================\n");
}

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void saisieChaine(char *chaine, int taille, const char *message) {
    printf("%s", message);
    fgets(chaine, taille, stdin);
    chaine[strcspn(chaine, "\n")] = 0;
    while (strlen(chaine) == 0) {
        printf("Ce champ est obligatoire. %s", message);
        fgets(chaine, taille, stdin);
        chaine[strcspn(chaine, "\n")] = 0;
    }
}

int saisieEntier(const char *message) {
    int valeur;
    char buffer[100];
    while (1) {
        printf("%s", message);
        fgets(buffer, sizeof(buffer), stdin);
        
        if (sscanf(buffer, "%d", &valeur) == 1) {
            return valeur;
        }
        printf("Veuillez entrer un nombre valide.\n");
    }
}
