#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "card.h"
void initializing_card_deck(card deck[])
{
	char SUITS[4][9]={"Hearts","Diamonds","Clubs","Spades"};
	char RANKS[8][6]={"Seven","Eight","Nine","Ten","Jack","Queen","King","Ace"};
	int i,j,position=0;
	for(i=0;i<4;i++)
	{
		for(j=0;j<8;j++)
		{
			strcpy(deck[position].suit,SUITS[i]);
			strcpy(deck[position].rank,RANKS[j]);
			position = position + 1;
		}
	}

}
void shuffling_card_deck(card deck[])
{
	int i,j;
	card empty_box; // empty_box is created to save the randomly selected card//
	for(i=31;i>0;i--)
	{
		j = rand() % (i+1);    // randomly cards will be shuffles // 
	        empty_box = deck[i];
		deck[i] = deck[j];
		deck[j] = empty_box;
	}
}
void distributing_card(card deck[],card player[4][8])
{

	int i,j,card_count=0;
        for(i=0;i<4;i++)
	{
		for(j=0;j<4;j++)
		{
			player[i][j] = deck[card_count];
			card_count = card_count + 1;
		}
	}
}

void trump_selection(char trump[])
{
	int select;
	printf("\n    TRUMP SELECTION   \n");
	printf("1.Hearts\n");
	printf("2.Diamonds\n");
	printf("3.Clubs\n");
	printf("4.Spades\n");
	do
	{
		printf("Enter 1-4 to select your trump : ");
		scanf("%d",&select);

	}while(select > 4 || select < 1); //this loop is created to repeat until the player use the correct number to select the trump//
	
	if(select == 1)
	{
		strcpy(trump,"Hearts");
	}
	else if(select == 2)
	{
		strcpy(trump,"Diamonds");
	}
	else if(select == 3)
	{
		strcpy(trump,"Clubs");
	}
	else 
	{
		strcpy(trump,"Spades");
	}
	printf("\n Your Trump is %s  \n",trump);
}
void distributing_remaining_card(card deck[],card player[4][8])
{
	int i,j,card_count=16; //i had put 16 for count , the reason is already 16  cards been seperated for players // 
	for(i=0;i<4;i++)
	{
		for(j=4;j<8;j++)
		{
			player[i][j]=deck[card_count];
			card_count = card_count + 1;
		}
	}
}


