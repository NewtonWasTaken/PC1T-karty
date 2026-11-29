// PC1T-karty.cpp: Definuje vstupní bod pro aplikaci.
//

#include "PC1T-karty.h"
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

void round(Table* table, Deck* deck, Player* player);
void playGame(int gameMode, CardType type, Stats* stats);

int main()
{
	srand((unsigned)time(NULL)); // Sets the seed for the shuffling using current time
	SetConsoleOutputCP(CP_UTF8); // For displaying Unicode in terminal
	SetConsoleCP(CP_UTF8); //For reading unicode names
	Stats stats;
	loadStats(&stats);

	int choice;
	int settingsChoice;
	CardType type = PRSI; //Default is PRSI cards
	do {
		system("cls");
		printf("=== PRŠÍ ===\n");
		printf("1 - Nová hra (singleplayer)\n");
		printf("2 - Nová hra (multiplayer)\n");
		printf("3 - Statistiky\n");
		printf("4 - Změnit typ karet\n");
		printf("0 - Konec\n");
		scanf_s("%d", &choice);

		switch (choice) {
		case 1:
		case 2:
			playGame(choice, type, &stats);   // 1 = single, 2 = multi
			break;
		case 3:
			system("cls");
			showStats(&stats);
			printf("\n\nZtiskni libovolnou klávesu pro pokračování...");
			_getch();
			break;
		case 4:
			system("cls");
			printf("=== Nastavení ===\n");
			printf("1 - Mariášové karty\n");
			printf("2 - Žolíkové karty\n");
			scanf_s("%d", &settingsChoice);
			switch (settingsChoice) {
			case 1:
				type = PRSI;
				break;
			case 2:
				type = ZOLIKY;
				break;
			}
			break;
		case 0:
			break;
		default:
			printf("Neplatná volba!\n");
			Sleep(1500);
		}
	} while (choice != 0);
	
	return 0;

}

void playGame(int gameMode, CardType type, Stats* stats) {
	// vytvoření 5 hráčů pro singleplayer
	Player players[5];
	int playerCount, noOfBots, noOfLivingPlayers;
	char livingPlayers[5][32];
	char bots[][6] = { "Bot 1", "Bot 2", "Bot 3", "Bot 4", "Bot 5" };
	// show stats choice
	
	// for singleplayer mode
	if (gameMode == 1) {
		printf("\nZadejte své jméno (bez mezer, 31 znaku): ");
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
			initPlayer(&players[i], true, bots[i - 1]);
		}
		playerCount = noOfBots + 1;
	}
	// for multiplayer mode
	else if (gameMode == 2) {
		printf("\nZadejte hráčů (2-5): ");
		scanf_s("%d", &noOfLivingPlayers);
		while (noOfLivingPlayers < 2 || noOfLivingPlayers > 5) { //FIX: it filtered 5 players option, and multiplayer makes no sense with one player
			printf("\nNeplatná hodnota! Zadejte platnou!\n");
			scanf_s("%d", &noOfLivingPlayers);
		}
		for (int i = 0; i < noOfLivingPlayers; i++) {
			printf("\nZadejte své jméno (bez mezer, 31 znaku): ");
			scanf_s("%s", &livingPlayers[i], 32);
		}

		//player initialization
		for (int j = 0; j < noOfLivingPlayers; j++) {
			initPlayer(&players[j], false, livingPlayers[j]);
		}
		playerCount = noOfLivingPlayers;
	}

	// Po vytvoření decku se musí zavolat initDeck
	Deck deck;
	initDeck(&deck, type);
	// Zamíchá všechny karty aktuálně v balíčku, děláme jenom na začátku
	shuffleDeck(&deck);
	// Na začátku se hráčům musí rozdat karty
	dealCards(&deck, players, playerCount);
	// Po vytvoření tablu se musí zavolat initTable
	Table table;
	initTable(&table, &deck);

	int lowestNoOfCards = 100;
	int counter = 0;
	char currentWinner[32];
	while (lowestNoOfCards > -1) {
		if (gameMode == 2) {
			system("cls");
			printf("Na tahu je %s. Stiskni libovnolnou klávesu pro zobrazení karet...", players[counter % playerCount].nickname);
			_getch();//Added the enter before next player in multiplayer is playing, getch ignores \n at the end of input
			system("cls");
		}
		printf("\n--------------%d. tah--------------\n", counter + 1);
		round(&table, &deck, &players[counter % playerCount]);

		if (players[counter % playerCount].topCardIndex < lowestNoOfCards) {
			lowestNoOfCards = players[counter % playerCount].topCardIndex;
			strcpy_s(currentWinner, sizeof(currentWinner), players[counter % playerCount].nickname);
		}
		counter += 1;
		// Jestliže se hraje multiplayer, pak smaže obrazovku po každém hráči
		if (gameMode != 2) {
			system("cls");
		}

	}
	printf("\n\n%s odhodil poslední kartu, konec hry!\n\n", currentWinner);
	//Zápis do souboru
	writeWin(stats, currentWinner);
	printf("\n\nZtiskni libovolnou klávesu pro pokračování...");
	_getch();
	
}

