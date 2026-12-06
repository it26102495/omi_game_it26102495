#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "card.h"
void initializing_card_deck(card deck[])  // this function is used to create the deck with 32 cards
{
	char SUITS[4][9]={"Hearts","Diamonds","Clubs","Spades"};
	char RANKS[8][6]={"Seven","Eight","Nine","Ten","Jack","Queen","King","Ace"};
	int i,j,position=0;
	for(i=0;i<4;i++) // each suit will have 8 different rank cards
	{
		for(j=0;j<8;j++)
		{
			strcpy(deck[position].suit,SUITS[i]);
			strcpy(deck[position].rank,RANKS[j]);
			position = position + 1;
		}
	}

}
void shuffling_card_deck(card deck[]) // this function is used to shuffle the 32 cards.
{
	int i,j;
	card empty_box; // used to temporarily stored a card.
	for(i=31;i>0;i--)
	{
		j = rand() % (i+1);    // select a random card position. 
	        empty_box = deck[i];  // swap the cards wiht each other.
		deck[i] = deck[j];
		deck[j] = empty_box;
	}
}
void distributing_card(card deck[],card player[4][8]) // distribute the first 4 cards for each player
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

void trump_selection(char trump[]) //this function allows player 1 to select the trump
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
	       while(scanf("%d",&select) != 1)
	       {
		       while(getchar() != '\n')
		       {
		       }
		       printf("Invalid input! Enter a number : ");
	       }

	}while(select > 4 || select < 1); //this loop is created to repeat until the player use the correct number to select the trump.
	
	if(select == 1) //store the selected suit as the trump.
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
void distributing_remaining_card(card deck[],card player[4][8]) //distribute the remaining 4 cards for each player.
{
	int i,j,card_count=16; //start from 16 because first 16 cards are already distributed
	for(i=0;i<4;i++)
	{
		for(j=4;j<8;j++)
		{
			player[i][j]=deck[card_count];
			card_count = card_count + 1;
		}
	}
}
int convert_rank_to_value(char rank[]) // convert the card rank into a number to compare the cards easily.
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
int check_leading_suit(card player[4][8],int current_player,int card_remain,char leading_suit[]) //check whether the player has any card with the leading suit.
{
	for(int i = 0; i < card_remain ; i++ )
	{
		if(strcmp(player[current_player - 1][i].suit, leading_suit) == 0)
		{
			return 1 ;
		}
	}

	return 0;// return 0 if the player does not have the leading suit

}
void automating_trump_selection(card player[4][8],int trump_selecting_player,char trump[]) // this function is used for computer players to select the trump.
{
	char suits[4][9] = {"Hearts","Diamonds","Clubs","Spades"};
	int sum_of_suit[4] = {0} , perfect_suit = 0 , suit_value[4] = {0} ;
	for(int i=0;i<4;i++) // count how many cards are there in each suit and calculates the total rank value of each suit.
	{
		for(int j=0;j<4;j++)
		{
			if(strcmp(player[trump_selecting_player - 1][i].suit,suits[j]) == 0)
			{
				sum_of_suit[j] = sum_of_suit[j] + 1 ;
				suit_value[j] = suit_value[j] + convert_rank_to_value(player[trump_selecting_player - 1][i].rank);
			}
		}
	}
	for(int i=1;i<4;i++) // finding the suit which has the most number of cards.
	{
		if(sum_of_suit[i] > sum_of_suit[perfect_suit])
		{
			perfect_suit = i;
		}
		else if(sum_of_suit[i] == sum_of_suit[perfect_suit]) // if both suits have same number of cards then select the suit with higher total rank value.
		{
			if(suit_value[i] > suit_value[perfect_suit])
			{
				perfect_suit = i;
			}
		}
	}
	strcpy(trump,suits[perfect_suit]); // store the best suit as the trump.
}
int comparing_playing_cards(card selected_card,card winning_card,char trump[],char leading_suit[]) //compare the selected card with the currently winning card.
{
	if(strcmp(selected_card.suit,winning_card.suit) == 0) //if both cards have same suit, compare their rank values.
	{
		if(convert_rank_to_value(selected_card.rank) > convert_rank_to_value(winning_card.rank))
		{
			return 1;
		}
	}
	else if(strcmp(selected_card.suit,trump) == 0) //trump cards will win against other suits
	{
		return 1;
	}
	else if(strcmp(winning_card.suit,trump) == 0)
	{
		return 0;
	}
	else if(strcmp(selected_card.suit,leading_suit) == 0)// leading suit will win against other non-trump suits.
	{
		return 1;
	}
	return 0;
}
int currently_played_trick_winner(card played_card[4],int leading_player,int round,char trump[],char leading_suit[]) //find which player is currently winning the trick.
{
	int winning_player , compared_player ;
	if(round == 0) // no cards are played yet when round is 0
	{
		return 0;
	}
	winning_player = leading_player;
	compared_player = leading_player;

	for(int i=1 ;i < round; i++ ) // compare only the cards which are already played.
	{
		compared_player = compared_player + 1 ;
		if(compared_player > 4) // after player 4, move back to player 1
		{
			compared_player = 1;
		}
		if(comparing_playing_cards(played_card[compared_player - 1],played_card[winning_player - 1],trump,leading_suit) == 1) //update the winning player if a better card is found.
		{
			winning_player = compared_player;
		}
	}
	return winning_player;
}
  
