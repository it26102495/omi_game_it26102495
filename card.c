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
int convert_rank_to_value(char rank[])
{
	if(strcmp(rank,"Seven") == 0)
	{
		return 7;
	}
	else if(strcmp(rank,"Eight") == 0)
	{
		return 8;
	}
	else if(strcmp(rank,"Nine") == 0)
	{
		return 9;
	}
	else if(strcmp(rank,"Ten") == 0)
	{
		return 10;
	}
	else if(strcmp(rank,"Jack") == 0)
	{
		return 11;
	}
	else if(strcmp(rank,"Queen") == 0)
	{
		return 12;
	}
	else if(strcmp(rank,"King") == 0)
	{
		return 13;
	}
	else if(strcmp(rank,"Ace") == 0)
	{
		return 14;
	}
	else 
	{
		return 0;
	}
}
int check_leading_suit(card player[4][8],int current_player,int card_remain,char leading_suit[])
{
	for(int i = 0; i < card_remain ; i++ )
	{
		if(strcmp(player[current_player - 1][i].suit, leading_suit) == 0)
		{
			return 1 ;
		}
	}

	return 0;

}
int automative_card_selection(card player[4][8],int current_player,int card_remain,char leading_suit[],int round)
{
	if(round == 0)
	{
		return 1;
	}
	for(int i=0; i < card_remain ; i++)
	{
		if(strcmp(player[current_player - 1][i].suit,leading_suit) == 0)
		{
			return i+1;
		}
	}

	return 1 ;
}

 






