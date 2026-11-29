#include "Table.h"
#include <stdlib.h>

// Takes the top card from the deck and puts it on the table
void initTable(Table* table, Deck* deck) {
	table->topCardIndex = 0;
	table->canPlayerPlay = true;
	table->cardsToTake = 0;
	table->type = deck->type;
	table->cards[table->topCardIndex] = deck->cards[deck->topCardIndex];
	table->tableColor = deck->cards[deck->topCardIndex].color;
	deck->topCardIndex--;

}

int chooseColor(Table* table, bool isBot) {
	int colourToPlay;
	// Bots choose at random
	if (isBot) {
		return rand() % 4; //FIX: modulo was off by one
	}
	// Zeptá se uživatele na barvu když zahraje měniče a vrátí tuto barvu jako int 0-3
	else {
		switch (table->type) {
		case PRSI:
			printf("\n%s  %s  %s  %s\n", PRSI_COLORS[0], PRSI_COLORS[1], PRSI_COLORS[2], PRSI_COLORS[3]);
			printf("\n 0   1   2   3\n");
			scanf_s("%d", &colourToPlay);
			while (colourToPlay < 0 || colourToPlay > 3) {
				printf("\nNeplatná barva! Zadejte 0-3: ");
				scanf_s("%d", &colourToPlay);
			}
			break;
		case ZOLIKY:
			printf("\n%s  %s  %s  %s\n", ZOLIKY_COLORS[0], ZOLIKY_COLORS[1], ZOLIKY_COLORS[2], ZOLIKY_COLORS[3]);
			printf("\n0  1  2  3\n");
			scanf_s("%d", &colourToPlay); //FIX: filtering the input if the player chooses number out of bounds
			while (colourToPlay < 0 || colourToPlay > 3) {
				printf("\nNeplatná barva! Zadejte 0-3: ");
				scanf_s("%d", &colourToPlay);
			}
			break;
		}
		return colourToPlay;
	}
	//DONE
}

// Checks if the card can be played on the current table
bool checkCard(Table* table, Card card) {

	Card tableCard = table->cards[table->topCardIndex];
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

	//Sedma can be overplayed only by sedma
	if (table->cardsToTake > 0) {
		return card.value == sedma;
	}
	//Eso can be overplayer only by eso
	if (!table->canPlayerPlay) {
		return card.value == eso;
	}

	// Card menic can change the color and can be played on any card
	if (card.value == menic) //FIX: tableCard.value changed to card.value
	{
		return true;
	}
	//FIX: if tableColor is different to the top card on the table, only the tableColor can be played, but only if menic was played
	else if (table->tableColor != tableCard.color && table->cards[table->topCardIndex].value == menic){
		if (table->tableColor == card.color) {
			return true;
		}
		else {
			return false;
		}
	}
	else if (tableCard.value == card.value || tableCard.color == card.color) {
		return true;

	}
	else {
		return false;
	}

		
	
	
}


// Puts the card on the table and removes it from players hand if it can be played
bool playCard(Table* table, Player* player, int cardIndex) {
	Card cardToPlay = player->cards[cardIndex];
	bool canBePlayed = checkCard(table, cardToPlay);
	int eso;
	int menic;
	int sedma;
	switch (table->type) {
	case PRSI:
		eso = 7;
		menic = 5;
		sedma = 0;
		break;
	case ZOLIKY:
		eso = 12;
		menic = 10;
		sedma = 5;
		break;
	}


	if (canBePlayed) {
		if (cardToPlay.value == eso) {
			table->canPlayerPlay = false;
		}
		else if (cardToPlay.value == sedma) {
			table->cardsToTake += 2;
		}
		else if (cardToPlay.value == menic) {
			table->tableColor = chooseColor(table, player->isBot);
		}



		removeCard(player, cardIndex);
		table->topCardIndex++;
		table->cards[table->topCardIndex] = cardToPlay; 
		return true;
	}
	else {
		return false;
	}
}

void drawTable(Table* table) {
	Card topCard = table->cards[table->topCardIndex];
	const char* value;
	const char* tableColor;
	const char* color;
	const char* pad;  
	int menic;

	switch (table->type) {
	case PRSI:
		value = PRSI_VALUES[topCard.value];
		color = PRSI_COLORS[topCard.color];
		tableColor = PRSI_COLORS[table->tableColor];
		pad = " ";
		menic = 5;
		break;
	case ZOLIKY:
		value = ZOLIKY_VALUES[topCard.value];
		color = ZOLIKY_COLORS[topCard.color];
		tableColor = ZOLIKY_COLORS[table->tableColor];
		pad = "  ";
		menic = 10;
		break;
	}

	printf("╭─────╮ ╭─────╮\n");
	printf("│░░░░░│ │%-2s   │\n", value);
	printf("│░░░░░│ │  %s%s│\n", color, pad);
	printf("│░░░░░│ │   %2s│\n", value);
	printf("╰─────╯ ╰─────╯\n");
	printf("   0\n\n");
	if (topCard.value == menic) {
		printf("Hraje se: %s\n", tableColor);
	}
	if (table->cardsToTake > 0) {
		printf("Lížeš %d karty!\n", table->cardsToTake);
	}
}

bool refillDeck(Table* table, Deck* deck) {
	//There is no card to take from the table, so the player cannot take a card
	if (table->topCardIndex < 1) return false;

	for (int i = table->topCardIndex - 1; i >= 0; i--) {
		deck->topCardIndex++;
		deck->cards[deck->topCardIndex] = table->cards[i];
	}
	table->cards[0] = table->cards[table->topCardIndex]; // vrchní karta zůstává na stole
	table->topCardIndex = 0;
	return true;
}

//Wrapper function, so we can access the Table structure
bool drawCard(Table* table, Deck* deck, Player* player) {
	if (deck->topCardIndex < 0 && !refillDeck(table, deck)) {
		return false; 
	}

	takeCard(deck, player);
	return true;
}

//Function for taking penalty for sedma card
void takePenalty(Table* table, Deck* deck, Player* player) {
	printf("\n+%d karet pro %s\n", table->cardsToTake, player->nickname);
	while (table->cardsToTake > 0) {
		if (!drawCard(table, deck, player)) break; //no more cards in deck, player has no card to take
		table->cardsToTake--;
	}
	table->cardsToTake = 0;
}