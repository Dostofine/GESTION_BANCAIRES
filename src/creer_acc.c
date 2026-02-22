#include <stdio.h>
#include <string.h>
#include "menu_creer_connecter.h"
#include "creer_acc.h"
#include "colores.h"
#include "text_styles.h"
#include "connecter.h"
#include "clear.h"
compte CreerNouveauCompte(){
    compte comp;
    //count existing accounts for the ID

    unsigned long counter = 1;
    FILE *counter_file = fopen("data/program_data/counter.dat", "rb");
    if (counter_file != NULL) {
        fread(&counter, sizeof(unsigned long), 1, counter_file);
        fclose(counter_file);
    }

    //take the user ifos
    printf("    >Entrez votre nom: ");
    scanf("%14s", comp.NOM);
    printf("    >Entrez votre prenom: ");
    scanf("%14s", comp.PRENOM);
    do{
            printf("    >Entrez votre PIN (4 Chiffres): ");
            scanf("%d",&comp.PIN);
    }while(comp.PIN < 1000 || comp.PIN > 9999);
    comp.ID = counter;
    comp.SOLD=0;
    //creat the acc
    char filename[150];
    sprintf(filename, "data/users_accs/%012lu.dat", comp.ID);
    FILE *file = fopen(filename, "wb");
    fwrite(&comp, sizeof(compte), 1, file);
    fclose(file);

    //update the counter
    counter++;
    FILE *update = fopen("data/program_data/counter.dat", "wb");
    fwrite(&counter, sizeof(unsigned long), 1, update);
    fclose(update);
    //print the connection infos to the user 
    printf(STYLE_BOLD YELLOW"\n> Appuyez sur une touche pour continuer... " RESET);
    while(getchar() != '\n'); 
    getchar(); 
    clear();
    printf(GREEN "votre connetion infos :\n ID:%012lu \n PIN:%u\n" RESET ,comp.ID,comp.PIN);
    ConnecterCompte();
    return comp;
}