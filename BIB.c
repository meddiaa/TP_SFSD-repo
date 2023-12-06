//
// Created by meddi on 06/12/2023.
//
#include <stdio.h>
#include "BIB.h"
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "DATA.h"

void ouvrir(TÔF *F,char *nomf,char mode){
    FILE* f;
    Tentete buf;

    if (mode=='a'||mode=='A'){
        f=fopen(nomf,"r+b");
        if (f==NULL)
        {
            printf("Error while opening File\n");
        }else{
            fread(&(*F).entete,sizeof(Tentete),1,f);
            (*F).F=f;
        }
    }else{
        if(mode=='n'||mode=='N'){
            f=fopen(nomf,"wb+");
            if (f==NULL)
            {
                printf("Error while opening File\n");
            }else{
                buf.NumeroEnregInsere =0;
                buf.numDernierBloc =1;
                fwrite(&buf,sizeof(Tentete),1,f);
                (*F).F =f;
                (*F).entete=buf;
            }
        }else{
            printf("Error mode does not exist\n");
        }
    }
}

void Fermer(TÔF F){
    fseek(F.F ,0,SEEK_SET);
    fwrite(&(F.entete),sizeof(Tentete),1,F.F);
    fclose(F.F);
}


void ecrire_dir(TÔF *F,int i,Tbloc buf){
    rewind((*F).F);
    fseek((*F).F,(sizeof(Tentete)+(i-1)*sizeof(Tbloc)),SEEK_SET);
    fwrite(&buf,sizeof(Tbloc),1,(*F).F);
}

void lire_dir(TÔF F,int i,Tbloc *buf){
    rewind(F.F);
    fseek(F.F,(sizeof(Tentete)+(i-1)*sizeof(Tbloc)),SEEK_SET);
    fread(&(*buf),sizeof(Tbloc),1,F.F);
}

int entete(int i,TÔF F){
    if(i==1){
        //Retourne le numéro du dernier bloc
        return (F.entete.numDernierBloc);
    }
    if(i==2){
        //Retourne le nombre d'enreg inséré
        return (F.entete.NumeroEnregInsere);
    }
    //else {return 0;}
}

void Aff_entete(int i,int v,TÔF *F){
    if(i==1){
        (*F).entete.numDernierBloc=v;
    }
    if(i==2){
        (*F).entete.NumeroEnregInsere=v;
    }
}

int generer_entier(int x,int y) //générer un entier entre x et y
{
    return rand() % (y - x + 1) + x;
}

char* generer_nom(void) {
    char* nom = (char*)malloc(31 * sizeof(char));
    if (nom == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,50);
    strcpy(nom,Noms[temp]);
    return nom;
}

char *generer_prenom(void) {
    char* nom = (char*)malloc(31 * sizeof(char));
    if (nom == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,50);
    strcpy(nom,preoms[temp]);
    return nom;
}

char *generer_grade(void){
    char *grade = (char*)malloc(31 * sizeof(char));
    if (grade == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,18);
    strcpy(grade,grades[temp]);
    return grade;
}

char *generer_groupe_sanguin(void){
    char *groupe_sanguin = (char*)malloc(3 * sizeof(char));
    if (groupe_sanguin == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,7) ;
    strcpy(groupe_sanguin,grpSanguin[temp]);
    return groupe_sanguin;
}

