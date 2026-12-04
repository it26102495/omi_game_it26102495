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
int automative_card_selection(card player[4][8],int current_player,int card_remain,char leading_suit[],int round);
#endif

