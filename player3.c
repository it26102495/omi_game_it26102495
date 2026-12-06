#include<stdio.h>
#include<string.h>
#include "player3.h"

void display_player3_first_four_card(card player[4][8])
{
	int i;
	for(i=0;i<4;i++)
	{
		printf("%d. %s %s\n" ,i+1, player[2][i].suit,player[2][i].rank);
	}
}
void display_player3_card(card player[4][8],int card_remain)
{
	int i;
	for(i=0;i < card_remain;i++)
	{
		printf("%d. %s %s\n",i+1, player[2][i].suit,player[2][i].rank);
	}
}
void  player3_card_remove_after_selection(card player[4][8],int select,int card_remain)
{
	int i;
	for(i=select-1;i < card_remain-1;i++)
	{
		player[2][i] = player[2][i+1];
	}
}
void storing_player3_cards(card player[4][8],int card_remain)
{
	FILE *player3_file;
	player3_file = fopen("player3_cards.txt","w");
	if(player3_file == NULL) 
	{
		printf("\n There is an error in opening player3 card file !!\n");
		return;
	}
	for(int i=0;i < card_remain;i++)
	{
		fprintf(player3_file,"%s %s\n", player[2][i].suit , player[2][i].rank);
	}	
	fclose(player3_file);
}
int reading_player3_cards(card player[4][8],int card_remain)
{
	FILE *player3_file;
	player3_file = fopen("player3_cards.txt","r");
	if(player3_file == NULL )
	{
		printf("\nThere is an error in reading player3 card file !!\n");
		return 0;
	}
	for(int i=0 ; i < card_remain ; i++)
	{
		if(fscanf(player3_file," %8s %5s ",player[2][i].suit,player[2][i].rank) !=2)
		{
			printf("\n There is an error in reading player3 card file !!\n");
			fclose(player3_file);
			return 0;
		}
	}
	fclose(player3_file);
	return 1;
}


