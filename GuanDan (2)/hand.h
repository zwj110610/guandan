#ifndef HAND_H
#define HAND_H

#include <vector>
#include "card.h"

class Hand {
public:
    bool isEmpty() const { return cards.empty(); }
    Hand() = default;
    void addCard(const Card& card);  // 增加牌
    void removeCards(const std::vector<Card>& cardsToRemove);  // 移除指定牌
    std::vector<Card> getAllCards() const;  // 获取所有牌
    bool containsWildCard() const;  // 是否包含癞子
    std::vector<std::vector<Card>> findValidCombinations(Rank level) const;  // 查找所有合法牌型
    bool containsCard(const Card& card) const;  // 检查是否包含特定的牌
    void clear() { cards.clear(); }  // 清空所有手牌

private:
    std::vector<Card> cards;  // 玩家手牌
    
    // 辅助函数
    void sortCards();  // 对手牌进行排序
};

#endif // HAND_H