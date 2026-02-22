#include <stdlib.h>
#include <stdio.h>
#include "colores.h"
#include "menu_creer_connecter.h"
#include "creer_acc.h"
#include "text_styles.h"
#include "status.h"
#include "clear.h"
void FaireDepot(unsigned long ID){
    float montant;
    char filename[150];
    compte comp;
    sprintf(filename, "data/users_accs/%012lu.dat",ID);
    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);
    do{
        printf("Entrer le montant: ");
        scanf("%f",&montant);
    }while(montant<=0);
    comp.SOLD+=montant;
    file = fopen(filename, "wb");
    fwrite(&comp, sizeof(compte), 1, file);
    fclose(file);
    clear();
}
void FaireRetrait(unsigned long ID){
    float montant;
    char filename[150];
    compte comp;
    sprintf(filename, "data/users_accs/%012lu.dat",ID);
    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);
    do{
        printf("Entrer le montant: ");
        scanf("%f", &montant);
    }while(montant <= 0 || montant > comp.SOLD);
    comp.SOLD-=montant;
    file = fopen(filename, "wb");
    fwrite(&comp, sizeof(compte), 1, file);
    fclose(file);
    clear();
}
void Supprimer(unsigned long ID){
    char filename[100];
    long long counter;
    sprintf(filename, "data/users_accs/%012lu.dat", ID);
    if (remove(filename) == 0) {
        counter--;
        FILE *update = fopen("data/program_data/counter.dat", "wb");
        fwrite(&counter, sizeof(long long), 1, update);
        fclose(update);
        MenuPourCreerOuConnecter();
    } else {
        clear();
        printf("Erreur suppression!\n");
    }
}
void Consulter(unsigned long ID){
    char filename[150];
    compte comp;
    sprintf(filename, "data/users_accs/%012lu.dat",ID);
    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);
    clear();
    printf("Votre solde est %lu .",comp.SOLD);
}
void CompteMenu(unsigned long ID,int PIN){
    start:
    FILE *file = fopen("data/program_data/counter.dat", "rb");
    if (file != NULL) {
        StatistiquesGenerales();
    }
    fclose(file);
    int user_choice;
    printf("\n\n");
    printf(
        GREEN "       ╔══════════════════════════════════════════════╗\n" RESET
        YELLOW"       ║                 MENU COMPTE                  ║\n" RESET
        GREEN "       ╠══════════════════════════════════════════════╣\n" RESET
        YELLOW"       ║ 1) Faire un dépôt (montant positif)          ║\n" RESET
        GREEN "       ║ 2) Faire un retrait (solde suffisant)        ║\n" RESET
        YELLOW"       ║ 3) Consulter le solde                        ║\n" RESET
        GREEN "       ║ 4) Se déconnecter                            ║\n" RESET
        YELLOW"       ║ 5) Supprimer un compte                       ║\n" RESET
        GREEN "       ╚══════════════════════════════════════════════╝\n" RESET
    );
    printf(">Saisir un nombre valide : ");
    scanf("%d",&user_choice);
    switch (user_choice)
    {
    case 1:
        FaireDepot(ID);
        goto start;
        break;
    case 2:
        FaireRetrait(ID);
        goto start;
        break;
    case 3:
        Consulter(ID);
        goto start;
        break;
    case 4:
        MenuPourCreerOuConnecter();
        break;
    case 5:
        Supprimer(ID);
        goto start;
        break;
    default:
        printf("Choix incorrect. Sélectionnez une option valide.\n");
        break;
    }
}