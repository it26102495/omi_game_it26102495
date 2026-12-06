#include<stdio.h>
#include<string.h>
#include "player1.h"

void display_player1_first_four_card(card player[4][8]) //display the first 4 cards before selecting the trump
{
	int i;
	for(i=0;i<4;i++)
	{
		printf("%d. %s %s\n" ,i+1, player[0][i].suit,player[0][i].rank);
	}
}
void display_player1_card(card player[4][8],int card_remain) //display the remaining cards in player 1 hand
{
	int i;
	for(i=0;i < card_remain;i++)
	{
		printf("%d. %s %s\n",i+1, player[0][i].suit,player[0][i].rank);
	}
}
int  player1_card_selection(int card_remain) // this function allows player 1 to select a card
{
	int select;
	do // repeat until the player selects a correct card number
	{
		printf("\n select a card 1-%d : \n",card_remain);
		while(scanf("%d",&select) != 1 ) // check whther the player entered a number
		{
			while(getchar() != '\n')
			{
			}
			printf("Invalid input! Enter a number : ");
		}


	}while( select < 1 || select > card_remain);
	return select;
}
void  player1_card_remove_after_selection(card player[4][8],int select,int card_remain) //remove the selected card from player 1 hand
{
	int i;
	for(i=select-1;i < card_remain-1;i++) // move the remaining cards one position forward
	{
		player[0][i] = player[0][i+1];
	}
	for(i=0;i < card_remain-1;i++) //display the balance cards after removing the selected card
	{
		printf("%d.%s %s\n",i+1,player[0][i].suit,player[0][i].rank);
	}
}



