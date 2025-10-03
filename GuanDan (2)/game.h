#ifndef GAME_H
#define GAME_H

#include <vector>
#include "player.h"
#include "deck.h"
#include "rulechecker.h"

class Game {
public:
    Game();
    ~Game();
    
    void startGame();           // 初始化游戏，发牌并确定头家
    void nextTurn();            // 处理回合逻辑
    void upgradeLevel(int levels); // 根据排名升级
    Rank getCurrentLevel() const;  // 获取当前级牌
    bool isGameOver() const;
    //获取玩家列表
    std::vector<Player*>& getPlayers() { return players; }
    const std::vector<Player*>& getPlayers() const { return players; }

    //获取规则检查器和上一轮出牌
    const RuleChecker& getRuleChecker() const { return ruleChecker; }
    const std::vector<Card>& getLastPlayed() const { return lastPlayed; }

    //设置上一轮出牌
    void setLastPlayed(const std::vector<Card>& cards) { lastPlayed = cards; }

    // 添加玩家完成顺序相关方法
    void playerFinished(int playerIndex);     // 记录玩家完成游戏
    void handleGameEnd();                     // 处理游戏结束逻辑
    std::vector<int> getFinishOrder() const { return finishOrder; } // 获取完成顺序
    
    // 添加进贡和吃贡相关方法
    void handleTribute();                     // 处理进贡逻辑
    bool needsTribute() const;                // 是否需要进贡
    std::pair<int, int> getTributePair() const; // 获取进贡对(贡牌者,吃贡者)
    bool canResistTribute() const;            // 检查是否满足抗贡条件
    std::vector<std::pair<int, int>> getAllTributePairs() const; // 获取所有进贡对
    Card getHighestNonLevelCard(int playerIndex) const; // 获取玩家最大的非级牌
    
    // 团队模式相关方法
    int getTeam(int playerIndex) const;       // 获取玩家所在的队伍编号（0或1）
    bool isTeamWin() const;                   // 检查是否有队伍胜利
    std::vector<int> getWinningTeam() const;  // 获取胜利队伍的玩家索引
    void determineRemainingRanks();           // 确定剩余玩家的排名
    
    // 获取当前轮次
    int getRoundNumber() const { return roundNumber; }
    // 开始新一轮游戏
    void startNewRound();

private:
    std::vector<Player*> players;    // 四名玩家
    Deck deck;                       // 牌堆
    Rank currentLevel;               // 当前级牌（初始为2）
    int currentTurn;                 // 当前出牌玩家索引
    RuleChecker ruleChecker;         // 规则检查器
    std::vector<Card> lastPlayed;    // 上一轮出的牌
    
    // 添加记录玩家完成顺序的数组
    std::vector<int> finishOrder;        // 记录玩家完成顺序
    bool gameEnded;                      // 游戏是否已结束
    
    // 团队模式相关变量
    std::vector<int> teams;             // 玩家所属队伍
    
    // 轮次跟踪
    int roundNumber;                    // 当前轮次，从1开始
    
    void initializePlayers();        // 初始化玩家
    void dealInitialCards();         // 发初始牌
    int findStartingPlayer() const;  // 找到开局时应该先出牌的玩家
    void cleanupGame();              // 清理游戏资源
};

#endif // GAME_H
