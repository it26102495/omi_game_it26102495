#ifndef LOG_H
#define LOG_H

#include<stdio.h>
#include "card.h"

void logging_game_start(FILE *omi_game_log);
void logging_deal_start(FILE *omi_game_log,int deal_number);
void logging_trump_selection(FILE *omi_game_log,int trump_selecting_player,int trump_selecting_team,char trump[]);
void logging_trick_start(FILE *omi_game_log,int card_remain,int leading_player);
void logging_played_card(FILE *omi_game_log,int current_player,card played_card[4]);
void logging_leading_suit(FILE *omi_game_log,char leading_suit[]);
void logging_trick_winner(FILE *omi_game_log,int winning_players_number);
void logging_team_tricks(FILE *omi_game_log,int team1_tricks,int team2_tricks);
void logging_final_deal_points(FILE *omi_game_log,int team1_tricks,int team2_tricks);
void logging_deal_winner(FILE *omi_game_log,int winning_team);
void logging_game_scores(FILE *omi_game_log,int team1_points,int team2_points);
void logging_final_game_points(FILE *omi_game_log,int team1_points,int team2_points);
void logging_game_winner(FILE *omi_game_log,int winning_team);
void logging_game_end(FILE *omi_game_log);
void logging_player3_file_error(FILE *omi_game_log);

#endif


