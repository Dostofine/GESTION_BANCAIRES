#include <stdio.h>
#include "colores.h"
#include "text_styles.h"
#include "program_infos.h"
#include "clear.h"
void SystemNameAndVersion(){
    clear();
    printf("\n\n");
    printf(
        GREEN "   # #      #   #   ##    #### \n" RESET
        BLUE  "   # #       # #   #  #  #     \n"RESET
        GREEN "   # #        #   #    #  #### \n"RESET
        BLUE  "   # #        #   ######      #\n"RESET
        GREEN "   # #        #   #    # #    #\n"RESET
        BLUE  "   # ######   #   #    #  #### \n\n"RESET
    );
    printf(
        GREEN "            #####  #######  #####  ####### ### ####### #     #\n"RESET
        BLUE  "           #     # #       #     #    #     #  #     # ##    #\n"RESET
        GREEN "           #       #       #          #     #  #     # # #   #\n"RESET
        BLUE  "           #  #### #####    #####     #     #  #     # #  #  #\n"RESET
        GREEN "           #     # #             #    #     #  #     # #   # #\n"RESET
        BLUE  "           #     # #       #     #    #     #  #     # #    ##\n"RESET
        GREEN "            #####  #######  #####     #    ### ####### #     #\n\n"RESET

    );
    printf(
        BLUE  "                       ######     #    #     #  #####     #    ### ######  #######\n"RESET
        GREEN "                       #     #   # #   ##    # #     #   # #    #  #     # #      \n"RESET
        BLUE  "                       #     #  #   #  # #   # #        #   #   #  #     # #      \n"RESET
        GREEN "                       ######  #     # #  #  # #       #     #  #  ######  #####  \n"RESET
        BLUE  "                       #     # ####### #   # # #       #######  #  #   #   #      \n"RESET
        GREEN "                       #     # #     # #    ## #     # #     #  #  #    #  #      \n"RESET
        BLUE  "                       ######  #     # #     #  #####  #     # ### #     # #######\n\n"RESET
    );
    printf(
        GREEN"                                                                                     +-+ +-+-+-+ \n" RESET
        GREEN"                                                                                     |V| |0 . 1|\n" RESET
        GREEN"                                                                                     +-+ +-+-+-+ \n" RESET
    );
    printf(STYLE_BOLD YELLOW"> Appuyez sur une touche pour continuer... ");
    getchar();
    clear();
}