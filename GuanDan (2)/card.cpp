#include "card.h"
Rank currentLevel_G=INITIAL_LEVEL;
Card::Card(Suit s, Rank r, bool wild) : suit(s), rank(r), m_isWild(wild) {}

Suit Card::getSuit() const {
    return suit;
}

Rank Card::getRank() const {
    return rank;
}

bool Card::isJoker() const {
    return suit == JOKER;
}

bool Card::isLevelCard() const {
    return rank == currentLevel_G;
}

void Card::setAsWild() {
    m_isWild = true;
}

bool Card::isWild() const {
    return m_isWild;
}

bool Card::operator<(const Card& other) const {
    // 大小王最大
    if (isJoker() || other.isJoker()) {
        if (isJoker() && other.isJoker()) {
            return rank < other.rank;  // 大王比小王大
        }
        return !isJoker();  // 王牌比非王牌大
    }
    
    // 癞子比非癞子大
    if (isWild() != other.isWild()) {
        return !isWild();
    }
    
    // 级牌比非级牌大
    if (isLevelCard() != other.isLevelCard()) {
        return !isLevelCard();
    }
    
    // 其他情况按点数比较
    return rank < other.rank;
}

bool Card::operator==(const Card& other) const {
    return suit == other.suit && rank == other.rank;
}
