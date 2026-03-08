#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "colores.h"
#include "text_styles.h"
#include "menu_creer_connecter.h"
#include <stdlib.h>  
#include "creer_acc.h" 
#include "connecter.h" 
#include "clear.h"
char user_choice,input[100];
char validate_input()
{
    while(1){
        scanf("%99s", input);
        int len=strlen(input);
        if(len==1)
            return toupper(input[0]);
        else{
            clear();
            MenuPourCreerOuConnecter();
        }
    }
}
void MenuPourCreerOuConnecter(){
    printf(
        GREEN  "       ╔══════════════════════════════════════════════╗\n" RESET
        GREEN  "       ║           GESTION BANCAIRE                   ║\n" RESET
        GREEN  "       ╠══════════════════════════════════════════════╣\n" RESET
        YELLOW "       ║  N - Créer un nouveau compte                 ║\n" RESET
        YELLOW "       ║  C - Connecter à votre compte                ║\n" RESET
        YELLOW "       ║  Q - Quitter                                 ║\n" RESET
        GREEN  "       ╚══════════════════════════════════════════════╝\n" RESET
        STYLE_UNDERLINE GREEN"       => Entrez votre choix: " STYLE_RESET RESET
    );
    user_choice=validate_input();
    switch (user_choice)
    {
    case 'N':
        CreerNouveauCompte();
        break;
    case 'C':
        ConnecterCompte();
        break; 
    case 'Q':
        clear();
        printf(STYLE_BOLD RED "bye!\n" RESET);
        exit(0);
        break;
    default:
        clear();
        MenuPourCreerOuConnecter();
        break;
    }
}