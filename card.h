#ifndef CARD_H
#define CARD_H
typedef struct
{
	char suit[9];
	char rank[6];
}card;
void initializing_card_deck(card deck[]);
void shuffling_card_deck(card deck[]);
void distributing_card(card deck[],card player[4][8]);
void trump_selection(char trump[]);
void distributing_remaining_card(card deck[],card player[4][8]);
int  convert_rank_to_value(char rank[]);
int  check_leading_suit(card player[4][8], int current_player,int card_remain,char leading_suit[]);
void automating_trump_selection(card player[4][8],int trump_selecting_player,char trump[]);
int  comparing_playing_cards(card selected_card,card winning_card,char trump[],char leading_suit[]);
int  currently_played_trick_winner(card player[4],int leading_player,int round,char trump[],char leading_suit[]);
int  team2_players_card_selection(card player[4][8],int current_player,int card_remain,card played_card[4],int leading_player,int round,char trump[],char leading_suit[]);
int  calculating_deal_points(int winning_team,int trump_selecting_team,int draw);
int  trick_winner_function(card played_card[4],char trump[],char leading_suit[]);
#endif

