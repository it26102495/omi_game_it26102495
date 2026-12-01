#ifndef PLAYER2_H
#define PLAYER2_H
#include "card.h"

void display_player2_first_four_card(card player[4][8]);
void display_player2_card(card player[4][8],int card_remain);
int  player2_card_selection(card player[4][8],int card_remain);
void player2_card_remove_after_selection(card player[4][8],int select,int card_remain);

#endif

