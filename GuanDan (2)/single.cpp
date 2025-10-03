#include "single.h"

Single::Single(const std::vector<Card>& cards, Rank level)
    : CardCombination(cards, level) {}

bool Single::operator>(const CardCombination& other) const {
    // 只能和单张比较
    if (dynamic_cast<const Single*>(&other) == nullptr) {
        return false;
    }
    
    const Card& thisCard = cards[0];
    const Card& otherCard = other.getCards()[0];
    
    // 大小王最大
    if (thisCard.isJoker() || otherCard.isJoker()) {
        if (thisCard.isJoker() && otherCard.isJoker()) {
            return thisCard.getRank() > otherCard.getRank();  // 大王比小王大
        }
        return thisCard.isJoker();  // 王牌比非王牌大
    }
    
    // 其他情况按点数比较 - 掼蛋规则：A > K > Q > ... > 3 > 2
    Rank thisRank = thisCard.getRank();
    Rank otherRank = otherCard.getRank();
    
    // 确保正确比较 - 掼蛋规则中 2 是最小的
    return thisRank > otherRank;
}

bool Single::isValid() const {
    return cards.size() == 1;
} 