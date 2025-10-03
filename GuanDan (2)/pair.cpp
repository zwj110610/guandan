#include "pair.h"

Pair::Pair(const std::vector<Card>& cards, Rank level)
    : CardCombination(cards, level) {}

bool Pair::operator>(const CardCombination& other) const {
    // 只能和对子比较
    if (dynamic_cast<const Pair*>(&other) == nullptr) {
        return false;
    }
    
    // 掼蛋规则：按照牌点大小比较，A > K > Q > ... > 3 > 2
    // 对子比较就是比较点数大小
    Rank thisRank = cards[0].getRank();
    Rank otherRank = other.getCards()[0].getRank();
    
    // 确保正确比较 - 掼蛋规则中 2 是最小的
    return thisRank > otherRank;
}

bool Pair::isValid() const {
    return cards.size() == 2 && cards[0].getRank() == cards[1].getRank();
} 