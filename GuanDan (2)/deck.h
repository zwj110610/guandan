#ifndef DECK_H
#define DECK_H

#include <vector>
#include "card.h"

class Deck {
public:
    Deck(Rank initialLevel);
    void shuffle();          // 洗牌
    std::vector<Card> deal(int num);  // 发指定数量的牌
    void updateLevel(Rank newLevel);  // 更新级牌

Rank currentLevel;            // 当前级牌
private:
    std::vector<Card> cards;      // 两副牌共108张
    //Rank currentLevel;            // 当前级牌
    void initializeDeck();        // 初始化牌组
    void markLevelCardsAsWild();  // 标记红桃级牌为癞子
};

#endif // DECK_H
