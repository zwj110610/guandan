#include "cardcombination.h"
#include "bomb.h"
#include "straight.h"
#include "single.h"
#include "pair.h"
#include "triple.h"
#include <algorithm>
#include <map>
#include <typeinfo>

CardCombination::CardCombination(const std::vector<Card>& c, Rank level)
    : cards(c), currentLevel(level) {
    // 对牌进行排序
    std::sort(cards.begin(), cards.end());
}

const std::vector<Card>& CardCombination::getCards() const {
    return cards;
}

CardCombination* CardCombination::createCombination(const std::vector<Card>& cards, Rank level) {
    // 如果是空牌，返回nullptr
    if (cards.empty()) {
        return nullptr;
    }

    // 创建具体的牌型对象
    // 首先尝试创建炸弹
    CardCombination* bomb = new Bomb(cards, level);
    if (bomb->isValid()) {
        return bomb;
    }
    delete bomb;
    
    // 尝试创建顺子
    CardCombination* straight = new Straight(cards, level);
    if (straight->isValid()) {
        return straight;
    }
    delete straight;
    
    // 处理单张、对子、三张
    if (cards.size() == 1) {
        // 单张
        return new Single(cards, level);
    } else if (cards.size() == 2 && cards[0].getRank() == cards[1].getRank()) {
        // 对子
        return new Pair(cards, level);
    } else if (cards.size() == 3 && 
               cards[0].getRank() == cards[1].getRank() && 
               cards[1].getRank() == cards[2].getRank()) {
        // 三张
        return new Triple(cards, level);
    }
    
    // 如果没有匹配的牌型，返回nullptr
    return nullptr;
}

bool CardCombination::operator>(const CardCombination& other) const {
    // 如果当前是炸弹，而对方不是，则炸弹更大
    if (dynamic_cast<const Bomb*>(this) && !dynamic_cast<const Bomb*>(&other)) {
        return true;
    }
    
    // 如果对方是炸弹，而当前不是，则炸弹更大
    if (!dynamic_cast<const Bomb*>(this) && dynamic_cast<const Bomb*>(&other)) {
        return false;
    }
    
    // 如果都是炸弹，比较炸弹大小（在Bomb类中实现）
    if (dynamic_cast<const Bomb*>(this) && dynamic_cast<const Bomb*>(&other)) {
        // 因为已经确定了两个都是Bomb类型，所以这里可以安全地转换
        const Bomb* thisBomb = dynamic_cast<const Bomb*>(this);
        const Bomb* otherBomb = dynamic_cast<const Bomb*>(&other);
        return *thisBomb > *otherBomb;
    }
    
    // 按照规则：不同牌型之间不能相互压牌
    // 如果不是相同的牌型，则无法比较（除了炸弹）
    if (typeid(*this) != typeid(other)) {
        return false;
    }
    
    // 牌型相同，但牌数不同，通常也无法比较
    if (cards.size() != other.cards.size()) {
        return false;
    }
    
    // 特殊处理：确保2不能打过其他牌
    if (cards[0].getRank() == TWO && other.cards[0].getRank() != TWO) {
        return false;
    }
    
    // 相同牌型，比较牌点大小
    // 在掼蛋中，牌点大小顺序：大王、小王、级牌、A、K、Q、J、10、9、8、7、6、5、4、3、2
    
    // 获取关键牌点（通常是最大点数的牌）
    Rank thisRank = this->cards[0].getRank();
    Rank otherRank = other.cards[0].getRank();
    
    // 如果有大小王，优先处理
    if (this->cards[0].isJoker() || other.cards[0].isJoker()) {
        if (this->cards[0].isJoker() && other.cards[0].isJoker()) {
            return thisRank > otherRank; // 大王比小王大
        }
        return this->cards[0].isJoker(); // 王牌比非王牌大
    }
    
    // 特殊处理三带对的情况
    if (cards.size() == 5) {
        // 检查是否为三带对
        std::map<Rank, int> thisRankCount, otherRankCount;
        
        for (const auto& card : cards) {
            thisRankCount[card.getRank()]++;
        }
        
        for (const auto& card : other.cards) {
            otherRankCount[card.getRank()]++;
        }
        
        // 找出三张部分的牌点
        for (const auto& pair : thisRankCount) {
            if (pair.second == 3) {
                thisRank = pair.first;
                break;
            }
        }
        
        for (const auto& pair : otherRankCount) {
            if (pair.second == 3) {
                otherRank = pair.first;
                break;
            }
        }
    }
    
    // 正常比较牌点大小
    return thisRank > otherRank;
}

bool CardCombination::isValid() const {
    return !cards.empty();
}
CardCombination::CombinationType CardCombination::getType() const {
    if (dynamic_cast<const Bomb*>(this))          return BOMB;
    if (dynamic_cast<const Straight*>(this))      return STRAIGHT;
    if (dynamic_cast<const Pair*>(this))          return PAIR;
    if (dynamic_cast<const Triple*>(this))        return TRIPLE;
    if (dynamic_cast<const Single*>(this))        return SINGLE;
    // 若有 Plane 和 ConsecutivePair 类，可按类型识别
    return SINGLE;
}

// 返回牌张数
size_t CardCombination::size() const {
    return cards.size();
}

// 返回此组合中的“关键”点数（用于大小比较）
Rank CardCombination::getTopRank() const {
    // 三带对需要取三张部分点数
    if (cards.size() == 5 && !dynamic_cast<const Bomb*>(this)) {
        std::map<Rank,int> cnt;
        for (auto& c : cards) cnt[c.getRank()]++;
        for (auto& kv : cnt) {
            if (kv.second == 3) return kv.first;
        }
    }
    // 其他类型：最后一张即为最大点数
    return cards.back().getRank();
}

// 是否为炸弹
bool CardCombination::isBomb() const {
    return getType() == BOMB;
}
