#include "game.h"
#include "humanplayer.h"
#include "aiplayer.h"
#include "card.h"
#include <cstddef>
#include <algorithm>  // For std::find, std::all_of, std::any_of
#include <QtGlobal>   // For Q_UNUSED

Game::Game()
    : deck(Rank::TWO),  // 初始级牌为2
      currentLevel(Rank::TWO),
      currentTurn(0),
      ruleChecker(Rank::TWO),
      gameEnded(false),
      roundNumber(1) {  // 初始化为第一轮
    initializePlayers();
}

Game::~Game() {
    cleanupGame();
}

void Game::initializePlayers() {
    // 创建一个人类玩家和三个AI玩家
    players.push_back(new HumanPlayer(currentLevel));
    for (int i = 0; i < 3; ++i) {
        players.push_back(new AIPlayer(currentLevel));
    }
    
    // 初始化队伍分配：玩家0和玩家2为一队，玩家1和玩家3为一队
    teams.resize(4);
    teams[0] = 0; // 玩家0属于队伍0
    teams[1] = 1; // 玩家1属于队伍1
    teams[2] = 0; // 玩家2属于队伍0
    teams[3] = 1; // 玩家3属于队伍1
}

void Game::startGame() {
    deck.shuffle();
    dealInitialCards();
    currentTurn = findStartingPlayer();
    lastPlayed.clear();
}

// void Game::nextTurn() {
//     std::vector<Card> played = players[currentTurn]->playCards(lastPlayed);
//     if (!played.empty() && ruleChecker.validateCombination(played) &&
//         (lastPlayed.empty() || ruleChecker.canBeat(lastPlayed, played))) {
//         lastPlayed = played;
//     }
//     currentTurn = (currentTurn + 1) % players.size();
// }

void Game::dealInitialCards() {
    deck.shuffle();  // 洗牌
    
    // 每个玩家发27张牌
    for (int i = 0; i < 27; ++i) {
        for (auto player : players) {
            std::vector<Card> cards = deck.deal(1);
            if (!cards.empty()) {
                player->receiveCard(cards[0]);
            }
        }
    }
}

int Game::findStartingPlayer() const {
    // 找到持有红桃2的玩家
    for (std::size_t i = 0; i < players.size(); ++i) {
        const Hand& hand = players[i]->getHand();
        if (hand.containsCard(Card(Suit::HEART, Rank::TWO))) {
            return static_cast<int>(i);
        }
    }
    return 0;  // 默认从第一个玩家开始
}

void Game::nextTurn() {
    // 获取当前玩家的出牌
    std::vector<Card> played = players[currentTurn]->playCards(lastPlayed);
    
    // 如果玩家选择出牌（而不是过）
    if (!played.empty()) {
        // 验证出牌是否合法
        if (ruleChecker.validateCombination(played) &&
            (lastPlayed.empty() || ruleChecker.canBeat(lastPlayed, played))) {
            lastPlayed = played;
        }
    }
    
    // 移动到下一个玩家
    currentTurn = (currentTurn + 1) % 4;
}
extern Rank currentLevel_G;
void Game::upgradeLevel(int levels) {
    // 根据排名升级
    for (int i = 0; i < levels; ++i) {
        // 如果当前级牌是A，则不再升级
        if (currentLevel == Rank::ACE) {
            break;
        }
        // 升级到下一个级牌
        currentLevel = static_cast<Rank>(static_cast<int>(currentLevel) + 1);
        // 如果升级到大小王，则跳过
        if (currentLevel == Rank::LITTLE_JOKER) {
            break;
        }
    }
    
    // 更新所有相关组件的级牌
    deck.updateLevel(currentLevel);
    ruleChecker.setCurrentLevel(currentLevel);
    for (auto player : players) {
        player->setCurrentLevel(currentLevel);
    }
    currentLevel_G = currentLevel;
}

Rank Game::getCurrentLevel() const {
    return currentLevel;
}

void Game::cleanupGame() {
    // 清理玩家对象
    for (auto player : players) {
        delete player;
    }
    players.clear();
}

bool Game::isGameOver() const {
    // 检查是否存在同一队伍的两名玩家都已完成
    int team0FinishedCount = 0;
    int team1FinishedCount = 0;
    
    for (int playerIndex : finishOrder) {
        int team = getTeam(playerIndex);
        if (team == 0) team0FinishedCount++;
        else if (team == 1) team1FinishedCount++;
    }
    
    // 如果任一队伍有两名队员完成，游戏结束
    if (team0FinishedCount >= 2 || team1FinishedCount >= 2) {
        return true;
    }
    
    // 检查是否有队伍的两名玩家获得头游和二游
    if (isTeamWin()) {
        return true;
    }
    
    // 如果所有玩家都完成，游戏结束
    if (finishOrder.size() >= 4) {
        return true;
    }
    
    return gameEnded;
}

