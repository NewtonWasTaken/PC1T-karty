#pragma once
typedef struct Card {
	int color;
	int value;
} Card;
typedef enum CardType { PRSI, ZOLIKY } CardType;
//Pole ukazatelů na const chary
const char* const PRSI_VALUES[] = { "7", "8", "9", "10", "Sp", "Sv", "K", "A" };
const char* const PRSI_COLORS[] = { "💖", "🔔", "🍃", "🌰" };

const char* const ZOLIKY_VALUES[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
const char* const ZOLIKY_COLORS[] = { "♥", "♦", "♣", "♠" };