char *generer_date_naissance(void){
    char *date = (char*)malloc(11 * sizeof(char));
    if (date == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int jour = generer_entier(1,29);
    int mois = generer_entier(1, 12);
    int annee = generer_entier(1942, 2003);
    sprintf(date, "%d/%d/%d", jour, mois, annee);
    return date;
}

char *generer_wilaya(void){
    char *wilaya = (char*)malloc(26 * sizeof(char));
    if (wilaya == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,57);
    strcpy(wilaya , wilayas[temp]);
    return wilaya;
}

char *generer_region(void){
    char *region_militaire = (char*)malloc(26 * sizeof(char));
    if (region_militaire == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,5);
    strcpy(region_militaire,regionMilitaire[temp]);
    return region_militaire;
}

char *generer_force(void){
    char *force_armee = (char*)malloc(51 * sizeof(char));
    if (force_armee == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    int temp = generer_entier(0,7);
    strcpy(force_armee,forcesArmee[temp]);
    return force_armee;
}

void dicho_index(int taille , int v , int *pos , bool *trouv ){
    int inf = 0 , sup = taille - 1 , mil ;
    *trouv = false ;
    while (inf <= sup && *trouv == false){
        mil = (inf + sup) / 2 ;
        if (tableau[mil].cle == v){
            *trouv = true ;
            *pos = mil ;
        }else if (tableau[mil].cle < v){
            inf = mil + 1 ;
        }else{
            sup = mil - 1 ;
        }
    }
    if (*trouv == false){
        *pos = inf ;
    }
}

void chargement_intial(TÔF *F, char *nomf, int n ) {
    int i = 0, j = 0 , pos , inter;
    bool trouv ;
    int temp;
    Tbloc buf;
    ouvrir(F, nomf, 'N');
    for (int k = 0; k < n; k++) {
        if (j < MAX_ENREG) {
            trouv = true;
            while(trouv){
                temp = generer_entier(111111, 999999) ;
                dicho_index(k, temp , &pos , &trouv) ;
            }

            buf.tab[j].matricule = temp ;
            strcpy(buf.tab[j].nom, generer_nom());
            strcpy(buf.tab[j].prenom, generer_prenom());
            strcpy(buf.tab[j].groupe_sanguin, generer_groupe_sanguin());
            strcpy(buf.tab[j].grade, generer_grade());
            strcpy(buf.tab[j].force_armee, generer_force());
            strcpy(buf.tab[j].region_militaire, generer_region());
            strcpy(buf.tab[j].date_naissance, generer_date_naissance());
            strcpy(buf.tab[j].wilaya_naissance, generer_wilaya());
            inter = k+1 ;

            while(inter > pos){
                tableau[inter] = tableau[inter-1] ;
                inter-- ;
            }

            tableau[pos].cle = buf.tab[j].matricule ;
            tableau[pos].nbloc = i+1 ;
            tableau[pos].dep = j;

            j++;
        }else{
            buf.nb = j;
            ecrire_dir(F, i+1, buf);
            i++;
            j = 1;

            trouv=true;
            while(trouv){
                temp = generer_entier(111111, 999999);
                dicho_index(k , temp , &pos , &trouv) ;
            }

            buf.tab[0].matricule =temp ;
            strcpy(buf.tab[0].nom, generer_nom());
            strcpy(buf.tab[0].prenom, generer_prenom());
            strcpy(buf.tab[0].groupe_sanguin, generer_groupe_sanguin());
            strcpy(buf.tab[0].grade, generer_grade());
            strcpy(buf.tab[0].force_armee, generer_force());
            strcpy(buf.tab[0].region_militaire, generer_region());
            strcpy(buf.tab[0].date_naissance, generer_date_naissance());
            strcpy(buf.tab[0].wilaya_naissance, generer_wilaya());
            inter = k+1 ;

            while(inter > pos){
                tableau[inter] = tableau[inter-1] ;
                inter-- ;
            }

            tableau[pos].cle = buf.tab[j].matricule ;
            tableau[pos].nbloc = i+1 ;
            tableau[pos].dep = j;
        }
    }

    buf.nb = j;
    ecrire_dir(F, i+1, buf); // Write the remaining records
    Aff_entete(1, i+1, F);
    Aff_entete(2, n, F);
    Fermer(*F); // Close the file
}

void Afficher(TÔF F, char *nomf) {
    int i = 1, j;
    Tbloc buf;
    ouvrir(&F, nomf, 'a');
    fseek(F.F , sizeof(Tentete) , SEEK_SET) ;
    printf("\n-->Le nombre d'enregistrements dans le fichier est :  %d\n\n", F.entete.NumeroEnregInsere);
    printf("-->Le numero du dernier bloc est :  %d\n", F.entete.numDernierBloc);
    while (i <= entete(1, F)) {
        printf("Bloc n: %d\n", i);
        lire_dir(F, i, &buf);
        j = 0;
        while (j < buf.nb) {
            // Afficher tous les champs de Tenreg
            printf("Matricule: %d\n", buf.tab[j].matricule);
            printf("Nom: %s\n", buf.tab[j].nom);
            printf("Prenom: %s\n", buf.tab[j].prenom);
            printf("Date de naissance: %s\n", buf.tab[j].date_naissance);
            printf("Wilaya de naissance: %s\n", buf.tab[j].wilaya_naissance);
            printf("Groupe sanguin: %s\n", buf.tab[j].groupe_sanguin);
            printf("Grade: %s\n", buf.tab[j].grade);
            printf("Force armee: %s\n", buf.tab[j].force_armee);
            printf("Region militaire: %s\n", buf.tab[j].region_militaire);
            printf("------------------------------------------------------\n");
            j++;
        }
        i++;
    }
    Fermer(F); // Close the file
}