void Game::playerFinished(int playerIndex) {
    // 如果该玩家已经在完成列表中，则不重复添加
    if (std::find(finishOrder.begin(), finishOrder.end(), playerIndex) != finishOrder.end()) {
        return;
    }
    
    // 添加到完成列表
    finishOrder.push_back(playerIndex);
    
    // 检查是否同一队伍的两名玩家都已完成
    int playerTeam = getTeam(playerIndex);
    int teamFinishedCount = 0;
    
    for (int idx : finishOrder) {
        if (getTeam(idx) == playerTeam) {
            teamFinishedCount++;
        }
    }
    
    // 如果该队伍已有两名玩家完成，确定剩余玩家的排名并结束游戏
    if (teamFinishedCount >= 2) {
        determineRemainingRanks();
        gameEnded = true;
        handleGameEnd();
        return;
    }
    
    // 如果已经有三个玩家完成，那么第四个玩家也自动完成
    if (finishOrder.size() == 3) {
        // 找出未完成的玩家
        for (int i = 0; i < 4; ++i) {
            if (std::find(finishOrder.begin(), finishOrder.end(), i) == finishOrder.end()) {
                finishOrder.push_back(i);
                break;
            }
        }
        // 处理游戏结束逻辑
        gameEnded = true;
        handleGameEnd();
    }
}

void Game::handleGameEnd() {
    if (finishOrder.size() < 2) {
        return; // 至少需要两名玩家完成才能计算升级
    }
    
    // 获取头游和二游的队伍
    int firstTeam = getTeam(finishOrder[0]);
    int secondTeam = -1;
    if (finishOrder.size() >= 2) {
        secondTeam = getTeam(finishOrder[1]);
    }
    
    // 获取三游和末游的队伍
    int thirdTeam = -1;
    int fourthTeam = -1;
    if (finishOrder.size() >= 3) {
        thirdTeam = getTeam(finishOrder[2]);
    }
    if (finishOrder.size() >= 4) {
        fourthTeam = getTeam(finishOrder[3]);
    }
    
    // 应用升级规则
    int upgradeAmount = 0;
    
    // 规则1: 一方阵营的两人分别是头游和二游(双下)，升3级
    if (firstTeam == secondTeam) {
        upgradeAmount = 3;
    }
    // 规则2: 一方阵营的两人分别是头游和三游，升2级
    else if (firstTeam == thirdTeam) {
        upgradeAmount = 2;
    }
    // 规则3: 一方阵营的两人分别是头游和末游，升1级
    else if (firstTeam == fourthTeam) {
        upgradeAmount = 1;
    }
    
    // 执行升级 (只有赢家升级，输家级牌不变)
    if (upgradeAmount > 0) {
        upgradeLevel(upgradeAmount);
    }
    
    // 处理进贡
    handleTribute();
}

void Game::handleTribute() {
    // 如果不需要进贡，直接返回
    if (!needsTribute()) {
        return;
    }
    
    // 获取进贡对：最后完成者向第一完成者进贡
    auto tributePair = getTributePair();
    // 变量在UI层使用，这里标记为未使用避免警告
    Q_UNUSED(tributePair);
    
    // 这里只返回进贡对，具体的进贡和吃贡操作需要在UI层实现
    // 可以通过调用getTributePair()获取进贡对，然后在UI上显示进贡界面
}

