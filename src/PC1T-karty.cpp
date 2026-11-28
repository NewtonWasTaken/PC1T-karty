// PC1T-karty.cpp: Definuje vstupní bod pro aplikaci.
//

#include "PC1T-karty.h"
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLYAERS_IN_STATS 10
#define STAT_FILE "statistiky.txt"

typedef struct {
	char name[32];
	int wins;
} statsPlayer;

statsPlayer stats[MAX_PLYAERS_IN_STATS + 1];
int playersInStatsNum = 0;
using namespace std;

void round(Table* table, Deck* deck, Player* player);
void loadStats(statsPlayer* stats);
int compare(const void* a, const void* b);
void saveStats();
void writeWin(char* name);
void showStats(statsPlayer* stats);

int main()
{
	srand((unsigned)time(NULL)); // Sets the seed for the shuffling using current time
	SetConsoleOutputCP(CP_UTF8); // For displaying Unicode in terminal
	// TODO: Zeptat se na Gamemode
	// TODO: Zeptat se na počet hráčů, jména (32 bytů), naplnit pole hráčů a int playerCount
	// vytvoření 5 hráčů pro singleplayer
	Player players[5];
	int playerCount, noOfBots, noOfLivingPlayers, gameMode, deckChoice;
	char livingPlayers[5][32];
	char bots[][6] = { "Bot 1", "Bot 2", "Bot 3", "Bot 4", "Bot 5" };
	// show stats choice
	loadStats(stats);
	showStats(stats);
	// deck choice
	printf("\nZadejte:\n1 pro mariasove\n2 pro zolikove\n");
	scanf_s("%d", &deckChoice);
	while (deckChoice <= 0 || deckChoice > 2) {
		printf("\nNeplatná hodnota! Zadejte platnou!\n");
		scanf_s("%d", &deckChoice);
	}
	// Mode choice
	printf("\nZadejte:\n1 pro singleplayer\n2 pro multiplayer\n");
	scanf_s("%d", &gameMode);
	while (gameMode <= 0 || gameMode > 2) {
		printf("\nNeplatná hodnota! Zadejte platnou!\n");
		scanf_s("%d", &gameMode);
	}
	// for singleplayer mode
	if (gameMode == 1) {
		printf("\nZadejte své jméno: ");
		scanf_s("%s", &livingPlayers[0], 32);
		printf("\nZadejte počet protivníků (1-4): ");
		scanf_s("%d", &noOfBots);
		while (noOfBots <= 0 || noOfBots > 4) {
			printf("\nNeplatná hodnota! Zadejte platnou!\n");
			scanf_s("%d", &noOfBots);
		}
		//player initialization
		initPlayer(&players[0], false, livingPlayers[0]);
		for (int i = 1; i < noOfBots + 1; i++) {
			initPlayer(&players[i], true, bots[i-1]);
		}
		playerCount = noOfBots + 1;
	}
	// for multiplayer mode
	else if (gameMode == 2) {
		printf("\nZadejte hráčů (1-5): ");
		scanf_s("%d", &noOfLivingPlayers);
		while (noOfLivingPlayers <= 0 || noOfLivingPlayers > 4) {
			printf("\nNeplatná hodnota! Zadejte platnou!\n");
			scanf_s("%d", &noOfLivingPlayers);
		}
		for (int i = 0; i < noOfLivingPlayers; i++) {
			printf("\nZadejte své jméno: ");
			scanf_s("%s", &livingPlayers[i], 32);
		}

		//player initialization
		for (int j = 0; j < noOfLivingPlayers; j++) {
			initPlayer(&players[j], false, livingPlayers[j]);
		}
		playerCount = noOfLivingPlayers;
	}

	// Po vytvoření decku se musí zavolat initDeck
	Deck prsi;
	(deckChoice == 1) ? initDeck(&prsi, PRSI) : initDeck(&prsi, ZOLIKY);
	// Zamíchá všechny karty aktuálně v balíčku, děláme jenom na začátku
	shuffleDeck(&prsi);
	// Na začátku se hráčům musí rozdat karty
	dealCards(&prsi, players, playerCount);
	// Po vytvoření tablu se musí zavolat initTable
	Table table;
	initTable(&table, &prsi);

	//TODO: před tím, než hráč bude hrát, musí se zkontrolovat, že:
	// (*table).canPlayerPlay -> pokud ne přeskakuje se tah
	// (*table).cardsToTake > 0 -> zavolat hasPlayerSeven, pokud ne tak bere cardsToTake a nastavuje se na 0, jinak se muze rozhodnout jestli chce karty brat nebo prebit 7, ta automaticky pridava cardsToTake 
	// 
	// TODO: U playCard musí proběhnout validace, že index je v rangi karet: cardIndex <= (*player).topCardIndex
	// TODO: funkce chooseColor v Table.cpp, staci dodelat jenom ji, jinak funkce uz je napojena a v kodu se s ni pocita

	//TODO: Když hráč nemá co hrát tak zavolat takeCard
	int lowestNoOfCards = 100;
	int counter = 0;
	char currentWinner[32];
	while (lowestNoOfCards > -1){
		round(&table, &prsi, &players[counter%playerCount]);

		if (players[counter % playerCount].topCardIndex < lowestNoOfCards) {
			lowestNoOfCards = players[counter % playerCount].topCardIndex;
			strcpy_s(currentWinner, sizeof(currentWinner), players[counter % playerCount].nickname);
		}
		counter += 1;
		// Jestliže se hraje multiplayer, pak smaže obrazovku po každém hráči
		if (gameMode == 2) system("cls");
		printf("\n--------------%d. tah--------------\n", counter+1);
	}
	printf("\n\n%s odhodil poslední kartu, konec hry!\n\n", currentWinner);
	//TODO: Pro boty je funkce chooseCardToPlay, vrací index náhodné karty, kterou bot může zahrát
	//Zápis do souboru
	writeWin(currentWinner);
	
	return 0;
}

	void round(Table* table, Deck* deck, Player* player) {
		int cardToPlayIndex;
		// Vykreslí aktuální stůl a pokud je měnič tak na co se mění a pokud bereš tak kolik
		drawTable(table);
		if ((*table).canPlayerPlay == false)
		{
			(*table).canPlayerPlay = true;
			printf("\nTah hrace %s preskocen\n", (*player).nickname);
			// Zastaví program na 5 sekund
			Sleep(5000);
		}
		else if ((*table).cardsToTake > 0 && !hasPlayerSeven(player, (*deck).type)) {
			printf("\n+%d karet pro %s\n", (*table).cardsToTake, (*player).nickname);
			while ((*table).cardsToTake > 0) {
				takeCard(deck, player);
				(*table).cardsToTake--;
			}
			// Zastaví program na 5 sekund
			Sleep(5000);
		}
		else if (!(*player).isBot) {
			// Saves immediate vaule of table.topCardIndex
			int tableTopCardIndexNow = (*table).topCardIndex;
			// Vykreslí do konzole ruku daného hráče s indexy
			drawHand(player, (*deck).type);
			printf("\n%s - vyber číslo karty: ", (*player).nickname);
			scanf_s("%d", &cardToPlayIndex);
			while (cardToPlayIndex < 0 || cardToPlayIndex > (*player).topCardIndex + 1 || (!playCard(table, player, cardToPlayIndex - 1) && cardToPlayIndex != 0)) {
				if (cardToPlayIndex < 0 || cardToPlayIndex >(*player).topCardIndex + 1) printf("\Zadejte platnou hodnotu\n");
				// indicates if card was played (table.topCardIndex is greater than it was at start of the round)
				else if ((*table).topCardIndex > tableTopCardIndexNow) printf("\nKarta zahrana!\n");
				else printf("\Tuto kartu nezlze dle pravidel zahrát!\n");
				scanf_s("%d", &cardToPlayIndex);
			}
			if (cardToPlayIndex - 1 == -1) {
				takeCard(deck, player);
			}
		}
		else if ((*player).isBot) {
			//drawHand(player, (*deck).type);
			printf("\nNa rade je: %s\n", (*player).nickname);
			// Vykreslí do konzole ruku daného hráče s indexy
			if (chooseCardToPlay(table, player) == -1) {
				takeCard(deck, player);
				}
			bool played = playCard(table, player, chooseCardToPlay(table, player));
			Sleep(3000);
		}
	}
	void loadStats(statsPlayer* stats) {
		FILE* f = fopen(STAT_FILE, "r");
		if (!f) return;
		while (playersInStatsNum < MAX_PLYAERS_IN_STATS && fscanf_s(f, "%31s %d", stats[playersInStatsNum].name, &stats[playersInStatsNum].name) == 2) {
			playersInStatsNum++;
			fclose(f);
		}
	}
	int compare(const void* a, const void* b) {
		return ((const statsPlayer*)b)->wins - ((const statsPlayer*)a)->wins;
	}
	void saveStats() {
		FILE* f = fopen(STAT_FILE, "w");
		if (!f) return;
		for (int i = 0; i < playersInStatsNum; i++)
			fprintf(f, "%s %d\n", stats[i].name, stats[i].wins);
		fclose(f);
	}
	void writeWin(char* name) {
		int i;
		for (i = 0; i < playersInStatsNum; i++)
			if (strcmp(stats[i].name, name) == 0) {
				stats[i].wins++;
				break;
			}
		if (i == playersInStatsNum) {
			strncpy(stats[playersInStatsNum].name, name, 31);
			stats[playersInStatsNum].name[31] = '\0';
			stats[playersInStatsNum].wins = 1;
			playersInStatsNum++;
		}
		qsort(stats, playersInStatsNum, sizeof(statsPlayer), compare);
		if (playersInStatsNum > MAX_PLYAERS_IN_STATS) playersInStatsNum = MAX_PLYAERS_IN_STATS;
		saveStats();
	}

	void showStats(statsPlayer* stats) {
		printf("=== TOP 10 HRACU ===\n");
		for (int i = 0; i < playersInStatsNum; i++)
			printf("%2d. %-20s %d\n", i + 1, stats[i].name, stats[i].wins);
	}