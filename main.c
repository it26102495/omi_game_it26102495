#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "card.h"
#include "player1.h"
#include "player2.h"
#include "player3.h"
#include "player4.h"
int main(void)
{
	int select,options,card_remain;
	card deck[32];
	card player[4][8];
	card played_card[4];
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
			display_player1_first_four_card(player);
			printf("     PLAYER 2\n");
			display_player2_first_four_card(player);
			printf("     PLAYER 3\n");
			display_player3_first_four_card(player);
			printf("     PLAYER 4\n");
			display_player4_first_four_card(player);
			trump_selection(trump);
			distributing_remaining_card(deck,player);
			printf("\n      total cards in your hand     \n");
			card_remain = 8;
			while(card_remain > 0)
			{
				printf("\n Your total cards in your hand: %d \n",card_remain);
				display_player1_card(player,card_remain);
			        printf("\n      SELECT THE CARD              \n");
			        select = player1_card_selection(player,card_remain);
				played_card[0] = player[0][select - 1];
			        printf("\n      BALANCE IN YOUR HAND         \n");
            			player1_card_remove_after_selection(player,select,card_remain);
				printf("        PLAYER 2 TURN \n");
				display_player2_card(player,card_remain);
				select = player2_card_selection(player,card_remain);
				played_card[1] = player[1][select - 1];
				player2_card_remove_after_selection(player,select,card_remain);
				printf("        PLAYER 3 TURN \n");
				display_player3_card(player,card_remain);
				select = player3_card_selection(player,card_remain);
				played_card[2] = player[2][select -1];
				player3_card_remove_after_selection(player,select,card_remain);
				printf("        PLAYER 4 TURN \n");
				display_player4_card(player,card_remain);
				select = player4_card_selection(player,card_remain);
				played_card[3] = player[3][select-1];
				player4_card_remove_after_selection(player,select,card_remain);
				printf("      CARDS PLAYED IN THIS TRICK\n   ");
				for(int i=0;i<4;i++)
				{
					printf("\nPlayer%d :%s %s\n",i+1,played_card[i].suit,played_card[i].rank);
				}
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

	

