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
	int trump_selecting_player;
	int trump_selecting_team;
	int deal_number;
	int team1_points = 0;
	int team2_points = 0;
	int draw = 0;
	char trump[10];
	char leading_suit[9];
	FILE *omi_game_log;
	srand(time(NULL));
	do
	{
		options = main_menu();
		if(options == 1)
		{
			omi_game_log = fopen("omi_game_log.txt","a");
			if(omi_game_log == NULL)
			{
				printf("\n ERROR !! opening OMI game log file \n");
				continue;
			}
			fprintf(omi_game_log,"\n.........................\n");
			fprintf(omi_game_log,  " NEW OMI GAME STARTED !!\n");
			fflush(omi_game_log);
			printf("\n   Lets Start The Game !!   \n");
			trump_selecting_player = 1 ;
			deal_number = 1 ;
			while(team1_points < 10 && team2_points < 10)
			{
				fprintf(omi_game_log,"\n........................\n");
				fprintf(omi_game_log,"     DEAL NO : %d\n",deal_number);
				initializing_card_deck(deck);
		
				shuffling_card_deck(deck);
			
				distributing_card(deck,player);
			
				printf("\n   Initialize The Decks     \n");
				printf("\n   Cards Distributed ..     \n");
		
				printf("     PLAYER 1\n");
		
				display_player1_first_four_card(player);

				if(trump_selecting_player == 1 || trump_selecting_player == 3)
				{
					trump_selecting_team = 1;
				}
				else
				{
					trump_selecting_team = 2;
				}
				printf("\n Team %d selects the trump \n", trump_selecting_team);
				printf("\n PLayer %d selects the trump\n" , trump_selecting_player);
	
				if( trump_selecting_player == 1 )
				{
					trump_selection(trump);
				}
				else
				{
					strcpy(trump,player[trump_selecting_player - 1][0].suit);
					printf("\n Player %d selected %s as the trump\n",trump_selecting_player,trump);

				}
				fprintf(omi_game_log,"Trump selecting player : Player %d\n",trump_selecting_player);
				fprintf(omi_game_log,"Trump selecting team   : Team %d\n",trump_selecting_team);
				fprintf(omi_game_log,"Selected trump : %s\n",trump);
				fflush(omi_game_log);
		
				distributing_remaining_card(deck,player);
		
				printf("\n      total cards in your hand     \n");
		
				card_remain = 8;

				storing_player3_cards(player,card_remain);
				if(reading_player3_cards(player,card_remain) == 1)
				{
					printf("\n Player3 card is read from file !!\n");
				}

		
				leading_player = trump_selecting_player;
		
				team1_tricks = 0;
		
				team2_tricks = 0;
			
		
			while(card_remain > 0)
			{

				fprintf(omi_game_log,"     TRICKS %d OF 8\n", 9 - card_remain);

				printf("\n........................\n");
				printf("     TRICKS %d OF 8 \n",9 - card_remain);
				printf("     TRUMP : %s\n", trump);
				highest_trump_value = 0;
                                winning_players_number = 0;
				current_player = leading_player;
				fprintf(omi_game_log,"Leading Player : Player %d\n",leading_player);


				for(int round=0;round<4;round++)
				{
					if(current_player == 1)
					{

			                 	printf("\n Your total cards in your hand: %d \n",card_remain);
			                 	display_player1_card(player,card_remain);
			                        printf("\n      SELECT THE CARD              \n");
			                        do
						{
							select = player1_card_selection(player,card_remain);
                                                        

							if(round == 0)
							{
								break;
							}
							if(check_leading_suit(player,current_player,card_remain,leading_suit) == 0)
							{
								break;
							}
							if(strcmp(player[0][select - 1].suit,leading_suit) == 0)
							{
								break;
							}
							printf("\n Invalid Card! You must follow the leading suit : %s\n",leading_suit);
						}while(1);
		                 		played_card[0] = player[0][select - 1];
			                        printf("\n      BALANCE IN YOUR HAND         \n");
            		                 	player1_card_remove_after_selection(player,select,card_remain);
					}
					else if(current_player == 2)
					{

			                	printf("        PLAYER 2 TURN \n");
			                 	select = automative_card_selection(player,current_player,card_remain,leading_suit,round);
			                  	played_card[1] = player[1][select - 1];
						printf("\n Player 2 played : %s %s \n",played_card[1].suit,played_card[1].rank);
			                	player2_card_remove_after_selection(player,select,card_remain);
					}
					else if(current_player == 3)
					{

				                printf("        PLAYER 3 TURN \n");
				                select = automative_card_selection(player,current_player,card_remain,leading_suit,round);
		                  		played_card[2] = player[2][select -1];
						printf("\n Player 3 played : %s %s \n",played_card[2].suit,played_card[2].rank);
			                 	player3_card_remove_after_selection(player,select,card_remain);
					}
					else if (current_player == 4)
					{

		                      		printf("        PLAYER 4 TURN \n");
			                 	select = automative_card_selection(player,current_player,card_remain,leading_suit,round);
				                played_card[3] = player[3][select-1];
						printf("\n Player 4 played : %s %s \n",played_card[3].suit,played_card[3].rank);
			                	player4_card_remove_after_selection(player,select,card_remain);
					}

					fprintf(omi_game_log,"Player %d played : %s %s\n",current_player,played_card[current_player - 1].suit,played_card[current_player - 1].rank);

					if (round == 0)
					{
						strcpy(leading_suit,played_card[current_player - 1].suit);
						printf("\n Leading suit is : %s\n",leading_suit);
						fprintf(omi_game_log,"Leading suit : %s\n",leading_suit);
					}
					fflush(omi_game_log);
					current_player = current_player + 1;
					if(current_player > 4 )
					{
						current_player = 1;
					}

				}
				printf("      CARDS PLAYED IN THIS TRICK\n   ");
				for(int i=0;i<4;i++)
				{
					printf("\nPlayer%d :%s %s\n",i+1,played_card[i].suit,played_card[i].rank);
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
				fprintf(omi_game_log,"\n Player %d wins the trick\n",winning_players_number);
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
				fprintf(omi_game_log,"Team 1 tricks : %d\n",team1_tricks);
				fprintf(omi_game_log,"Team 2 tricks : %d\n",team2_tricks);
				fflush(omi_game_log);
                                leading_player = winning_players_number;
	              		card_remain = card_remain - 1;
			        }
	        printf("\n    FINAL DEAL POINTS    \n");
		printf("Team 1 tricks : %d\n",team1_tricks);
		printf("Team 2 tricks : %d\n",team2_tricks);
		fprintf(omi_game_log,"\n     FINAL DEAL POINTS\n");
		fprintf(omi_game_log,"Team 1 tricks : %d\n",team1_tricks);
		fprintf(omi_game_log,"Team 2 tricks : %d\n",team2_tricks);
		if(team1_tricks > team2_tricks)
		{
			printf("\n TEAM ONE WINS THE DEAL !!!\n");
			fprintf(omi_game_log,"\n TEAM ONE WINS THE DEAL !!!\n");
			if(draw == 1)
			{
				team1_points = team1_points + 2 ;
				draw = 0;
			}
			else if (trump_selecting_team == 1)
			{
				team1_points = team1_points + 1 ;
			}
			else
			{
				team1_points = team1_points + 2 ;
			}
		}
		else if(team2_tricks > team1_tricks)
		{
			printf("\n TEAM TWO WINS THE DEAL !!!\n");
			fprintf(omi_game_log,"\n TEAM TWO WINS THE DEAL !!!\n");
			if(draw == 1)
			{
				team2_points = team2_points + 2 ;
			        draw = 0 ;
			}
			else if(trump_selecting_team == 2)
			{
				team2_points = team2_points + 1;
			}
			else
			{
				team2_points = team2_points + 2;
			}
		}
		else
		{
			printf("\n THE DEAL IS A DRAW !!! \n");
			draw = 1 ;
			printf("\n Winner of next deal gets 2 points. \n");
			fprintf(omi_game_log,"\n THE DEAL IS A DRAW !!! \n");
			fprintf(omi_game_log,"\n Winner of next deal gets 2 points. \n");
		}
		printf("\n     GAME SCORES    \n");
		printf("Team 1 points : %d\n",team1_points);
		printf("Team 2 points : %d\n",team2_points);
		fprintf(omi_game_log,"\n     GAME SCORES    \n");
		fprintf(omi_game_log,"Team 1 Points : %d\n",team1_points);
		fprintf(omi_game_log,"Team 2 Points : %d\n",team2_points);
		fflush(omi_game_log);

		trump_selecting_player = trump_selecting_player + 1 ;
	        if(trump_selecting_player > 4)
		{
			trump_selecting_player = 1 ;

		}
		deal_number = deal_number + 1;
		}
	        fprintf(omi_game_log,"\n.........................\n");
		fprintf(omi_game_log," FINAL GAME PLAY POINTS\n");
		fprintf(omi_game_log,"\nTeam 1 Final Points : %d\n",team1_points);
		fprintf(omi_game_log,"\nTeam 2 Final Points : %d\n",team2_points);
		if(team1_points >= 10)
		{
			printf("\n TEAM 1 IS THE WINNER !!!\n");
			fprintf(omi_game_log,"\n TEAM 1 IS THE WINNER !!!\n");
			team1_points = 0;
			team2_points = 0;
			draw = 0;
		}
		else if (team2_points >= 10)
		{
			printf("\n TEAM 2 IS THE WINNER !!! \n");
			fprintf(omi_game_log,"\n TEAM 2 IS THE WINNER !!!\n");
			team1_points = 0;
			team2_points = 0;
			draw = 0;
		}
		fprintf(omi_game_log,"\n !! END OF OMI GAME !!  \n");
		fclose(omi_game_log);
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

	

