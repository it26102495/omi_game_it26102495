#ifndef PLAYER4_H
#define PLAYER4_H
#include "card.h"

void display_player4_first_four_card(card player[4][8]);
void display_player4_card(card player[4][8],int card_remain);
int  player4_card_selection(card player[4][8],int card_remain);
void player4_card_remove_after_selection(card player[4][8],int select,int card_remain);

#endif