bool Game::needsTribute() const {
    // 只有在游戏结束时才考虑进贡
    if (!gameEnded || finishOrder.size() < 2) {
        return false;
    }
    
    // 如果是第一局，不进行进贡
    if (roundNumber <= 1) {
        return false;
    }
    
    // 检查是否满足抗贡条件
    if (canResistTribute()) {
        return false;
    }
    
    // 获取头游和末游玩家
    int firstPlayer = finishOrder.front();  // 头游
    int lastPlayer = finishOrder.back();    // 末游
    
    // 检查头游玩家是否有牌可以接收贡牌
    const std::vector<Card>& firstPlayerCards = players[firstPlayer]->getHand().getAllCards();
    if (firstPlayerCards.empty()) {
        return false;
    }
    
    // 检查末游玩家是否有牌可以进贡
    const std::vector<Card>& lastPlayerCards = players[lastPlayer]->getHand().getAllCards();
    if (lastPlayerCards.empty()) {
        return false;
    }
    
    // 检查是否为双下情况
    bool isDoubleDown = false;
    int thirdPlayer = -1;
    
    if (finishOrder.size() >= 3) {
        thirdPlayer = finishOrder[finishOrder.size() - 2]; // 倒数第二名（三游）
        isDoubleDown = (getTeam(lastPlayer) == getTeam(thirdPlayer));
        
        // 如果是双下情况，还需要检查三游玩家是否有牌可以进贡
        if (isDoubleDown) {
            const std::vector<Card>& thirdPlayerCards = players[thirdPlayer]->getHand().getAllCards();
            if (thirdPlayerCards.empty()) {
                return false;
            }
            
            // 检查二游玩家是否有牌可以接收贡牌
            if (finishOrder.size() >= 2) {
                int secondPlayer = finishOrder[1];
                const std::vector<Card>& secondPlayerCards = players[secondPlayer]->getHand().getAllCards();
                if (secondPlayerCards.empty()) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

// 新增：检查是否满足抗贡条件
bool Game::canResistTribute() const {
    // 获取末游玩家
    int lastPlayer = finishOrder.back();
    
    // 检查是否为双下的情况
    bool isDoubleDown = false;
    if (finishOrder.size() >= 3) {
        int thirdPlayer = finishOrder[finishOrder.size() - 2]; // 倒数第二名（三游）
        isDoubleDown = (getTeam(lastPlayer) == getTeam(thirdPlayer));
    }
    
    // 检查大王数量
    int bigJokerCount = 0;
    
    if (isDoubleDown) {
        // 双下情况：检查三游和末游两个玩家一共有多少大王
        int thirdPlayer = finishOrder[finishOrder.size() - 2];
        
        // 检查三游玩家的大王数量
        const std::vector<Card>& thirdPlayerCards = players[thirdPlayer]->getHand().getAllCards();
        for (const Card& card : thirdPlayerCards) {
            if (card.getRank() == BIG_JOKER) {
                bigJokerCount++;
            }
        }
        
        // 检查末游玩家的大王数量
        const std::vector<Card>& lastPlayerCards = players[lastPlayer]->getHand().getAllCards();
        for (const Card& card : lastPlayerCards) {
            if (card.getRank() == BIG_JOKER) {
                bigJokerCount++;
            }
        }
        
        // 双下情况下，需要两个大王才能抗贡
        return bigJokerCount >= 2;
    } else {
        // 非双下情况：只检查末游玩家的大王数量
        const std::vector<Card>& lastPlayerCards = players[lastPlayer]->getHand().getAllCards();
        for (const Card& card : lastPlayerCards) {
            if (card.getRank() == BIG_JOKER) {
                bigJokerCount++;
            }
        }
        
        // 非双下情况下，末游玩家自己需要两个大王才能抗贡
        return bigJokerCount >= 2;
    }
}

std::pair<int, int> Game::getTributePair() const {
    if (finishOrder.size() < 2) {
        return {-1, -1}; // 无效的进贡对
    }
    
    // 检查是否为双下的情况
    bool isDoubleDown = false;
    int thirdPlayer = -1;
    
    if (finishOrder.size() >= 3) {
        thirdPlayer = finishOrder[finishOrder.size() - 2]; // 倒数第二名（三游）
        isDoubleDown = (getTeam(finishOrder.back()) == getTeam(thirdPlayer));
    }
    
    if (isDoubleDown) {
        // 双下情况：两个输家都要进贡
        // 这里返回末游玩家和头游玩家，三游玩家进贡需要另外处理
        return {finishOrder.back(), finishOrder.front()};
    } else {
        // 非双下情况：末游向头游进贡
        return {finishOrder.back(), finishOrder.front()};
    }
}

// 新增：获取所有需要进贡的玩家对
std::vector<std::pair<int, int>> Game::getAllTributePairs() const {
    std::vector<std::pair<int, int>> tributePairs;
    
    if (finishOrder.size() < 2 || roundNumber <= 1 || canResistTribute()) {
        return tributePairs; // 无效的进贡对或满足抗贡条件
    }
    
    // 检查是否为双下的情况
    bool isDoubleDown = false;
    int thirdPlayer = -1;
    
    if (finishOrder.size() >= 3) {
        thirdPlayer = finishOrder[finishOrder.size() - 2]; // 倒数第二名（三游）
        isDoubleDown = (getTeam(finishOrder.back()) == getTeam(thirdPlayer));
    }
    
    if (isDoubleDown && thirdPlayer != -1) {
        // 双下情况：两个输家都要进贡
        // 获取第二名玩家
        int secondPlayer = finishOrder[1];
        
        // 末游玩家进贡给头游玩家
        tributePairs.push_back({finishOrder.back(), finishOrder.front()});
        
        // 三游玩家进贡给二游玩家
        tributePairs.push_back({thirdPlayer, secondPlayer});
    } else {
        // 非双下情况：末游向头游进贡
        tributePairs.push_back({finishOrder.back(), finishOrder.front()});
    }
    
    return tributePairs;
}

// 新增：获取玩家最大的非级牌
Card Game::getHighestNonLevelCard(int playerIndex) const {
    if (playerIndex < 0 || playerIndex >= static_cast<int>(players.size())) {
        return Card(); // 返回默认牌（UNKNOWN）
    }
    
    const std::vector<Card>& playerCards = players[playerIndex]->getHand().getAllCards();
    if (playerCards.empty()) {
        return Card(); // 返回默认牌（UNKNOWN）
    }
    
    // 从大到小遍历玩家手牌，找到最大的非级牌且非红桃级牌
    for (auto it = playerCards.rbegin(); it != playerCards.rend(); ++it) {
        if (it->getRank() != currentLevel || (it->getRank() == currentLevel && it->getSuit() != HEART)) {
            return *it;
        }
    }
    
    // 如果没有找到符合条件的牌，返回默认牌
    return Card();
}

// 获取玩家所在的队伍编号
int Game::getTeam(int playerIndex) const {
    if (playerIndex >= 0 && playerIndex < static_cast<int>(teams.size())) {
        return teams[playerIndex];
    }
    return -1; // 无效的玩家索引
}

// 检查是否有队伍胜利
bool Game::isTeamWin() const {
    if (finishOrder.size() < 2) {
        return false; // 至少需要两名玩家完成才能判断队伍胜利
    }
    
    // 检查前两名完成的玩家是否来自同一队伍
    int firstTeam = getTeam(finishOrder[0]);
    int secondTeam = getTeam(finishOrder[1]);
    
    return firstTeam == secondTeam;
}

// 获取胜利队伍的玩家索引
std::vector<int> Game::getWinningTeam() const {
    std::vector<int> winningTeam;
    
    if (finishOrder.empty()) {
        return winningTeam; // 还没有玩家完成，返回空列表
    }
    
    // 确定胜利队伍编号
    int winTeamNumber;
    if (isTeamWin()) {
        // 如果同一队伍的两名玩家获得了头游和二游，则该队胜利
        winTeamNumber = getTeam(finishOrder[0]);
    } else if (finishOrder.size() >= 3) {
        // 否则，看哪个队伍先有两名队员完成
        int team0Count = 0;
        int team1Count = 0;
        
        for (size_t i = 0; i < finishOrder.size(); ++i) {
            int playerTeam = getTeam(finishOrder[i]);
            if (playerTeam == 0) team0Count++;
            else if (playerTeam == 1) team1Count++;
            
            if (team0Count >= 2) {
                winTeamNumber = 0;
                break;
            }
            if (team1Count >= 2) {
                winTeamNumber = 1;
                break;
            }
        }
        
        // 如果没有队伍有两名队员完成，则返回空列表
        if (team0Count < 2 && team1Count < 2) {
            return winningTeam;
        }
    } else {
        return winningTeam; // 不足三名玩家完成且没有队伍胜利，返回空列表
    }
    
    // 将胜利队伍的所有玩家添加到结果中
    for (size_t i = 0; i < teams.size(); ++i) {
        if (teams[i] == winTeamNumber) {
            winningTeam.push_back(static_cast<int>(i));
        }
    }
    
    return winningTeam;
}

// 确定剩余玩家的排名
void Game::determineRemainingRanks() {
    // 如果已经有全部四名玩家的排名，则不需要额外处理
    if (finishOrder.size() >= 4) {
        return;
    }
    
    // 如果同一队伍获得了头游和二游，则比较剩余两名玩家的手牌数量，手牌少的排名靠前
    if (isTeamWin() && finishOrder.size() == 2) {
        // 找出未完成的两名玩家
        std::vector<int> remainingPlayers;
        for (int i = 0; i < 4; ++i) {
            if (std::find(finishOrder.begin(), finishOrder.end(), i) == finishOrder.end()) {
                remainingPlayers.push_back(i);
            }
        }
        
        if (remainingPlayers.size() == 2) {
            // 计算两名玩家的手牌数量
            int cards1 = players[remainingPlayers[0]]->getHand().getAllCards().size();
            int cards2 = players[remainingPlayers[1]]->getHand().getAllCards().size();
            
            // 手牌数量少的排名靠前
            if (cards1 <= cards2) {
                finishOrder.push_back(remainingPlayers[0]);
                finishOrder.push_back(remainingPlayers[1]);
            } else {
                finishOrder.push_back(remainingPlayers[1]);
                finishOrder.push_back(remainingPlayers[0]);
            }
            
            gameEnded = true;
        }
    }
}

void Game::startNewRound() {
    // 清理上一轮的状态
    lastPlayed.clear();
    finishOrder.clear();
    gameEnded = false;
    
    // 增加轮次计数
    roundNumber++;
    
    // 重新初始化牌堆
    deck = Deck(currentLevel);
    
    // 清空所有玩家的手牌
    for (auto player : players) {
        player->getHand().clear();
    }
    
    // 重新发牌
    dealInitialCards();
    
    // 确定新一轮的起始玩家
    currentTurn = findStartingPlayer();
}
