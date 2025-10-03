#include "bomb.h"
#include <algorithm>

Bomb::Bomb(const std::vector<Card>& c, Rank level)
    : CardCombination(c, level) {}

bool Bomb::operator>(const CardCombination& other) const {
    // 如果other不是炸弹，则炸弹一定大于其他牌型
    const Bomb* otherBomb = dynamic_cast<const Bomb*>(&other);
    if (!otherBomb) {
        return true;
    }
    
    // 检查是否为王炸（两张大王和两张小王）
    bool isKingBomb = isKingOfBombs();
    bool otherIsKingBomb = otherBomb->isKingOfBombs();
    
    // 如果当前是王炸，而对方不是，则当前更大
    if (isKingBomb && !otherIsKingBomb) {
        return true;
    }
    
    // 如果当前不是王炸，而对方是，则当前更小
    if (!isKingBomb && otherIsKingBomb) {
        return false;
    }
    
    // 如果都是王炸，则平局（在掼蛋规则中通常不会出现两个王炸）
    if (isKingBomb && otherIsKingBomb) {
        return false;
    }
    
    // 普通炸弹比较：先比较张数，张数多的炸弹更大
    if (cards.size() > otherBomb->cards.size()) {
        return true;
    } else if (cards.size() < otherBomb->cards.size()) {
        return false;
    }
    
    // 张数相同时，比较点数
    return getBombRank() > otherBomb->getBombRank();
}

bool Bomb::isValid() const {
    // 检查是否为王炸
    if (isKingOfBombs()) {
        return true;
    }
    
    // 检查是否为普通炸弹（四炸、五炸、六炸、七炸、八炸）
    if (cards.size() >= 4 && cards.size() <= 8) {
        // 所有牌必须点数相同
        Rank firstRank = cards[0].getRank();
        return std::all_of(cards.begin(), cards.end(),
            [firstRank](const Card& card) { return card.getRank() == firstRank; });
    }
    
    return false;
}

bool Bomb::isKingOfBombs() const {
    // 检查是否为王炸（两张大王和两张小王）
    if (cards.size() != 4) {
        return false;
    }
    
    int bigJokerCount = 0;
    int smallJokerCount = 0;
    
    for (const auto& card : cards) {
        if (card.getRank() == BIG_JOKER) {
            bigJokerCount++;
        } else if (card.getRank() == LITTLE_JOKER) {
            smallJokerCount++;
        } else {
            return false; // 含有非王牌
        }
    }
    
    return (bigJokerCount == 2 && smallJokerCount == 2);
}

Rank Bomb::getBombRank() const {
    // 炸弹的点数就是其中任意一张牌的点数
    return cards[0].getRank();
}