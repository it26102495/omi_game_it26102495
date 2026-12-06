#include<stdio.h>
#include "log.h"

void logging_game_start(FILE *omi_game_log)
{
	fprintf(omi_game_log,"\n.........................\n");
	fprintf(omi_game_log,  " NEW OMI GAME STARTED !!\n");
	fflush(omi_game_log);
}

void logging_deal_start(FILE *omi_game_log,int deal_number)
{
	fprintf(omi_game_log,"\n........................\n");
	fprintf(omi_game_log,"     DEAL NO : %d\n",deal_number);
}
void logging_trump_selection(FILE *omi_game_log,int trump_selecting_player,int trump_selecting_team,char trump[])
{
	fprintf(omi_game_log,"Trump selecting player : Player %d\n",trump_selecting_player);
	fprintf(omi_game_log,"Trump selecting team   : Team %d\n",trump_selecting_team);			
	fprintf(omi_game_log,"Selected trump : %s\n",trump);
	fflush(omi_game_log);
}
void logging_trick_start(FILE *omi_game_log,int card_remain,int leading_player)
{
	fprintf(omi_game_log,"     TRICKS %d OF 8\n", 9 - card_remain);
	fprintf(omi_game_log,"Leading Player : Player %d\n",leading_player);
}
void logging_played_card(FILE *omi_game_log,int current_player,card played_card[4])
{
	fprintf(omi_game_log,"Player %d played : %s %s\n",current_player,played_card[current_player - 1].suit,played_card[current_player - 1].rank);
}
void logging_leading_suit(FILE *omi_game_log,char leading_suit[])
{
	fprintf(omi_game_log,"Leading suit : %s\n",leading_suit);
}
void logging_trick_winner(FILE *omi_game_log,int winning_players_number)
{
	fprintf(omi_game_log,"\n Player %d wins the trick\n",winning_players_number);
}
void logging_team_tricks(FILE *omi_game_log,int team1_tricks,int team2_tricks)
{
	fprintf(omi_game_log,"Team 1 tricks : %d\n",team1_tricks);
	fprintf(omi_game_log,"Team 2 tricks : %d\n",team2_tricks);
	fflush(omi_game_log);
}
void logging_final_deal_points(FILE *omi_game_log,int team1_tricks,int team2_tricks)
{
	fprintf(omi_game_log,"\n     FINAL DEAL POINTS\n");
	fprintf(omi_game_log,"Team 1 tricks : %d\n",team1_tricks);
	fprintf(omi_game_log,"Team 2 tricks : %d\n",team2_tricks);
}
void logging_deal_winner(FILE *omi_game_log,int winning_team)
{
	if(winning_team == 1)
	{
		fprintf(omi_game_log,"\n TEAM ONE WINS THE DEAL !!!\n");
	}
        else if(winning_team == 2)
	{
		fprintf(omi_game_log,"\n TEAM TWO WINS THE DEAL !!!\n");
	}
	else
	{
		fprintf(omi_game_log,"\n THE DEAL IS A DRAW !!! \n");
		fprintf(omi_game_log,"\n Winner of next deal gets 2 points. \n");
	}
}
void logging_game_scores(FILE *omi_game_log,int team1_points,int team2_points)
{
	fprintf(omi_game_log,"\n     GAME SCORES    \n");
	fprintf(omi_game_log,"Team 1 Points : %d\n",team1_points);
	fprintf(omi_game_log,"Team 2 Points : %d\n",team2_points);
	fflush(omi_game_log);
}
void logging_final_game_points(FILE *omi_game_log,int team1_points,int team2_points)
{
	fprintf(omi_game_log,"\n.........................\n");
	fprintf(omi_game_log," FINAL GAME PLAY POINTS\n");
	fprintf(omi_game_log,"\nTeam 1 Final Points : %d\n",team1_points);
	fprintf(omi_game_log,"\nTeam 2 Final Points : %d\n",team2_points);
}
void logging_game_winner(FILE *omi_game_log,int winning_team)
{
	if(winning_team == 1)
	{
		fprintf(omi_game_log,"\n TEAM 1 IS THE WINNER !!!\n");
	}
	else if(winning_team == 2)
	{
		fprintf(omi_game_log,"\n TEAM 2 IS THE WINNER !!!\n");
	}
}
void logging_game_end(FILE *omi_game_log)
{
	fprintf(omi_game_log,"\n !! END OF OMI GAME !!  \n");
}
void logging_player3_file_error(FILE *omi_game_log)
{
	fprintf(omi_game_log,"\n Game stopped !! because of player 3 file error detecting.\n");
}





