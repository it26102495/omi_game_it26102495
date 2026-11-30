#ifndef PLAYER_H
#define PLAYER_H
#include "card.h"

void display_first_four_card(card player[4][8]);
void display_player_card(card player[4][8],int card_remain);
int  user_card_selection(card player[4][8],int card_remain);
void user_card_remove_after_selection(card player[4][8],int select,int card_remain);

#endif
