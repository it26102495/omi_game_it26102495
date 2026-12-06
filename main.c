#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "game.h"

int main(void)
{
    int options;

    srand(time(NULL));   //this is used to shuffle the cards differently each time.

    do // repeat the menu until the player selects quit.
    {
        options = main_menu();

        if(options == 1) 
        {
            if(playing_game() == 1) // stop the game if any error occurs.
            {
                return 1;
            }
        }
        else if(options == 2) 
        {
            instruction();
        }
        else if(options == 3) 
        {
            printf("\n   see you my friend   \n");
        }
        else 
        {
            printf("\n   Error !!  you typed wrong number, try again   \n");
        }
    }while(options != 3);

    return 0;
}
