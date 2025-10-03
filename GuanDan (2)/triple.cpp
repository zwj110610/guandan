#include "triple.h"

Triple::Triple(const std::vector<Card>& cards, Rank level)
    : CardCombination(cards, level) {}

bool Triple::operator>(const CardCombination& other) const {
    // 只能和三张比较
    if (dynamic_cast<const Triple*>(&other) == nullptr) {
        return false;
    }
    
    // 掼蛋规则：按照牌点大小比较，A > K > Q > ... > 3 > 2
    // 三张比较就是比较点数大小
    Rank thisRank = cards[0].getRank();
    Rank otherRank = other.getCards()[0].getRank();
    
    // 确保正确比较 - 掼蛋规则中 2 是最小的
    return thisRank > otherRank;
}

bool Triple::isValid() const {
    return cards.size() == 3 && 
           cards[0].getRank() == cards[1].getRank() && 
           cards[1].getRank() == cards[2].getRank();
} 