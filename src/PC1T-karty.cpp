// PC1T-karty.cpp: Definuje vstupní bod pro aplikaci.
//

#include "PC1T-karty.h"
#include <windows.h>
#include <stdlib.h>
#include <time.h>
using namespace std;

void round(Table* table, Deck* deck, Player* player);

int main()
{
	srand((unsigned)time(NULL)); // Sets the seed for the shuffling using current time
	SetConsoleOutputCP(CP_UTF8); // For displaying Unicode in terminal
	// TODO: Zeptat se na Gamemode
	// TODO: Zeptat se na počet hráčů, jména (32 bytů), naplnit pole hráčů a int playerCount
	// vytvoření 5 hráčů pro singleplayer
	Player player1, player2, player3, player4, player5;
	int playerCount;
	// vytvoření 5 hráčů pro singleplayer

	printf("\nKolik hracu bude hrat? (min 1, max 5)\n");
	scanf_s("%d", &playerCount);
	initPlayer(&player1, false, "Pepek");
	initPlayer(&player2, true, "bot 1");
	initPlayer(&player3, true, "bot 2");
	initPlayer(&player4, true, "bot 3");
	initPlayer(&player5, true, "bot 4");
	Player players[5] = { player1, player2, player3, player4, player5 };
	// Po vytvoření decku se musí zavolat initDeck
	Deck prsi;
	initDeck(&prsi, PRSI);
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
		printf("\n--------------%d. tah odehran--------------\n", counter);
	}
	printf("\n\n%s odhodil poslední kartu, konec hry!\n\n", currentWinner);
	//TODO: Pro boty je funkce chooseCardToPlay, vrací index náhodné karty, kterou bot může zahrát
	
	return 0;
}

	void round(Table* table, Deck* deck, Player* player) {
		int cardToPlayIndex;
		// Vykreslí aktuální stůl a pokud je měnič tak na co se mění a pokud bereš tak kolik
		drawTable(table);
		if ((*table).canPlayerPlay == false)
		{
			(*table).canPlayerPlay = true;
			printf("Tah preskocen");
		}
		else if ((*table).cardsToTake > 0 && !hasPlayerSeven(player, (*deck).type)) {
			printf("\n+%d karet\n", (*table).cardsToTake);
			while ((*table).cardsToTake > 0) {
				takeCard(deck, player);
				(*table).cardsToTake--;
			}
		}
		else if (!(*player).isBot) {
			// Saves immediate vaule of table.topCardIndex
			int tableTopCardIndexNow = (*table).topCardIndex;
			// Vykreslí do konzole ruku daného hráče s indexy
			drawHand(player, (*deck).type);
			printf("\n%s - vyber číslo karty:\n", (*player).nickname);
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
		}
	}