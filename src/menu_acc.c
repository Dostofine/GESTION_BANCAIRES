#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "colores.h"
#include "menu_creer_connecter.h"
#include "creer_acc.h"
#include "text_styles.h"
#include "status.h"
#include "clear.h"
#include <stdbool.h>
int verifier_choice() {
    char buffer[20];
    while (1) {
        printf(STYLE_BOLD GREEN "    >Saisir un nombre valide :  " RESET);
        while(getchar() != '\n');
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 1 && isdigit(buffer[0]))
            return atoi(buffer);
        printf(RED "\n\n    ✗Choix incorrect. Sélectionnez une option valide.\n\n" RESET);
    }
}
void FaireDepot(unsigned long ID){
    unsigned int  montant;
    char filename[150];
    compte comp;
    sprintf(filename, "data/users_accs/%012lu.dat",ID);
    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);
    bool verifier_le_montant;
    char buffer1[20];
    while(1){
        verifier_le_montant=true;
        printf(STYLE_BLINK GREEN "\n  >Entrer le montant: "RESET);
        fgets(buffer1, sizeof(buffer1), stdin);
        for(int i=0;i<strlen((buffer1)-1);i++){
            if(!(buffer1[i]>='0' || buffer1[i]<='9')){
                verifier_le_montant=false;
            }
        }
        if(verifier_le_montant)
        {
            montant=atoi(buffer1);
            if(montant>0){
                comp.SOLD+=montant;
                break;
            }
        }
    }
    file = fopen(filename, "wb");
    fwrite(&comp, sizeof(compte), 1, file);
    fclose(file);
    clear();
}
void FaireRetrait(unsigned long ID){
    bool verifier_le_montant;
    unsigned int montant;
    char filename[150];
    compte comp;
    sprintf(filename, "data/users_accs/%012lu.dat",ID);
    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);
    char buffer[20];
    while(1){
        verifier_le_montant=true;
        printf(STYLE_BLINK GREEN "\n  >Entrer le montant: "RESET);
        fgets(buffer, sizeof(buffer), stdin);
        for(int i=0;i<strlen(buffer-1);i++){
            if(!(buffer[i]>='0' || buffer[i]<='9')){
                verifier_le_montant=false;
            }
        }
        if(verifier_le_montant)
        {
            montant=atoi(buffer);
            if(montant<=comp.SOLD){
                comp.SOLD-=montant;
                break;
            }
        }
    }
    file = fopen(filename, "wb");
    fwrite(&comp, sizeof(compte), 1, file);
    fclose(file);
    clear();
}
void Supprimer(unsigned long ID){
    char filename[100];
    unsigned long counter;
    sprintf(filename, "data/users_accs/%012lu.dat", ID);
    if (remove(filename) == 0) {
        FILE *file = fopen("data/program_data/counter.dat", "rb");
        fread(&counter, sizeof(unsigned long), 1, file);
        fclose(file);
        counter--;
        FILE *update = fopen("data/program_data/counter.dat", "wb");
        fwrite(&counter,sizeof(unsigned long), 1, update);
        fclose(update);
        MenuPourCreerOuConnecter();
    } else {
        clear();
        printf(RED "Erreur suppression!\n" RESET);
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
    printf(STYLE_BOLD  "\n Votre solde est %lu ." STYLE_RESET RESET,comp.SOLD);
}
void CompteMenu(unsigned long ID,int PIN){
    start:
    FILE *file = fopen("data/program_data/counter.dat", "rb");
    if (file != NULL) {
        StatistiquesGenerales();
    }
    fclose(file);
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
    switch (verifier_choice())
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
        goto start;
        break;
    }
}