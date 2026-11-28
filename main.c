#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "card.h"
int main(void)
{
	int select,i;
	card deck[32];
	srand(time(NULL));
	do
	{
		select = main_menu();
		if(select == 1)
		{
			printf("\n   Lets Start The Game !!   \n");
			initializing_card_deck(deck);
			shuffling_card_deck(deck);
			printf("\n   Initialize The Decks     \n");
			for(i=0;i<32;i++)
			{
				printf("%s %s\n",deck[i].suit,deck[i].rank);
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

	

