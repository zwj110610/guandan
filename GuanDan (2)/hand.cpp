#include "hand.h"
#include "rulechecker.h"
#include <algorithm>
#include <map>
#include<QDebug>
void Hand::addCard(const Card& card) {
    cards.push_back(card);
    sortCards();
}

void Hand::removeCards(const std::vector<Card>& cardsToRemove) {
    for (const Card& card : cardsToRemove) {
        auto it = std::find_if(cards.begin(), cards.end(),
            [&card](const Card& c) { return c == card; });
        if (it != cards.end()) {
            cards.erase(it);
        }
    }
    sortCards();
}

std::vector<Card> Hand::getAllCards() const {
    return cards;
}

bool Hand::containsWildCard() const {
    return std::any_of(cards.begin(), cards.end(),
        [](const Card& card) { return card.isWild(); });
}

std::vector<std::vector<Card>> Hand::findValidCombinations(Rank level) const {
    qDebug()<<"findValidCombinations开始";
    std::vector<std::vector<Card>> validCombinations;
    RuleChecker checker(level);
    
    // 尝试单牌
    if(cards.size()>=1){
        for (const Card& card : cards) {
            std::vector<Card> single = {card};
            validCombinations.push_back(single);
        }
    }
    
    // 尝试对子
    if(cards.size()>=2){
        for (size_t i = 0; i < cards.size(); ++i) {
            for (size_t j = i + 1; j < cards.size(); ++j) {
                if (cards[i].getRank() == cards[j].getRank()) {
                    std::vector<Card> pair = {cards[i], cards[j]};
                    validCombinations.push_back(pair);
                }
            }
        }
    }
    
    // 尝试三张
    if(cards.size()>=3){
        for (size_t i = 0; i < cards.size(); ++i) {
            for (size_t j = i + 1; j < cards.size(); ++j) {
                for (size_t k = j + 1; k < cards.size(); ++k) {
                    if (cards[i].getRank() == cards[j].getRank() &&
                        cards[j].getRank() == cards[k].getRank()) {
                        std::vector<Card> triple = {cards[i], cards[j], cards[k]};
                        validCombinations.push_back(triple);
                    }
                }
            }
        }
    }
    
    // 尝试炸弹（四张相同点数的牌）
    if(cards.size()>=4){
        std::map<Rank, std::vector<Card>> rankGroups;
        for (const Card& card : cards) {
            rankGroups[card.getRank()].push_back(card);
        }

        for (const auto& [rank, cardsOfRank] : rankGroups) {
            if (cardsOfRank.size() >= 4) {
                std::vector<Card> bomb(cardsOfRank.begin(), cardsOfRank.begin() + 4);
                validCombinations.push_back(bomb);
            }
        }
    }
    
    // 尝试顺子（五张连续的单牌）
    if(cards.size()>=5){
        for (size_t i = 0; i < cards.size() - 4; ++i) {
            std::vector<Card> straight;
            for (size_t j = 0; j < 5; ++j) {
                straight.push_back(cards[i + j]);
            }
            if (checker.validateCombination(straight)) {
                validCombinations.push_back(straight);
            }
        }
    }
    
    // 尝试连对（三个连续的对子）
    if(cards.size()>=6){
        for (size_t i = 0; i < cards.size() - 5; ++i) {
            std::vector<Card> consecutivePairs;
            for (size_t j = 0; j < 6; j += 2) {
                if (i + j + 1 < cards.size() && cards[i + j].getRank() == cards[i + j + 1].getRank()) {
                    consecutivePairs.push_back(cards[i + j]);
                    consecutivePairs.push_back(cards[i + j + 1]);
                }
            }
            if (consecutivePairs.size() == 6 && checker.validateCombination(consecutivePairs)) {
                validCombinations.push_back(consecutivePairs);
            }
        }

    }
    // 尝试钢板（连续的两组三张牌）
    if(cards.size()>=6){
        for (size_t i = 0; i < cards.size() - 5; ++i) {
            std::vector<Card> steelPlate;
            for (size_t j = 0; j < 6; j += 3) {
                if (i + j + 2 < cards.size() &&
                    cards[i + j].getRank() == cards[i + j + 1].getRank() &&
                    cards[i + j + 1].getRank() == cards[i + j + 2].getRank()) {
                    steelPlate.push_back(cards[i + j]);
                    steelPlate.push_back(cards[i + j + 1]);
                    steelPlate.push_back(cards[i + j + 2]);
                }
            }
            if (steelPlate.size() == 6 && checker.validateCombination(steelPlate)) {
                validCombinations.push_back(steelPlate);
            }
        }
    }

    // // 如果没有任何有效组合，至少返回单牌
    // if (validCombinations.empty() && !cards.empty()) {
    //     for (const Card& card : cards) {
    //         validCombinations.push_back({card});
    //     }
    // }
    qDebug()<<"findValidCombinations结束";
    return validCombinations;
}

bool Hand::containsCard(const Card& card) const {
    return std::find(cards.begin(), cards.end(), card) != cards.end();
}

void Hand::sortCards() {
    // 按照Card类定义的operator<进行排序
    std::sort(cards.begin(), cards.end());
}
