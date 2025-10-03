#include "deck.h"
#include <algorithm>
#include <random>
#include <chrono>

Deck::Deck(Rank initialLevel) : currentLevel(initialLevel) {
    initializeDeck();
    markLevelCardsAsWild();
}

void Deck::initializeDeck() {
    cards.clear();
    // 创建两副牌
    for (int i = 0; i < 2; ++i) {
        // 创建普通牌（2-A）
        for (int s = Suit::HEART; s <= Suit::CLUB; ++s) {
            for (int r = Rank::TWO; r <= Rank::ACE; ++r) {
                cards.emplace_back(static_cast<Suit>(s), static_cast<Rank>(r));
            }
        }
        // 创建大小王
        cards.emplace_back(Suit::JOKER, Rank::LITTLE_JOKER);
        cards.emplace_back(Suit::JOKER, Rank::BIG_JOKER);
    }
}

void Deck::markLevelCardsAsWild() {
    // 将所有红桃级牌标记为癞子
    for (Card& card : cards) {
        if (card.getSuit() == Suit::HEART && card.getRank() == currentLevel) {
            card.setAsWild();
        }
    }
}

void Deck::shuffle() {
    // 使用随机数引擎进行洗牌
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
}

std::vector<Card> Deck::deal(int num) {
    std::vector<Card> dealtCards;
    // 确保不会发出超过剩余牌数的牌
    num = std::min(num, static_cast<int>(cards.size()));
    
    // 从牌堆顶部发牌
    for (int i = 0; i < num; ++i) {
        dealtCards.push_back(cards.back());
        cards.pop_back();
    }
    
    return dealtCards;
}

void Deck::updateLevel(Rank newLevel) {
    currentLevel = newLevel;
    // 重新标记癞子
    markLevelCardsAsWild();
}