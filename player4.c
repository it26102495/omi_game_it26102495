#include<stdio.h>
#include<string.h>
#include "player4.h"

void display_player4_first_four_card(card player[4][8])
{
	int i;
	for(i=0;i<4;i++)
	{
		printf("%d. %s %s\n" ,i+1, player[3][i].suit,player[3][i].rank);
	}
}
void display_player4_card(card player[4][8],int card_remain)
{
	int i;
	for(i=0;i < card_remain;i++)
	{
		printf("%d. %s %s\n",i+1, player[3][i].suit,player[3][i].rank);
	}
}
int  player4_card_selection(card player[4][8],int card_remain)
{
	int select=1;
	printf("selected card : %s %s\n",player[3][select - 1].suit,player[3][select - 1].rank);
	return select;
}
void  player4_card_remove_after_selection(card player[4][8],int select,int card_remain)
{
	int i;
	for(i=select-1;i < card_remain-1;i++)
	{
		player[3][i] = player[3][i+1];
	}
	for(i=0;i < card_remain-1;i++)
	{
		printf("%d.%s %s\n",i+1,player[3][i].suit,player[3][i].rank);
	}
}



