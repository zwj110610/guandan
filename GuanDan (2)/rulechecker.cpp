#include "rulechecker.h"
#include <algorithm>
#include <map>

RuleChecker::RuleChecker(int level) : currentLevel(static_cast<Rank>(level)) {}
bool RuleChecker::isValidTripleWithPair(const std::vector<Card>& cards) const {
    if (cards.size() != 5) return false;

    std::map<Rank,int> cnt;
    for (const auto& c : cards) {
        cnt[c.getRank()]++;
    }
    bool hasThree = false, hasPair = false;
    for (auto& kv : cnt) {
        if (kv.second == 3) hasThree = true;
        else if (kv.second == 2) hasPair = true;
    }
    return hasThree && hasPair;
}
bool RuleChecker::validateCombination(const std::vector<Card>& cards) const {
    // 生成所有癞子替换组合
    auto allCombs = generateWildCardCombinations(cards);
    for (const auto& comb : allCombs) {
        // 依次判断所有牌型
        if (isValidSingle(comb) || isValidPair(comb) || isValidTriple(comb) ||
            isValidBomb(comb) || isValidStraight(comb) || isValidConsecutivePair(comb)||isValidTripleWithPair(comb) ) {
            return true;
        }
        // 可在此加钢板、连对等其他牌型判断
    }
    return false;
}
RuleChecker::CombinationType RuleChecker::detectType(const std::vector<Card>& cards) const {
    if (isValidBomb(cards))            return BOMB;
    if (isValidTripleWithPair(cards))  return TRIPLE_WITH_PAIR;
    if (isValidTriple(cards))          return TRIPLE;
    if (isValidPair(cards))            return PAIR;
    if (isValidSingle(cards))          return SINGLE;
    if (isValidStraight(cards))        return STRAIGHT;
    if (isValidConsecutivePair(cards)) return CONSECUTIVE_PAIR;
    return SINGLE;
}
bool RuleChecker::canBeat(
    const std::vector<Card>& last,
    const std::vector<Card>& current) const
{
    // 1. 新一轮或过牌 → 总能出
    bool isPass = (last.size() == 1
                   && last[0].getSuit() == 0
                   && last[0].getRank() == 0);
    if (last.empty() || isPass) {
        return true;
    }

    // 2. 构造上家组合
    CardCombination* lastComb = CardCombination::createCombination(last, currentLevel);
    if (!lastComb) return false;
    size_t lastSize     = lastComb->size();
    Rank   lastRank     = lastComb->getTopRank();
    bool   lastIsLevel  = (lastRank == currentLevel);
    bool   lastIsJoker  = (lastRank == BIG_JOKER || lastRank == LITTLE_JOKER);
    auto   lastType     = lastComb->getType();

    // 3. 生成所有癞子替换组合
    auto currCombs = generateWildCardCombinations(current);
    if (currCombs.empty()) {
        delete lastComb;
        return false;
    }

    // 4. 遍历所有当前可能组合
    for (auto& comb : currCombs) {
        CardCombination* currComb = CardCombination::createCombination(comb, currentLevel);
        if (!currComb) continue;
        bool can = false;

        size_t currSize    = currComb->size();
        Rank   currRank    = currComb->getTopRank();
        bool   currIsLevel = (currRank == currentLevel);
        bool   currIsJoker = (currRank == BIG_JOKER || currRank == LITTLE_JOKER);
        auto   currType    = currComb->getType();

        // —— 同牌型 & 同张数 ——
        if (currType == lastType && currSize == lastSize) {
            // 点数相同 → 绝不压
            if (currRank == lastRank) {
                can = false;
            }
            else {
                // 1) Joker 压一切非 Joker
                if (currIsJoker && !lastIsJoker) {
                    can = true;
                }
                else if (!currIsJoker && lastIsJoker) {
                    can = false;
                }
                // 2) Level 牌压非 Level（且都不是 Joker）
                else if (currIsLevel && !lastIsLevel) {
                    can = true;
                }
                else if (!currIsLevel && lastIsLevel) {
                    can = false;
                }
                // 3) 同为 Joker、或同为 Level、或同都不是 → 按点数比较
                else {
                    can = (currRank > lastRank);
                }
            }
        }
        // —— 异牌型 —— 只有炸弹能压
        else if (currComb->isBomb()) {
            // 异牌型，只要是炸弹都能压
            can = true;
        }

        delete currComb;
        if (can) {
            delete lastComb;
            return true;
        }
    }

    delete lastComb;
    return false;
}



void RuleChecker::setCurrentLevel(Rank newLevel) {
    currentLevel = newLevel;
}

// 公共方法实现
bool RuleChecker::isBomb(const std::vector<Card>& cards) const {
    return isValidBomb(cards);
}

bool RuleChecker::isStraight(const std::vector<Card>& cards) const {
    return isValidStraight(cards);
}

