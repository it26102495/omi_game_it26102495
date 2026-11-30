#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "card.h"
#include "player.h"
int main(void)
{
	int select,options,card_remain;
	card deck[32];
	card player[4][8];
	char trump[10];
	srand(time(NULL));
	do
	{
		options = main_menu();
		if(options == 1)
		{
			printf("\n   Lets Start The Game !!   \n");
			initializing_card_deck(deck);
			shuffling_card_deck(deck);
			distributing_card(deck,player);
			printf("\n   Initialize The Decks     \n");
			printf("\n   Cards Distributed ..     \n");
			printf("     PLAYER 1\n");
			display_first_four_card(player);
			trump_selection(trump);
			distributing_remaining_card(deck,player);
			printf("\n      total cards in your hand     \n");
			card_remain = 8;
			while(card_remain > 0)
			{
				printf("\n Your total cards in your hand: %d \n",card_remain);
				display_player_card(player,card_remain);
			        printf("\n      SELECT THE CARD              \n");
			        select = user_card_selection(player,card_remain);
			        printf("\n      BALANCE IN YOUR HAND         \n");
            			user_card_remove_after_selection(player,select,card_remain);
				card_remain = card_remain - 1;
				
			}
		}
		else if(options == 2 )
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

	

