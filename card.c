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
