#ifndef STRAIGHT_H
#define STRAIGHT_H

#include "cardcombination.h"

class Straight : public CardCombination {
public:
    Straight(const std::vector<Card>& c, Rank level);
    
    bool operator>(const CardCombination& other) const override;
    bool isValid() const override;
    
private:
    // 获取顺子的最大点数
    Rank getHighestRank() const;
    // 检查是否是连续的点数
    bool isConsecutive() const;
    // 检查是否都是同一花色
    bool isSameSuit() const;
};

#endif // STRAIGHT_H