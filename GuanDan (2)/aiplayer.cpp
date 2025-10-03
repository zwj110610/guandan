#include "aiplayer.h"
#include "rulechecker.h"
#include <algorithm>
#include <QDebug>


AIPlayer::AIPlayer(Rank level) 
    : Player(false, level),  // AI玩家固定为非人类玩家
      ruleChecker(new RuleChecker(static_cast<int>(level))) {} // 传递当前等级

// 比较两张牌的大小，按照掼蛋规则（2是最小的）
bool compareCardRanks(const Card& a, const Card& b) {
    // 大小王最大
    if (a.isJoker() || b.isJoker()) {
        if (a.isJoker() && b.isJoker()) {
            return a.getRank() > b.getRank();  // 大王比小王大
        }
        return a.isJoker();  // 王牌比非王牌大
    }
    
    // 其他情况按点数比较 - 掼蛋规则：A > K > Q > ... > 3 > 2
    return a.getRank() > b.getRank();
}

// 比较两组牌的大小，按照掼蛋规则（优先选择较小的牌组）
bool compareCardCombinations(const std::vector<Card>& a, const std::vector<Card>& b) {
    // 优先选择较小的牌组
    if (a.size() != b.size()) {
        return a.size() < b.size();
    }
    
    // 牌组大小相同时，选择点数较小的
    // 注意：2是最小的，所以getRank()较小的牌反而更大
    return !compareCardRanks(a[0], b[0]); // 反向比较，选择较小的牌
}

// 单一定义findOptimalPlay函数
std::vector<Card> AIPlayer::findOptimalPlay(const std::vector<Card>& lastPlayed) {
    auto allCards = hand.getAllCards();
    qDebug() << "AI当前手牌数:" << allCards.size();
    QString handStr = "AI手牌:";
    for (const Card& c : allCards) handStr += QString(" %1-%2").arg(c.getSuit()).arg(c.getRank());
    qDebug() << handStr;
    qDebug()<<"判断AI可选组数为空";
    auto validCombinations = hand.findValidCombinations(currentLevel);
    if(validCombinations.empty()) {
        qDebug()<<"AI可选组数为空";
    }
    qDebug() << "AI可选组合数:" << validCombinations.size();
    for (const auto& comb : validCombinations) {
        QString s = "组合:";
        for (const Card& c : comb) s += QString(" %1-%2").arg(c.getSuit()).arg(c.getRank());
        qDebug() << s;
    }

    // 如果没有上一手牌，直接返回最小的有效组合
    if (lastPlayed.empty()) {
        if (validCombinations.empty()) {
            qDebug() << "AI没有合适的牌型，选择跳过";
            return {};
        }
        
        // 按照牌的大小排序，优先出小牌
        std::sort(validCombinations.begin(), validCombinations.end(), compareCardCombinations);
        
        qDebug() << "AI选择出牌:" << &validCombinations.front();
        return validCombinations.front();
    }

 
    std::vector<std::vector<Card>> beatableCombinations;
    for (const auto& combo : validCombinations) {
        if (ruleChecker->canBeat(lastPlayed, combo)) {
            beatableCombinations.push_back(combo);
        }
    }

    if (beatableCombinations.empty()) {
        qDebug() << "AI没有能压过上一手牌的组合，选择跳过";
        return {};
    }

    // 按照牌的大小排序，优先出小牌
    std::sort(beatableCombinations.begin(), beatableCombinations.end(), compareCardCombinations);

    auto v = beatableCombinations.front();
    qDebug()<<"AI选择出牌：";
    if(!v.empty()){
        for(auto item : v){
            qDebug()<<item.getRank();
        }
    }
    return beatableCombinations.front();
}

// 保留playCards函数的实现
std::vector<Card> AIPlayer::playCards(const std::vector<Card>& lastPlayed) {
    return findOptimalPlay(lastPlayed);
}

int AIPlayer::getCurrentLevel() const {
    return static_cast<int>(currentLevel);
}
