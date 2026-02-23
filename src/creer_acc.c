#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "menu_creer_connecter.h"
#include "creer_acc.h"
#include "colores.h"
#include "text_styles.h"
#include "connecter.h"
#include "clear.h"
#include <ctype.h>
int saisir_pin() {
    char buffer[20];
    while (1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf(STYLE_BOLD GREEN "\n    >Entrez votre PIN (4 Chiffres): " RESET);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 4 && isdigit(buffer[0]) && isdigit(buffer[1]) 
            && isdigit(buffer[2]) && isdigit(buffer[3]))
            return atoi(buffer);
        
        printf(RED "    ✗ PIN invalide! 4 chiffres uniquement.\n" RESET);
    }
}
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
    printf(STYLE_BOLD GREEN"\n    > Entrez votre nom: " RESET);
    scanf("%14s", comp.NOM);
    printf(STYLE_BOLD GREEN"\n    > Entrez votre prenom: " RESET);
    scanf("%14s", comp.PRENOM);
    comp.PIN=saisir_pin();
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
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar(); 
    clear();
    printf(GREEN "votre connetion infos :\n ID:%012lu \n PIN:%u\n" RESET ,comp.ID,comp.PIN);
    ConnecterCompte();
    return comp;
}