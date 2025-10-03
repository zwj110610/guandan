#ifndef CARDCOMBINATION_H
#define CARDCOMBINATION_H

#include <vector>
#include "card.h"

// 向前声明
class Bomb;
class Straight;

class CardCombination {
public:
    enum CombinationType {
        SINGLE,
        PAIR,
        TRIPLE,
        STRAIGHT,
        CONSECUTIVE_PAIR,  // 需对应具体类实现
        PLANE,             // 钢板 (连三对) 需对应具体类实现
        BOMB
    };
    CardCombination(const std::vector<Card>& c, Rank level);
    virtual ~CardCombination() = default;
    
    // 获取牌组
    const std::vector<Card>& getCards() const;
    
    // 创建特定的牌型组合
    static CardCombination* createCombination(const std::vector<Card>& cards, Rank level);
    
    // 比较牌型大小
    virtual bool operator>(const CardCombination& other) const;
    
    // 验证牌型合法性
    virtual bool isValid() const;
    CombinationType getType() const;
    size_t size() const;
    Rank getTopRank() const;
    bool isBomb() const;
    
protected:
    std::vector<Card> cards;     // 牌型包含的牌
    Rank currentLevel;           // 当前级牌
};

#endif // CARDCOMBINATION_H
