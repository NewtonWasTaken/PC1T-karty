#pragma once
#include "Card.h"
#define MAX_PLAYERS_IN_STATS 10
#define STAT_FILE "statistiky.txt"

typedef struct {
	char name[NAME_LEN];
	int wins;
} statsPlayer;

typedef struct {
	statsPlayer players[MAX_PLAYERS_IN_STATS + 1];
	int count;
} Stats;

void loadStats(Stats* stats);
int compare(const void* a, const void* b);
void saveStats(Stats* stats);
void writeWin(Stats* stats, char* name);
void showStats(Stats* stats);