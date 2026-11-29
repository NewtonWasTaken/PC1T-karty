#pragma once

#define MAX_CARDS     52   // velikost polí karet (nejvíc karet má žolíkový balíček)
#define PRSI_CARDS    32
#define ZOLIKY_CARDS  52
#define COLORS_COUNT  4
#define CARDS_TO_DEAL 4    // kolik karet dostane každý hráč na začátku
#define MAX_PLAYERS   5
#define NAME_LEN      32   // délka přezdívky včetně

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

// Hodnoty speciálních karet pro daný typ karet
typedef struct CardRules {
	int sedma;
	int menic;
	int eso;
} CardRules;

//Definition of sedma, svrsek, eso
const CardRules RULES[] = {
	{ 0, 5, 7 },
	{ 5, 10, 12 }
};
const char* const* const COLORS[] = { PRSI_COLORS, ZOLIKY_COLORS };
const char* const COLOR_LABELS[] = { "\n 0   1   2   3\n", "\n0  1  2  3\n" };