#include "Player.h"
#include "Deck.h"
#include "Table.h"
#include <stdlib.h>

void initPlayer(Player* player, bool isBot, const char nickname[]) {
    player->isBot = isBot;
    player->topCardIndex = -1;
    strcpy_s(player->nickname, sizeof(player->nickname), nickname);
}

// Removes the card on given index from players hand
void removeCard(Player* player, int cardIndex) {
    
    Card* cards = player->cards;

    // Shifting the right side elements one position towards left
    for (int i = cardIndex; i < player->topCardIndex; i++) {
        cards[i] = cards[i + 1];
    }

    player->topCardIndex--;
}

// Checks if the given player has give card;
bool hasPlayerCard(Player* player, int value) {
    for (int i = 0; i <= player->topCardIndex; i++)
        if (player->cards[i].value == value) return true;
    return false;
}


// Function for bots, returns random index for card that can be played
int chooseCardToPlay(Table* table, Player* player) {
    if (!player->isBot) {
        // Should not happen, this function is only for bots
        return -2;
    }
    Card* cards = player->cards;
    Card cardOnTable = table->cards[table->topCardIndex];
    int cardsToPlay[52];
    int topCardIndex = -1;
    // pokud si má bot brát karty a má sedmu, zahraje ji
    int sedma;
    switch (table->type) {
    case PRSI:
        sedma = 0;
        break;
    case ZOLIKY:
        sedma = 5;
        break;
    }
    
    for (int i = 0; i <= player->topCardIndex; i++) {
        if (checkCard(table, player->cards[i])) {
            topCardIndex++;
            cardsToPlay[topCardIndex] = i;
        }
    }

    if (topCardIndex == -1)
        // Bot doesnt have a card to play
        return -1;
    else
        return cardsToPlay[rand() % (topCardIndex + 1)];

}

void drawHand(Player* player, CardType type) {

    printf("Karty hráče %s:\n", player->nickname);
    switch (type) {
    case PRSI:
        for (int i = 0; i <= player->topCardIndex; i++) printf("╭─────╮ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│%-2s   │ ", PRSI_VALUES[player->cards[i].value]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│  %s │ ", PRSI_COLORS[player->cards[i].color]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│   %2s│ ", PRSI_VALUES[player->cards[i].value]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("╰─────╯ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("   %d    ", i+1);
        printf("\n");
        break;
    case ZOLIKY:
        for (int i = 0; i <= player->topCardIndex; i++) printf("╭─────╮ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│%-2s   │ ", ZOLIKY_VALUES[player->cards[i].value]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│  %s  │ ", ZOLIKY_COLORS[player->cards[i].color]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│   %2s│ ", ZOLIKY_VALUES[player->cards[i].value]);
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("╰─────╯ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("   %d    ", i+1);
        printf("\n");
        break;
    }
}

void drawBotHand(Player* player){
    if (player->isBot) {
        for (int i = 0; i <= player->topCardIndex; i++) printf("╭─────╮ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│░░░░░│ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│░░░░░│ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("│░░░░░│ ");
        printf("\n");
        for (int i = 0; i <= player->topCardIndex; i++) printf("╰─────╯ ");
        printf("\n");
    }
}