#include<stdio.h>
#include<string.h>
#include "player3.h"
#include "card.h" 
void  player3_card_remove_after_selection(card player[4][8],int select,int card_remain) //this fun is used to remove the played card from player 3 hand
{
	int i;
	for(i=select-1;i < card_remain-1;i++) // move the remaining cards to fill the removed card position
	{
		player[2][i] = player[2][i+1];
	}
}
int storing_player3_cards(card player[4][8],int card_remain)
{
	FILE *player3_file;// open the file in write mode
	player3_file = fopen("player3_cards.txt","w");
	if(player3_file == NULL) // check whether the file is opened correctly
	{
		printf("\n There is an error in opening player3 card file !!\n");
		return 0;
	}
	for(int i=0;i < card_remain;i++) //store the suit and rank of each remaining card
	{
		if(fprintf(player3_file,"%s %s\n", player[2][i].suit , player[2][i].rank) < 0)
		{
			fclose(player3_file);
			return 0;
		}
	}	
	if(fclose(player3_file) != 0)// close the file after storing the cards
	{
		return 0;
	}
	return 1;// return  1 if the cards are stored successfully
}
int reading_player3_cards(card player[4][8],int card_remain) //this function is used to read our partner cards from the file 
{
	FILE *player3_file; // open the file in read mode
	player3_file = fopen("player3_cards.txt","r");
	if(player3_file == NULL )
	{
		printf("\nThere is an error in reading player3 card file !!\n");
		return 0;
	}
	for(int i=0 ; i < card_remain ; i++)//read the suit and rank of each remaining card
	{
		if(fscanf(player3_file," %8s %5s ",player[2][i].suit,player[2][i].rank) !=2)// check whther both suit and rank areread corectly
		{
			printf("\n There is an error in reading player3 card file !!\n");
			fclose(player3_file);
			return 0;
		}
	}
	fclose(player3_file);// close the file after reading the cards
	return 1;
}
int player3_card_selection(card player[4][8],int card_remain,card played_card[4],int leading_player,int round,char trump[],char leading_suit[]) // this fun is used to automatically select a card for our partner
{
	int current_trick_winner , indicates_leading_suit , winning_card = -1 ,lowest_ranking_card = -1 ,highest_ranking_card = 0;
	if(round == 0) // if player 3 is leading the trick, select the highest rank card

	{
		for(int i=0; i < card_remain ; i++ )
		{
			if(convert_rank_to_value(player[2][i].rank) > convert_rank_to_value(player[2][highest_ranking_card].rank))
			{
				highest_ranking_card = i ;
			}
		}
		return highest_ranking_card + 1;
	}

	current_trick_winner = currently_played_trick_winner(played_card,leading_player,round,trump,leading_suit);//find which player is currently winning the trick
        indicates_leading_suit = check_leading_suit(player,3,card_remain,leading_suit);	// check whther our partner has the leading suit
	for(int i=0 ; i < card_remain ; i++)
	{
		if(indicates_leading_suit == 1 && strcmp(player[2][i].suit,leading_suit) !=0 )//check whether our partner winning the trick
		{
			continue;
		}
		if(lowest_ranking_card == -1 || convert_rank_to_value(player[2][i].rank) < convert_rank_to_value(player[2][lowest_ranking_card].rank))
		{
			lowest_ranking_card = i;
		}
		if(comparing_playing_cards(player[2][i],played_card[current_trick_winner - 1],trump,leading_suit) == 1 )
		{
			if(winning_card == -1 || convert_rank_to_value(player[2][i].rank) < convert_rank_to_value(player[2][winning_card].rank) )
			{
				winning_card = i;
			}
		}
	}
	if(current_trick_winner == 1)//if player 1 is already winning , play the lowest card
	{
		return lowest_ranking_card + 1;
	}
	if(winning_card != -1)
	{
		return winning_card + 1;
	}
	return lowest_ranking_card + 1;// if there is no winning card, select the lowest card
}



