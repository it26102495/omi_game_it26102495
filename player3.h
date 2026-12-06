#ifndef PLAYER3_H
#define PLAYER3_H
#include "card.h"

void display_player3_first_four_card(card player[4][8]);
void display_player3_card(card player[4][8],int card_remain);
void player3_card_remove_after_selection(card player[4][8],int select,int card_remain);
void storing_player3_cards(card player[4][8],int card_remain);
int reading_player3_cards(card player[4][8],int card_remain);

#endif

