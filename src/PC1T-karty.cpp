// PC1T-karty.cpp: Definuje vstupní bod pro aplikaci.
//

#include "PC1T-karty.h"
#include <windows.h>
#include <stdlib.h>
#include <time.h>
using namespace std;




int main()
{


	srand((unsigned)time(NULL)); // Sets the seed for the shuffling using current time
	SetConsoleOutputCP(CP_UTF8); // For displaying Unicode in terminal
	// TODO: Zeptat se na Gamemode
	// TODO: Zeptat se na počet hráčů, jména (32 bytů), naplnit pole hráčů a int playerCount
	Player players[5];
	int playerCount=3;

	// Testovací loop pro 3 hráče
	for (int i = 0;i < playerCount;i++) {
		// Po vytvoření player se musí zavolat initPlayer
		Player player;
		initPlayer(&player, false, "pepek");

		players[i] = player;
	};	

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
	bool played = playCard(&table, &players[0], 0);


	//TODO: Když hráč nemá co hrát tak zavolat takeCard
	takeCard(&prsi, &players[0]);

	// Vykreslí aktuální stůl a pokud je měnič tak na co se mění a pokud bereš tak kolik
	drawTable(&table);

	// Vykreslí do konzole ruku daného hráče s indexy
	drawHand(&players[0], PRSI);


	//TODO: Pro boty je funkce chooseCardToPlay, vrací index náhodné karty, kterou bot může zahrát
	
	return 0;
}
	