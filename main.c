#include <stdio.h>
#include "bibliotheque.h"
#include "interface.h"



int main() {
    chargerLivres();
    
    int choix;
    
    do {
        afficherMenu();
        printf("Votre choix : ");
        scanf("%d", &choix);
        viderBuffer();   // khatr staamlt scanf donc chtab9a \n lezm nfaskhha khatr fgets baed thez lkol
        
        switch(choix) {
            case 1:
                ajouterLivre();
                break;
            case 2:
                afficherTousLesLivres();
                break;
            case 3:
                rechercherLivre();
                break;
            case 4:
                modifierLivre();
                break;
            case 5:
                supprimerLivre();
                break;
            case 6:
                emprunterLivre();
                break;
            case 7:
                retournerLivre();
                break;
            case 8:
                afficherLivresDisponibles();
                break;
            case 9:
                afficherLivresEmpruntes();
                break;
            case 10:
                trierLivresParTitre();
                printf("Livres tries par titre avec succes !\n");
                break;
            case 0:
                sauvegarderLivres();
                printf("Donnees sauvegardees. Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez reessayer.\n");
        }
        
        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
        
    } while (choix != 0);
    
    return 0;
}
