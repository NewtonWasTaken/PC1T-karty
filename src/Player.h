#pragma once
#include "Card.h"
#include <string.h>
#include <stdio.h>

typedef struct Deck Deck;
typedef struct Table Table;

typedef struct Player{
	bool isBot;
	int topCardIndex;
	Card cards[MAX_CARDS];
	char nickname[NAME_LEN];
} Player;

int chooseCardToPlay(Table* table, Player* player);
void removeCard(Player* player, int cardIndex);
void initPlayer(Player* player, bool isBot, const char nickname[]);
void drawHand(Player* player, CardType type);
bool hasPlayerCard(Player* player, int value);
void drawBotHand(Player* player);