bool RuleChecker::isConsecutivePairs(const std::vector<Card>& cards) const {
    return isValidConsecutivePair(cards);
}

bool RuleChecker::isValidSingle(const std::vector<Card>& cards) const {
    return cards.size() == 1;
}

bool RuleChecker::isValidPair(const std::vector<Card>& cards) const {
    if (cards.size() != 2) return false;
    return cards[0].getRank() == cards[1].getRank();
}

bool RuleChecker::isValidTriple(const std::vector<Card>& cards) const {
    if (cards.size() != 3) return false;
    return cards[0].getRank() == cards[1].getRank() && cards[1].getRank() == cards[2].getRank();
}

bool RuleChecker::isValidBomb(const std::vector<Card>& cards) const {
    // 检查是否为王炸（两张大王和两张小王）
    if (cards.size() == 4) {
        bool hasAllJokers = true;
        for (const auto& card : cards) {
            if (card.getRank() != BIG_JOKER && card.getRank() != LITTLE_JOKER) {
                hasAllJokers = false;
                break;
            }
        }
        if (hasAllJokers) {
            // 检查是否有两张大王和两张小王
            int bigJokerCount = 0;
            int smallJokerCount = 0;
            for (const auto& card : cards) {
                if (card.getRank() == BIG_JOKER) bigJokerCount++;
                if (card.getRank() == LITTLE_JOKER) smallJokerCount++;
            }
            if (bigJokerCount == 2 && smallJokerCount == 2) {
                return true; // 天王炸
            }
        }
    }

    // 检查是否为普通炸弹（四炸、五炸、六炸、七炸、八炸）
    if (cards.size() >= 4 && cards.size() <= 8) {
        // 检查是否所有牌的点数相同
        Rank firstRank = cards[0].getRank();
        for (size_t i = 1; i < cards.size(); ++i) {
            if (cards[i].getRank() != firstRank) {
                return false;
            }
        }
        return true;
    }

    return false;
}

bool RuleChecker::isValidStraight(const std::vector<Card>& cards) const {
    if (cards.size() < 5) return false;
    std::vector<int> ranks;
    for (const Card& c : cards) ranks.push_back(static_cast<int>(c.getRank()));
    std::sort(ranks.begin(), ranks.end());
    for (size_t i = 1; i < ranks.size(); ++i) {
        if (ranks[i] != ranks[i-1] + 1) return false;
    }
    return true;
}

bool RuleChecker::isValidConsecutivePair(const std::vector<Card>& cards) const {
    // 连对必须是6张牌（3对）
    if (cards.size() != 6) return false;

    // 检查是否为三对
    if (cards[0].getRank() != cards[1].getRank() ||
        cards[2].getRank() != cards[3].getRank() ||
        cards[4].getRank() != cards[5].getRank()) {
        return false;
    }

    // 检查连续性: 与斗地主不同，2可以出现在连对中，如AA2233和223344
    // 提取各对的点数
    int rank1 = static_cast<int>(cards[0].getRank());
    int rank2 = static_cast<int>(cards[2].getRank());
    int rank3 = static_cast<int>(cards[4].getRank());

    // 检查是否连续
    return (rank2 == rank1 + 1 && rank3 == rank2 + 1);
}

// 递归生成所有癞子替换组合
void generateWildCardCombinationsRecursive(
    const std::vector<Card>& cards, size_t pos,
    Rank currentLevel,
    std::vector<Card>& current,
    std::vector<std::vector<Card>>& result)
{
    if (pos == cards.size()) {
        result.push_back(current);
        return;
    }
    const Card &c = cards[pos];

    // 只有【红桃】的【级牌】才是癞子
    if (c.getSuit() == Suit::HEART && c.getRank() == currentLevel) {
        // —— 先保留自身（当它不被替换时） ——
        current.push_back(c);
        generateWildCardCombinationsRecursive(cards, pos + 1, currentLevel, current, result);
        current.pop_back();

        // —— 再把它替换成所有其它非级牌点数 ——
        for (int s = Suit::SPADE; s <= Suit::CLUB; ++s) {
            for (int r = TWO; r <= ACE; ++r) {
                if (static_cast<Rank>(r) == currentLevel) continue;
                current.push_back(Card(static_cast<Suit>(s), static_cast<Rank>(r)));
                generateWildCardCombinationsRecursive(cards, pos + 1, currentLevel, current, result);
                current.pop_back();
            }
        }
    } else {
        // 普通牌，直接带入
        current.push_back(c);
        generateWildCardCombinationsRecursive(cards, pos + 1, currentLevel, current, result);
        current.pop_back();
    }
}

std::vector<std::vector<Card>> RuleChecker::generateWildCardCombinations(
    const std::vector<Card>& cards) const {
    std::vector<std::vector<Card>> result;
    std::vector<Card> current;
    generateWildCardCombinationsRecursive(cards, 0, currentLevel, current, result);
    return result;
}
