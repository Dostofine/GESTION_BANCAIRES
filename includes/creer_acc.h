#ifndef CREER_ACC_H
#define CREER_ACC_H
typedef struct{
    char NOM[15];
    char PRENOM[20];
    int PIN; 
    unsigned long ID;
    unsigned long SOLD;
}compte;
compte CreerNouveauCompte();
#endif