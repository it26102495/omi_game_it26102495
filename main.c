#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "card.h"
int main(void)
{
	int select,i;
	card deck[32];
	card player[4][8];
	char trump[10];
	srand(time(NULL));
	do
	{
		select = main_menu();
		if(select == 1)
		{
			printf("\n   Lets Start The Game !!   \n");
			initializing_card_deck(deck);
			shuffling_card_deck(deck);
			distributing_card(deck,player);
			printf("\n   Initialize The Decks     \n");
			printf("\n   Cards Distributed ..     \n");
			printf("     PLAYER 1\n");
			for(i=0;i<4;i++)
			{
				printf("%s %s\n",player[0][i].suit,player[0][i].rank);
			}
			trump_selection(trump);
			distributing_remaining_card(deck,player);
			printf("\n      total cards in your hand     \n");
			for(i=0;i<8;i++)
			{
				printf("%s %s\n",player[0][i].suit,player[0][i].rank);
			}

		}
		else if(select == 2 )
		{
			instruction();
		}
		else if (select == 3)
		{
			printf("\n   see you my friend   \n");
		}
		else
		{
			printf("\n   Error !!  you typed wrong number, try again   \n");
		}
	}while(select != 3);
	return 0;
}

	

