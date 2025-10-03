#ifndef PLAYER_H
#define PLAYER_H

#include "hand.h"
#include "card.h"
#include <vector>

class Player {
public:
    bool isEmpty() const { return hand.isEmpty(); }  // 增加isEmpty方法
    Player(bool human, Rank level);
    virtual ~Player() = default;
    
    // 纯虚函数，需要子类实现
    virtual std::vector<Card> playCards(const std::vector<Card>& lastPlayed) = 0;
    virtual int getCurrentLevel() const = 0;
    
    void receiveCard(const Card& card);  // 得到牌
    void setCurrentLevel(Rank newLevel);  // 更新级牌
    Hand& getHand();  // 获取手牌
    bool getIsHuman(){
        return isHuman;
    }
protected:
    Hand hand;              // 手牌
    bool isHuman;           // 是否为人类玩家
    Rank currentLevel;      // 当前级牌
};

#endif // PLAYER_H
