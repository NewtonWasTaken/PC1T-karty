#pragma once
#include "Card.h"
#include "Deck.h"
#include "Player.h"
typedef struct Table {
	Card cards[MAX_CARDS];
	int topCardIndex;
	CardType type;
	int tableColor;
	int cardsToTake;
	bool canPlayerPlay;
}Table;

void initTable(Table* table, Deck* deck);
bool playCard(Table* table, Player* player, int cardIndex);
bool checkCard(Table* table, Card card);
int chooseColor(Table* table, bool isBot);
void drawTable(Table* table);
bool refillDeck(Table* table, Deck* deck);
bool drawCard(Table* table, Deck* deck, Player* player);
void takePenalty(Table* table, Deck* deck, Player* player);