#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QStandardItemModel>
#include "hand.h"
#include "player.h"
#include "game.h"
#include<QListWidgetItem>
#include<QMediaPlayer>
#include<QTimer>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onPlayButtonClicked();
    void onPassButtonClicked();
    void onCardSelected(QListWidgetItem* item);
    void onHintButtonClicked();
    void onNewGame();
    void onShowRules();
    void onSettingsClicked();
    void onTributeCardSelected(QListWidgetItem* item);  // 选择进贡牌
    void onReturnCardSelected(QListWidgetItem* item);   // 选择还牌
    void updateRemainingTime();

private:
    Ui::MainWindow *ui;
    Hand playerHand; // 玩家手牌
    Player* player;  // 玩家对象
    Game* game;      // 游戏流程对象
    int currentPlayerIndex; // 当前轮到的玩家索引
    int lastWinnerIndex = -1;    // 上一轮的胜利者索引
    std::vector<std::vector<Card>> playHistory; // 出牌历史
    QStandardItemModel *handModel;
    std::vector<Card> selectedCards;
    QMediaPlayer * soundPlayer;
    bool isNewRound = false;
    
    // 倍数相关
    int gameMultiplier = 1;       // 游戏当前倍数
    
    // 团队模式相关
    bool teamModeEnabled = true;  // 是否启用团队模式
    
    // 参数设置
    int turnTimeLimit;     // 出牌时间限制（秒）
    float soundVolume;     // 声音大小 (0.0-1.0)
    
    // 计时器相关
    QTimer* turnTimer;     // 回合计时器
    int remainingTime;     // 剩余时间
    
    // 设置相关
    void saveSettings();   // 保存设置到文件
    void loadSettings();   // 从文件加载设置
    
    // 新增：更新UI的私有函数
    void updateHandDisplay();
    void updateCurrentPlayDisplay(); // 新增：刷新出牌区
    void updateRemainingDisplay();
    void updateMultiplierDisplay();
    void updateRankDisplay();
    void updateTurnDisplay();
    void proceedToNextTurn();
    void createAICardAnimation(const std::vector<Card>& cards);
    
    // 新增排行榜相关
    bool showRankings;       // 是否显示排行榜
    void showEndOfRoundRanking(); // 显示回合结束后的排行榜
    
    // 新增：胜利弹窗函数
    void showVictoryDialog(int winnerIndex);
    void showTeamVictoryDialog(const std::vector<int>& winningTeam);  // 显示团队胜利对话框
    
    // 新增：处理升级和进贡相关的函数
    void handlePlayerFinished(int playerIndex);  // 处理玩家完成游戏
    void handleTributeForTeamWin();              // 处理团队胜利的进贡逻辑
    void showUpgradeDialog();                    // 显示升级对话框
    void showTributeDialog();                    // 显示进贡对话框
    void showResistTributeDialog();              // 显示抗贡对话框
    void showReturnCardDialog(int receiverId);   // 显示还牌对话框
    bool isValidReturnCard(const Card& card);    // 判断是否为有效的还牌
    
    void displayPlayerInfo();
    void handleAITurn();

    // 新增：辅助函数
    QString getCardDisplayName(const Card& card); // 获取牌的显示名称
    QString getCardImagePath(const Card& card);   // 获取牌的图片路径

    // 新增：贡牌专用变量
    std::vector<std::pair<int, int>> pendingTributePairs;  // 等待进贡的玩家对
    bool tributeCompleted;  // 是否已完成进贡
    bool resistTribute;     // 是否抗贡
};
#endif // MAINWINDOW_H
