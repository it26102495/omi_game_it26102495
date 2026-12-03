#include<stdio.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include "menu.h"
#include "card.h"
#include "player1.h"
#include "player2.h"
#include "player3.h"
#include "player4.h"
int main(void)
{
	int select,options,card_remain;
	card deck[32];
	card player[4][8];
	card played_card[4];//stores the suit and rank of each players selected cards.
	int  played_card_value[4];//stores the number rank value of each players selected card.
	int trump_card_value[4];//stores the trump values 1 or 0 if the trump is yes or no//
	int highest_trump_value ; //stores the highest value of trump//
	int winning_players_number;// stores the winning value of the player//
        int leading_player;
	int current_player;
	int team1_tricks;
	int team2_tricks;
	int team1_points = 0;
	int team2_points = 0;
	int draw = 0;
	char trump[10];
	char leading_suit[9];
	srand(time(NULL));
	do
	{
		options = main_menu();
		if(options == 1)
		{
			printf("\n   Lets Start The Game !!   \n");
			initializing_card_deck(deck);
			shuffling_card_deck(deck);
			distributing_card(deck,player);
			printf("\n   Initialize The Decks     \n");
			printf("\n   Cards Distributed ..     \n");
			printf("     PLAYER 1\n");
			display_player1_first_four_card(player);
			printf("     PLAYER 2\n");
			display_player2_first_four_card(player);
			printf("     PLAYER 3\n");
			display_player3_first_four_card(player);
			printf("     PLAYER 4\n");
			display_player4_first_four_card(player);
			trump_selection(trump);
			distributing_remaining_card(deck,player);
			printf("\n      total cards in your hand     \n");
			card_remain = 8;
			leading_player = 1;
			team1_tricks = 0;
			team2_tricks = 0;
			while(card_remain > 0)
			{
				highest_trump_value = 0;
                                winning_players_number = 0;
				current_player = leading_player;


				for(int round=0;round<4;round++)
				{
					if(current_player == 1)
					{

			                 	printf("\n Your total cards in your hand: %d \n",card_remain);
			                 	display_player1_card(player,card_remain);
			                        printf("\n      SELECT THE CARD              \n");
			                        select = player1_card_selection(player,card_remain);
		                 		played_card[0] = player[0][select - 1];
			                        printf("\n      BALANCE IN YOUR HAND         \n");
            		                 	player1_card_remove_after_selection(player,select,card_remain);
					}
					else if(current_player == 2)
					{

			                	printf("        PLAYER 2 TURN \n");
			                    	display_player2_card(player,card_remain);
			                 	select = player2_card_selection(player,card_remain);
			                  	played_card[1] = player[1][select - 1];
			                	player2_card_remove_after_selection(player,select,card_remain);
					}
					else if(current_player == 3)
					{

				                printf("        PLAYER 3 TURN \n");
			                	display_player3_card(player,card_remain);
				                select = player3_card_selection(player,card_remain);
		                  		played_card[2] = player[2][select -1];
			                 	player3_card_remove_after_selection(player,select,card_remain);
					}
					else if (current_player == 4)
					{

		                      		printf("        PLAYER 4 TURN \n");
			                	display_player4_card(player,card_remain);
			                 	select = player4_card_selection(player,card_remain);
				                played_card[3] = player[3][select-1];
			                	player4_card_remove_after_selection(player,select,card_remain);
					}
					current_player = current_player + 1;
					if(current_player > 4 )
					{
						current_player = 1;
					}

				}
				strcpy(leading_suit,played_card[leading_player - 1].suit);
				printf("      CARDS PLAYED IN THIS TRICK\n   ");
				for(int i=0;i<4;i++)
				{
					printf("\nPlayer%d :%s %s\n",i+1,played_card[i].suit,played_card[i].rank);
					played_card_value[i] = convert_rank_to_value(played_card[i].rank);
					printf("card value: %d\n",played_card_value[i]);
					if(strcmp(played_card[i].suit,trump) == 0 )
					{
						trump_card_value[i] = 1;
					}
					else 
					{
						trump_card_value[i] = 0;
					}
					printf("trump value: %d\n",trump_card_value[i]);
				}
				
				for(int i=0;i<4;i++)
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
				if(winning_players_number ==  0)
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
				printf("\nLeading suit:  %s\n",leading_suit);
			        printf("\n Player %d wins the trick\n",winning_players_number);
				if(winning_players_number == 1 || winning_players_number == 3)
				{
					team1_tricks = team1_tricks + 1 ;
				}
				else if(winning_players_number == 2 || winning_players_number == 4)
				{
					team2_tricks = team2_tricks + 1;
				}
				printf("\n Team 1 tricks : %d\n",team1_tricks);
				printf("\n Team 2 tricks : %d\n",team2_tricks);
                                leading_player = winning_players_number;
	              		card_remain = card_remain - 1;
			        }
	        printf("\n    FINAL DEAL POINTS    \n");
		printf("Team 1 tricks : %d\n",team1_tricks);
		printf("Team 2 tricks : %d\n",team2_tricks);
		if(team1_tricks > team2_tricks)
		{
			printf("\n TEAM ONE WINS THE DEAL !!!\n");
			if(draw == 1)
			{
				team1_points = team1_points + 2 ;
				draw = 0;
			}
			else
			{
				team1_points = team1_points + 1;
			}
		}
		else if(team2_tricks > team1_tricks)
		{
			printf("\n TEAM TWO WINS THE DEAL !!!\n");
			team2_points = team2_points + 2 ;
			draw = 0 ;
		}
		else
		{
			printf("\n THE DEAL IS A DRAW \n");
			draw = 1 ;
			printf("\n The winner of the next deal receives 2 points. \n");
		}
		printf("\n     GAME SCORES    \n");
		printf("Team 1 points : %d\n",team1_points);
		printf("Team 2 points : %d\n",team2_points);
	
		if(team1_points >= 10)
		{
			printf("\n TEAM ONE IS THE WINNER \n");
			team1_points = 0;
			team2_points = 0;
			draw = 0;
		}
		else if (team2_points >= 10)
		{
			printf("\n TEAM TWO IS THE WINNER \n");
			team1_points = 0;
			team2_points = 0;
			draw = 0;
		}
		}
		else if(options == 2 )
		{
			instruction();
		}
		else if(options == 3)
		{
			printf("\n   see you my friend   \n");
		}
		else
		{
			printf("\n   Error !!  you typed wrong number, try again   \n");
		}
	}while(options != 3);
	return 0;
}

	