void round(Table* table, Deck* deck, Player* player) {
		int cardToPlayIndex;
		int menic;
		int sedma;
		int eso;
		switch (table->type) {
		case PRSI:
			menic = 5;
			sedma = 0;
			eso = 7;
			break;
		case ZOLIKY:
			menic = 10;
			sedma = 5;
			eso = 12;
			break;
		}
		// Vykreslí aktuální stůl a pokud je měnič tak na co se mění a pokud bereš tak kolik
		drawTable(table);
		if (!table->canPlayerPlay && !hasPlayerCard(player, eso)) {
			table->canPlayerPlay = true;
			printf("\nTah hráče %s přeskočen\n", player->nickname);
			Sleep(3000);
		}
		else if (table->cardsToTake > 0 && !hasPlayerCard(player, sedma)) {
			takePenalty(table, deck, player);
			Sleep(3000);
		}
		else if (!player->isBot) {
			// Vykreslí do konzole ruku daného hráče s indexy
			drawHand(player, deck->type);
			if (table->cardsToTake > 0)
				printf("\nMůžeš přebít sedmou, nebo zadej 0 a lízni si %d karet.", table->cardsToTake); //Hint for player that he can play sedma or take the penalty
			if (!table->canPlayerPlay)
				printf("\nMůžeš přebít esem, nebo zadej 0 a stojíš.");
			printf("\n%s - vyber číslo karty: ", player->nickname);	
			scanf_s("%d", &cardToPlayIndex);
			while (cardToPlayIndex < 0 || cardToPlayIndex > player->topCardIndex + 1 || (cardToPlayIndex != 0 && !playCard(table, player, cardToPlayIndex - 1))) { //FIX: playCard was called before checking if player has chosen to take card, which lead to corruption of memory
				if (cardToPlayIndex < 0 || cardToPlayIndex >player->topCardIndex + 1) printf("\nZadejte platnou hodnotu\n");
				else printf("\nTuto kartu nelze dle pravidel zahrát!\n");
				scanf_s("%d", &cardToPlayIndex);
			}
			if (cardToPlayIndex  == 0) {
				if (!table->canPlayerPlay) {
					table->canPlayerPlay = true;               // The player chose to not play instead of playing another eso
					printf("\n%s stojí.\n", player->nickname);
				}
				else if (table->cardsToTake > 0) {
					takePenalty(table, deck, player);   // The player chose to take the penalty instead of playing another sedma
				}
				else if (!drawCard(table, deck, player)) {
					printf("\nNení co líznout, %s stojí.\n", player->nickname);
				}//FIX: Fixed edge case where the player has no cards to take
			}
		}
		else if (player->isBot) {
			//drawHand(player, deck->type);
			drawBotHand(player);
			printf("\nNa rade je: %s\n", player->nickname);
			// Vykreslí do konzole ruku daného hráče s 
			int indexToPlay = chooseCardToPlay(table, player);
			if (indexToPlay == -1) {
				if (drawCard(table, deck, player)) printf("%s si lízl kartu.\n", player->nickname);
				else printf("Není co líznout, %s stojí.\n", player->nickname); //FIX: Fixed edge case where the player has no cards to take
				}
			else {
				playCard(table, player, indexToPlay); //FIX: chooseCardToPlay was called twice which lead to memory corruption
			}
			Sleep(3000);
		}
	}
