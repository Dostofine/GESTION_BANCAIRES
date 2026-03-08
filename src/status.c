#include <stdio.h>
#include <limits.h>
#include "colores.h"
#include "text_styles.h"
#include "creer_acc.h"
#include "status.h"
unsigned long counter;
unsigned int solde_maximum=0,solde_minimum=UINT_MAX;
unsigned long ID_solde_maximum,ID_solde_minimum;
int NombreTotalComptes(){
    FILE *file= fopen("data/program_data/counter.dat","rb");
    if(file != NULL){
        fread(&counter, sizeof(unsigned long), 1, file);
        fclose(file);
    }
    return counter-1;
}
unsigned int SoldeTotal(int N_Total_comptes){
    compte comp;
    char filename[150];
    unsigned long temp=counter;
    unsigned int solde_total=0;
    for(int i=0;i<N_Total_comptes;i++){
            sprintf(filename, "data/users_accs/%012lu.dat",temp);
            FILE *file = fopen(filename, "rb");
            if(file == NULL){ temp--; continue; }
            fread(&comp, sizeof(compte), 1, file);
            fclose(file);
            solde_total+=comp.SOLD;
            temp--;
    }
    return solde_total;
}
void  SoldeEtIDCompteSoldeMaximum(int N_Total_comptes){
    solde_maximum=0;
    solde_minimum=UINT_MAX;
    compte comp;
    char filename[150];
    unsigned long temp=counter;
    for(int i=0;i<N_Total_comptes;i++){
            sprintf(filename, "data/users_accs/%012lu.dat",temp);
            FILE *file = fopen(filename, "rb");
            if(file == NULL){ temp--; continue; }
            fread(&comp, sizeof(compte), 1, file);
            fclose(file);
            if(comp.SOLD>solde_maximum){
                solde_maximum=comp.SOLD;
                ID_solde_maximum=comp.ID;
            }
            temp--;
    }
}
void  SoldeEtIDCompteSoldeMinimum(int N_Total_comptes){
    compte comp;
    char filename[150];
    unsigned long temp=counter;
    for(int i=0;i<N_Total_comptes;i++){
            sprintf(filename, "data/users_accs/%012lu.dat",temp);
            FILE *file = fopen(filename, "rb");
            if(file == NULL){ temp--; continue; }
            fread(&comp, sizeof(compte), 1, file);
            fclose(file);
            if(comp.SOLD<solde_minimum){
                solde_minimum=comp.SOLD;
                ID_solde_minimum=comp.ID;
            }
            temp--;
    }
}
void StatistiquesGenerales(){
    int n = NombreTotalComptes();
    SoldeEtIDCompteSoldeMaximum(n+1);
    SoldeEtIDCompteSoldeMinimum(n+1);
    unsigned int total = SoldeTotal(n+1);
    float moyenne = total / (float)n;
    printf("\n\n");
    printf(
        YELLOW"       ╔══════════════════════════════════════════════╗\n"RESET
        GREEN "       ║            STATISTIQUES GÉNÉRALES            ║\n"RESET
        YELLOW"       ╠══════════════════════════════════════════════╣\n"RESET
        GREEN "         Nombre total de comptes  : [ %d ]            \n"RESET
        YELLOW"         Solde total de la banque : [ %u ] DH         \n"RESET
        GREEN "         Moyenne des soldes       : [ %.2f ] DH       \n"RESET
        YELLOW"                                                     \n"RESET
        GREEN "         Compte avec solde maximum :                  \n"RESET
        YELLOW"             ID    : [ %012lu ]                        \n"RESET
        GREEN "             Solde : [ %u ] DH                         \n"RESET
        YELLOW"                                                     \n"RESET
        GREEN "         Compte avec solde minimum :                  \n"RESET
        YELLOW"             ID    : [ %012lu ]                        \n"RESET
        GREEN "             Solde : [ %u ] DH                         \n"RESET
        YELLOW"       ╚══════════════════════════════════════════════╝\n"RESET
        , n, total, moyenne, ID_solde_maximum, solde_maximum, ID_solde_minimum, solde_minimum
    );
}