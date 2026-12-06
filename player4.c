#include<stdio.h>
#include<string.h>
#include "player4.h"

void  player4_card_remove_after_selection(card player[4][8],int select,int card_remain)//this fun is used to remove the played card from player4 hand
{
	int i;
	for(i=select-1;i < card_remain-1;i++)//move the remaining cards to fill the removed card position
	{
		player[3][i] = player[3][i+1];
	}
}



