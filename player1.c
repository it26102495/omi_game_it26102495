#include<stdio.h>
#include<string.h>
#include "player1.h"

void display_player1_first_four_card(card player[4][8])
{
	int i;
	for(i=0;i<4;i++)
	{
		printf("%d. %s %s\n" ,i+1, player[0][i].suit,player[0][i].rank);
	}
}
void display_player1_card(card player[4][8],int card_remain)
{
	int i;
	for(i=0;i < card_remain;i++)
	{
		printf("%d. %s %s\n",i+1, player[0][i].suit,player[0][i].rank);
	}
}
int  player1_card_selection(card player[4][8],int card_remain)
{
	int select;
	do
	{
		printf("\n select a card (1- %d) : \n",card_remain);
		scanf("%d",&select);
	}while( select < 1 || select > card_remain);
	printf("selected card : %s %s\n",player[0][select - 1].suit,player[0][select - 1].rank);
	return select;
}
void  player1_card_remove_after_selection(card player[4][8],int select,int card_remain)
{
	int i;
	for(i=select-1;i < card_remain-1;i++)
	{
		player[0][i] = player[0][i+1];
	}
	for(i=0;i < card_remain-1;i++)
	{
		printf("%d.%s %s\n",i+1,player[0][i].suit,player[0][i].rank);
	}
}