int team2_players_card_selection(card player[4][8],int current_player,int card_remain,card played_card[4],int leading_player,int round,char trump[],char leading_suit[]) // this function is used to select cards for player 2 and player 4
{
	int current_trick_winner , indicates_leading_suit , winning_card = -1 ,lowest_ranking_card = -1 ,highest_ranking_card = 0;           
	if(round == 0) // if the player is leading the trick, select the highest rank card.
	{
		for(int i=1; i < card_remain ; i++ )
		{
			if(convert_rank_to_value(player[current_player - 1][i].rank) > convert_rank_to_value(player[current_player - 1][highest_ranking_card].rank))
			{
				highest_ranking_card = i ;
			}
		}
		return highest_ranking_card + 1;
	}

	current_trick_winner = currently_played_trick_winner(played_card,leading_player,round,trump,leading_suit);//find the current winner and check for the leading suit
        indicates_leading_suit = check_leading_suit(player,current_player,card_remain,leading_suit);	
	for(int i=0 ; i < card_remain ; i++)
	{
		if(indicates_leading_suit == 1 && strcmp(player[current_player - 1][i].suit,leading_suit) !=0 ) //skip other suits if the player has the leading suit
		{
			continue;
		}
		if(lowest_ranking_card == -1 || convert_rank_to_value(player[current_player - 1][i].rank) < convert_rank_to_value(player[current_player - 1][lowest_ranking_card].rank)) // find the lowest rank card which the player can play
		{
			lowest_ranking_card = i;
		}
		if(comparing_playing_cards(player[current_player - 1][i],played_card[current_trick_winner - 1],trump,leading_suit) == 1 ) //check whether this card can beat the currently winning card.
		{
			if(winning_card == -1 || convert_rank_to_value(player[current_player - 1][i].rank) < convert_rank_to_value(player[current_player - 1][winning_card].rank) ) //find the lowest rank card which can win the trick.
			{
				winning_card = i;
			}
		}
	}
	if(current_trick_winner == 2 || current_trick_winner == 4) // if the teammate is already winning,play the lowest card.
	{
		return lowest_ranking_card + 1;
	}
	if(winning_card != -1) //if there is a card which can win, select that card
	{
		return winning_card + 1;
	}
	return lowest_ranking_card + 1; // if there is no winning card,play the lowest card
}
int calculating_deal_points(int winning_team,int trump_selecting_team,int draw) //calculate how many points the winning team will receive
{
	if(draw == 1) // if the previous deal was a draw, give 2 points
	{
		return 2;
	}
	else if(winning_team == trump_selecting_team) // if the trump selecting team wins,givr 1 point
	{
		return 1;
	}
	else // if the other team wins, give 2 points.
	{
		return 2;
	}
}
int trick_winner_function(card played_card[4],char trump[],char leading_suit[]) // find the winning player after all 4 players played their cards
{
	int highest_trump_value = 0, winning_players_number = 0 , played_card_value[4] , trump_card_value[4];
	for(int i=0;i<4;i++) // convert all played card ranks into number values and stores 1 if the card is trump or store 0.
	{
		played_card_value[i] = convert_rank_to_value(played_card[i].rank);
		if(strcmp(played_card[i].suit,trump) == 0 )
		{
			trump_card_value[i] = 1;
		}
		else 
		{
			trump_card_value[i] = 0;
		}
	}
				
	for(int i=0;i<4;i++) //find the player who played the highest trump card
	{
		if(trump_card_value[i] == 1)
		{
			if(played_card_value[i] > highest_trump_value)
			{
				highest_trump_value = played_card_value[i];
				winning_players_number = i + 1;
			}
		}
	}

	if(winning_players_number ==  0) // if no trump card is played , find the highest leading suit card.
	{
		for(int i=0;i<4;i++)
		{
			if(strcmp(played_card[i].suit,leading_suit) == 0)
			{
				if(played_card_value[i] > highest_trump_value)
				{
					highest_trump_value = played_card_value[i];
					winning_players_number = i + 1;
				}
			}
		}
	}
	
	return winning_players_number; // return the player number who won the trick.
}




 






