#include "straight.h"
#include <algorithm>
#include "bomb.h"

Straight::Straight(const std::vector<Card>& c, Rank level)
    : CardCombination(c, level) {}

bool Straight::operator>(const CardCombination& other) const {
    // 如果other是炸弹，则顺子一定小于炸弹
    if (dynamic_cast<const Bomb*>(&other)) {
        return false;
    }
    
    // 如果other不是顺子，则无法比较
    const Straight* otherStraight = dynamic_cast<const Straight*>(&other);
    if (!otherStraight) {
        return false;
    }
    
    // 如果都是顺子，比较最大点数
    return getHighestRank() > otherStraight->getHighestRank();
}

bool Straight::isValid() const {
    // 顺子至少需要5张牌
    if (cards.size() < 5) {
        return false;
    }
    
    // 检查是否同花色且点数连续
    return isSameSuit() && isConsecutive();
}

Rank Straight::getHighestRank() const {
    // 获取顺子中最大的点数
    return cards.back().getRank();
}

bool Straight::isConsecutive() const {
    // 检查点数是否连续
    for (size_t i = 1; i < cards.size(); ++i) {
        if (static_cast<int>(cards[i].getRank()) != 
            static_cast<int>(cards[i-1].getRank()) + 1) {
            return false;
        }
    }
    return true;
}

bool Straight::isSameSuit() const {
    // 检查是否同花色
    Suit firstSuit = cards[0].getSuit();
    return std::all_of(cards.begin(), cards.end(),
        [firstSuit](const Card& card) { return card.getSuit() == firstSuit; });
}