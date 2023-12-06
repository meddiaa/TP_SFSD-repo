//
// Created by meddi on 05/12/2023.
//

#ifndef TP_SFSD_BIB_H
#define TP_SFSD_BIB_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>



// les constantes utilisée
#define MAX_ENREG 1024
#define MAX_BLOC 868
#define MAX_INDEX 888888


// les structures utilisée
typedef struct{
    int cle;
    int nbloc,dep;
}enreg_index;

static enreg_index tableau[MAX_INDEX];


typedef struct
{
    int matricule;
    char nom[31];
    char prenom[31];
    char date_naissance[11];
    char wilaya_naissance[30];
    char groupe_sanguin[3];
    char grade[31];
    char force_armee[51];
    char region_militaire[31];
}Tenreg;

typedef struct {
    Tenreg tab[MAX_ENREG];
    int nb;
}Tbloc;

typedef struct {
    int numDernierBloc;
    int NumeroEnregInsere;
}Tentete;


typedef struct {
    FILE *F;
    Tentete entete;
}TÔF;


// les fonctions utilisée dans le TP
    // les machines abstraites
void ouvrir(TÔF *F,char *nomf,char mode);
void Fermer(TÔF F);
void ecrire_dir(TÔF *F,int i,Tbloc buf);
void lire_dir(TÔF F,int i,Tbloc *buf);
int entete(int i,TÔF F);
void Aff_entete(int i,int v,TÔF *F);

    // les modules
int generer_entier(int x,int y);

char *generer_nom(void);

char *generer_grade(void);

char *generer_force(void);

char *generer_prenom(void);

char *generer_groupe_sanguin(void);

char *generer_date_naissance(void);

char *generer_wilaya(void);

char *generer_region(void);

void dicho_index(int taille , int v , int *pos , bool *trouv );

void chargement_intial(TÔF *F, char *nomf, int n );

void Afficher(TÔF F, char *nomf);



#endif //TP_SFSD_BIB_H
