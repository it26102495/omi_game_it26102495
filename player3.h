#ifndef PLAYER3_H
#define PLAYER3_H
#include "card.h"

void player3_card_remove_after_selection(card player[4][8],int select,int card_remain);
int  storing_player3_cards(card player[4][8],int card_remain);
int  reading_player3_cards(card player[4][8],int card_remain);
int  player3_card_selection(card player[4][8],int card_remain,card played_card[4],int leading_player,int round,char trump[],char leading_suit[]);
#endif

