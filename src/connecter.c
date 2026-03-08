#include <stdio.h>
#include <stdbool.h>
#include "menu_creer_connecter.h"
#include "creer_acc.h"
#include "menu_acc.h"
#include "text_styles.h"
#include "colores.h"
unsigned long user_ID;
int user_PIN;
bool verifier_user_ID,verifier_user_PIN;
int CompteExist(unsigned long user_ID){
    char filename[150];
    sprintf(filename, "data/users_accs/%012lu.dat", user_ID);
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf(STYLE_BOLD RED"\nLe compte avec cet identifiant est introuvable!\n" STYLE_RESET RESET);
        return 0; //not found
    }
    fclose(file);
    return 1; //found
}
int VerifierPIN(unsigned long user_ID,int user_PIN){
    char filename[100];
    compte comp;

    sprintf(filename, "data/users_accs/%012lu.dat", user_ID);

    FILE *file = fopen(filename, "rb");
    fread(&comp, sizeof(compte), 1, file);
    fclose(file);

    if (comp.PIN == user_PIN) {
        return 1; //correct
    } else {
        printf(STYLE_BOLD RED "Code PIN incorrect.\n" STYLE_RESET RESET);
        return 0; //incorrect
    }
}
void ConnecterCompte(){
    verifier_user_ID=0;
    verifier_user_PIN=0;
    do{
        printf(GREEN "Entrer votre ID: " RESET);
        scanf("%lu",&user_ID);
        verifier_user_ID=CompteExist(user_ID);
    }while(verifier_user_ID==0);
    int chances=3;
    while(chances!=0){
        printf("Il vous reste %d chances.\n",chances);
        printf(GREEN "Entrer votre compte PIN: " RESET);
        scanf("%d", &user_PIN);
        verifier_user_PIN=VerifierPIN(user_ID,user_PIN);
        if(verifier_user_PIN==1){
            chances=1;
            CompteMenu(user_ID,user_PIN);
        }
        chances--;
        MenuPourCreerOuConnecter();
    }
}