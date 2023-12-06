#include <stdio.h>
#include "BIB.h"
#include "./BIB.C"
int main() {
    TÔF F;
    srand(time(NULL));
    char *nomf = "fichier_TOF.txt";
    int n = 2050;
    chargement_intial(&F, nomf, n); // Load initial data into the file
    Afficher(F, nomf);

    /*for(int k=0;k<n;k++)
    {
        printf("Matricule : %d \t nbloc: %d \t deplacement:%d \n",tableau[k].cle,tableau[k].nbloc,tableau[k].dep);
    }*/
    return 0;
}
