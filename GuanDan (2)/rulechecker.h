#ifndef RULECHECKER_H
#define RULECHECKER_H

#include <vector>
#include "card.h"
#include "cardcombination.h"

class RuleChecker {
public:
    RuleChecker(int level);
    enum CombinationType {
        SINGLE,
        PAIR,
        TRIPLE,
        TRIPLE_WITH_PAIR,
        STRAIGHT,
        CONSECUTIVE_PAIR,
        BOMB
    };
    // 验证牌型合法性（含癞子替换）
    bool validateCombination(const std::vector<Card>& cards) const;
    
    // 当前牌是否能压过上一手
    bool canBeat(const std::vector<Card>& last, const std::vector<Card>& current) const;
    bool isValidTripleWithPair(const std::vector<Card>& cards) const;
    // 更新级牌
    void setCurrentLevel(Rank newLevel);
    
    // 牌型识别公共方法
    bool isBomb(const std::vector<Card>& cards) const;
    bool isStraight(const std::vector<Card>& cards) const;
    bool isConsecutivePairs(const std::vector<Card>& cards) const;
    
private:
    Rank currentLevel;  // 当前级牌
    
    // 辅助函数
    bool isValidSingle(const std::vector<Card>& cards) const;
    bool isValidPair(const std::vector<Card>& cards) const;
    bool isValidTriple(const std::vector<Card>& cards) const;
    bool isValidBomb(const std::vector<Card>& cards) const;
    bool isValidStraight(const std::vector<Card>& cards) const;
    bool isValidConsecutivePair(const std::vector<Card>& cards) const;
    CombinationType detectType(const std::vector<Card>& cards) const;
    // 处理癞子替换
    std::vector<std::vector<Card>> generateWildCardCombinations(
        const std::vector<Card>& cards) const;
};

#endif // RULECHECKER_H
