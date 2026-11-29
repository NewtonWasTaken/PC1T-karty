#include "Deck.h"
#include "Player.h"
#include <stdlib.h>

// Fills the deck with given cards
void initDeck(Deck* deck, CardType type) {
	int cardCount = (type == PRSI) ? PRSI_CARDS : ZOLIKY_CARDS;
	int topCardIndex = cardCount - 1;
	int valuesCount = cardCount / COLORS_COUNT; // počet hodnot v jedné barvě

	for (int i = 0;i <= topCardIndex;i++) {
		deck->cards[i].color = i / valuesCount;
		deck->cards[i].value = i % valuesCount;
	}
	deck->type = type;
	deck->topCardIndex = topCardIndex;
}


// Randomly shuffles the given deck
void shuffleDeck(Deck* deck) {

	for (int i = deck->topCardIndex;i > 0 ;i--) {

		int j = rand() % (i + 1);
		Card temp = deck->cards[i];
		deck->cards[i] = deck->cards[j];
		deck->cards[j] = temp;


	}
}


// Takes one card from top of the deck for the given player
void takeCard(Deck* deck, Player* player) {
	int topCardIndex = deck->topCardIndex;
	if (topCardIndex < 0) return; //So we can be sure no more memory corruption occurs
	deck->topCardIndex--;
	Card card = deck->cards[topCardIndex];

	player->topCardIndex++;
	player->cards[player->topCardIndex] = card;
	
}


// Deals each player 4 cards at the begining
void dealCards(Deck* deck, Player players[], int playerCount) {
	for (int i = 0;i < CARDS_TO_DEAL;i++) {
		for (int j = 0; j < playerCount;j++) {
			takeCard(deck, players+j);
		}
	}
}