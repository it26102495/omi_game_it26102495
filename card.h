#ifndef CARD_H
#define CARD_H
typedef struct
{
	char suit[9];
	char rank[6];
}card;
void initializing_card_deck(card deck[]);
void shuffling_card_deck(card deck[]);
#endif

