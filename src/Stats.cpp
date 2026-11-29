#include "Stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void loadStats(Stats* stats) {
	stats->count = 0;
	FILE* f = fopen(STAT_FILE, "r");
	if (!f) return;
	while (stats->count < MAX_PLAYERS_IN_STATS && fscanf_s(f, "%d %31[^\n]", &stats->players[stats->count].wins, stats->players[stats->count].name, (unsigned)sizeof(stats->players[stats->count].name)) == 2) { //FIX: changed the order of wins and names to fix reading names with space in it and added sizeof(name), which is needed here
		stats->count++;

	}
	fclose(f);
}
int compare(const void* a, const void* b) {
	return ((const statsPlayer*)b)->wins - ((const statsPlayer*)a)->wins;
}
void saveStats(Stats* stats) {
	FILE* f = fopen(STAT_FILE, "w");
	if (!f) return;
	for (int i = 0; i < stats->count; i++)
		fprintf(f, "%d %s\n", stats->players[i].wins, stats->players[i].name);
	fclose(f);
}
void writeWin(Stats* stats, char* name) {
	int i;
	for (i = 0; i < stats->count; i++)
		if (strcmp(stats->players[i].name, name) == 0) {
			stats->players[i].wins++;
			break;
		}
	if (i == stats->count) {
		strncpy(stats->players[stats->count].name, name, NAME_LEN - 1);
		stats->players[stats->count].name[NAME_LEN - 1] = '\0';
		stats->players[stats->count].wins = 1;
		stats->count++;
	}
	qsort(stats->players, stats->count, sizeof(statsPlayer), compare);
	if (stats->count > MAX_PLAYERS_IN_STATS) stats->count = MAX_PLAYERS_IN_STATS;
	saveStats(stats);
}

void showStats(Stats* stats) {
	printf("=== TOP 10 HRACU ===\n");
	for (int i = 0; i < stats->count; i++)
		printf("%2d. %-20s %d\n", i + 1, stats->players[i].name, stats->players[i].wins);
}