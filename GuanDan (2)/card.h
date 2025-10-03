#ifndef CARD_H
#define CARD_H

// 花色枚举（红桃、黑桃、方块、梅花、王）
enum Suit { HEART, SPADE, DIAMOND, CLUB, JOKER };

// 点数枚举（2-A，小王，大王）
enum Rank {
    UNKNOWN = -1,  // 未知或无效点数
    TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN,
    JACK, QUEEN, KING, ACE, LITTLE_JOKER, BIG_JOKER
};

// 初始级牌为2
const Rank INITIAL_LEVEL = TWO;

class Card {
public:
    // 添加默认构造函数
    Card() : suit(Suit::SPADE), rank(Rank::UNKNOWN), m_isWild(false) {}
    Card(Suit s, Rank r, bool wild = false);
    Suit getSuit() const;
    Rank getRank() const;
    bool isJoker() const;
    bool isLevelCard() const;
    void setAsWild();
    bool isWild() const;
    bool operator<(const Card& other) const;
    bool operator==(const Card& other) const;

private:
    Suit suit;  // 花色
    Rank rank;  // 点数
    bool m_isWild;  // 是否为癞子
};
#endif // CARD_H
