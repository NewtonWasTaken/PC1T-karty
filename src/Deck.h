#pragma once
#include "Card.h"


typedef struct Player Player;

typedef struct Deck {
	int topCardIndex;
	Card cards[52];
	CardType type;
} Deck;

void initDeck(Deck* deck, CardType type);
void shuffleDeck(Deck* deck);
void takeCard(Deck* deck, Player* player);
void dealCards(Deck* deck, Player players[], int playerCount);