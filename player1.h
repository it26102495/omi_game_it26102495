#ifndef PLAYER1_H
#define PLAYER1_H
#include "card.h"

void display_player1_first_four_card(card player[4][8]);
void display_player1_card(card player[4][8],int card_remain);
int  player1_card_selection(card player[4][8],int card_remain);
void player1_card_remove_after_selection(card player[4][8],int select,int card_remain);

#endif
