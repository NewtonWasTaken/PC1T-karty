// PC1T-karty.h: Soubor k zahrnutí pro standardní systémové soubory k zahrnutí
// nebo soubory k zahrnutí specifické pro projekt.

#pragma once

#include "Deck.h"
#include "Player.h"
#include "Table.h"
#include "Stats.h"

void playRound(Table* table, Deck* deck, Player* player);
void playGame(int gameMode, CardType type, Stats* stats);

