#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "player.h"
#include <QAbstractAnimation>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QTimer>
#include <QAudioOutput>
#include "game.h"
#include <QPushButton>
#include <QMenu>
#include <QStyle>
#include <QStyleOption>
#include <QPainter>
#include <QString>
#include <QFile>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QApplication>
#include <algorithm> // 为std::find添加
#include <QSettings>
#include <QSpinBox>
#include <QSlider>
#include <QCheckBox>
#include <QFormLayout>
#include <QDialogButtonBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    qRegisterMetaType<Card>("Card");
    
    // 设置默认值
    turnTimeLimit = 30;    // 默认30秒
    soundVolume = 0.3;     // 默认音量30%
    lastWinnerIndex = -1;  // 初始没有上一轮胜利者
    teamModeEnabled = true; // 默认启用团队模式
    showRankings = false;  // 默认不显示排行榜
    tributeCompleted = true; // 默认已完成进贡（第一局不需要进贡）
    resistTribute = false;   // 默认不抗贡
    
    // 加载已保存的设置
    loadSettings();
    
    soundPlayer = new QMediaPlayer(this);
    QAudioOutput * au = new QAudioOutput(this);
    soundPlayer->setAudioOutput(au);
    au->setVolume(soundVolume);  // 使用设置中的音量
    soundPlayer->setSource(QUrl("qrc:/new/audio/bgm.mp3"));
    soundPlayer->play();  // 确保背景音乐在启动时播放
    
    // 初始化回合计时器
    turnTimer = new QTimer(this);
    remainingTime = turnTimeLimit;
    connect(turnTimer, &QTimer::timeout, this, &MainWindow::updateRemainingTime);
    
    ui->setupUi(this);
    this->setStyleSheet("QMainWindow { background: #2e8b57; }");
    // 设置手牌列表为横向排列
    ui->listWidgetHand->setViewMode(QListView::IconMode);
    ui->listWidgetHand->setFlow(QListView::LeftToRight);
    ui->listWidgetHand->setSpacing(-60); // 负值实现重叠效果
    ui->listWidgetHand->setIconSize(QSize(120, 180)); // 增大卡牌尺寸
    ui->listWidgetHand->setFixedHeight(200);
    ui->listWidgetHand->setSelectionMode(QAbstractItemView::MultiSelection); // 启用多选模式
    ui->listWidgetHand->setStyleSheet("QListWidget { background: transparent; border: none; }");
    // 设置当前出牌区样式
    ui->listWidgetCurrentPlay->setViewMode(QListView::IconMode);
    ui->listWidgetCurrentPlay->setFlow(QListView::LeftToRight);
    ui->listWidgetCurrentPlay->setSpacing(20);  // 增大间距，改善卡片视觉效果
    ui->listWidgetCurrentPlay->setIconSize(QSize(130, 190));  // 稍微增大图标尺寸以显示完整卡片
    ui->listWidgetCurrentPlay->setStyleSheet("QListWidget { background: transparent; border: none; }");

    // 改进按钮样式 - 使用更现代、更美观的样式
    QString buttonBaseStyle = "QPushButton { "
                             "border-radius: 8px; "
                             "font-family: 'Microsoft YaHei'; "
                             "font-weight: bold; "
                             "font-size: 16pt; "  
                             "padding: 8px 16px; "
                             "min-width: 120px; "
                             "min-height: 40px; "
                             "}";
    
    // 出牌按钮 - 绿色
    ui->btnPlay->setStyleSheet(buttonBaseStyle + 
                              "QPushButton { background-color: #2ecc71; color: white; }"
                              "QPushButton:hover { background-color: #27ae60; }"
                              "QPushButton:pressed { background-color: #1e8449; }");
    
    // 跳过按钮 - 红色
    ui->btnPass->setStyleSheet(buttonBaseStyle + 
                              "QPushButton { background-color: #e74c3c; color: white; }"
                              "QPushButton:hover { background-color: #c0392b; }"
                              "QPushButton:pressed { background-color: #a93226; }");
    
    // 提示按钮 - 蓝色
    ui->btnHint->setStyleSheet(buttonBaseStyle + 
                              "QPushButton { background-color: #3498db; color: white; }"
                              "QPushButton:hover { background-color: #2980b9; }"
                              "QPushButton:pressed { background-color: #1f618d; }");
    
    // 设置按钮 - 橙色
    ui->btnSettings->setStyleSheet(buttonBaseStyle + 
                                 "QPushButton { background-color: #f39c12; color: white; }"
                                 "QPushButton:hover { background-color: #d35400; }"
                                 "QPushButton:pressed { background-color: #a04000; }");
    
    // 隐藏声音按钮（如果存在）
    if (ui->btnSound) {
        ui->btnSound->hide();
    }
    
    QString labelStyle = "QLabel { color: white; font-size: 18px; font-weight: bold; background: rgba(0, 0, 0, 0.5); padding: 5px; border-radius: 5px; }";
    ui->labelHint->setStyleSheet(labelStyle);
    ui->labelMultiplier->setStyleSheet(labelStyle);
    ui->labelRemaining->setStyleSheet(labelStyle);
    ui->labelRank->setStyleSheet(labelStyle);
    ui->labelAI1->setStyleSheet(labelStyle);
    ui->labelAI2->setStyleSheet(labelStyle);
    ui->labelAI3->setStyleSheet(labelStyle);
    QString listStyle = "QListWidget { background: rgba(0, 0, 0, 0.5); color: white; border: none; border-radius: 5px; }"
                       "QListWidget::item { padding: 5px; }";
    ui->listWidgetRemaining->setStyleSheet(listStyle);
    ui->listWidgetRank->setStyleSheet(listStyle);

   
    ui->menubar->setStyleSheet("QMenuBar { background-color: rgba(0, 0, 0, 0.5); color: white; }"
                              "QMenuBar::item { background-color: transparent; }"
                              "QMenuBar::item:selected { background-color: rgba(255, 255, 255, 0.2); }"
                              "QMenu { background-color: rgba(0, 0, 0, 0.8); color: white; }"
                              "QMenu::item:selected { background-color: rgba(255, 255, 255, 0.2); }");

    game = new Game();
    currentPlayerIndex = 0;
    playHistory.clear();
    game->startGame();
    player = game->getPlayers()[0];
    playerHand = player->getHand();
    updateHandDisplay();
    connect(ui->btnPlay, &QPushButton::clicked, this, &MainWindow::onPlayButtonClicked);
    connect(ui->listWidgetHand, QOverload<const QModelIndex &>::of(&QListWidget::clicked), this, [this](const QModelIndex &index){ onCardSelected(ui->listWidgetHand->item(index.row())); });
    connect(ui->btnPass, &QPushButton::clicked, this, &MainWindow::onPassButtonClicked);
    connect(ui->btnHint, &QPushButton::clicked, this, &MainWindow::onHintButtonClicked);
    connect(ui->actionNewGame, &QAction::triggered, this, &MainWindow::onNewGame);
    connect(ui->actionRules, &QAction::triggered, this, &MainWindow::onShowRules);
    connect(ui->actionExit, &QAction::triggered, this, &QMainWindow::close);
    ui->labelHint->setText("当前轮到玩家: 1");
    updateRemainingDisplay();
    updateMultiplierDisplay();
    updateRankDisplay();
    connect(ui->btnSettings, &QPushButton::clicked, this, &MainWindow::onSettingsClicked);
    updateTurnDisplay();
    // 新增：如果首家是AI，自动出牌
    auto players = game->getPlayers();
    if (players.size() > 0 && !players[0]->getIsHuman()) {
        handleAITurn();
    }

    // 在MainWindow类成员变量中添加：
    isNewRound = false;
}

// 修改原有人类玩家出牌后的调用
void MainWindow::onPlayButtonClicked() {
    if (currentPlayerIndex != 0) {
        ui->labelHint->setText("还未轮到你出牌");
        return;
    }
    QList<QListWidgetItem*> selected = ui->listWidgetHand->selectedItems();
    if (selected.isEmpty()) {
        ui->labelHint->setText("请选择要出的牌");
        return;
    }
    std::vector<Card> toPlay;
    for (QListWidgetItem* item : selected) {
        QVariant v = item->data(Qt::UserRole);
        if (!v.isValid() || !v.canConvert<Card>()) {
            ui->labelHint->setText("无效的牌数据");
            return;
        }
        Card c = v.value<Card>();
        toPlay.push_back(c);
    }
    if (!game->getRuleChecker().validateCombination(toPlay)) {
        ui->labelHint->setText("出牌牌型不合法");
        return;
    }
    // 新一轮首家可随意出牌
    if (!isNewRound && !game->getLastPlayed().empty() && !game->getRuleChecker().canBeat(game->getLastPlayed(), toPlay)) {
        ui->labelHint->setText("无法压过上家");
        return;
    }
    isNewRound = false;
    playerHand.removeCards(toPlay);
    player->getHand().removeCards(toPlay);
    updateHandDisplay();
    playHistory.push_back(toPlay);
    game->setLastPlayed(toPlay);
    updateCurrentPlayDisplay();
    updateRemainingDisplay();
    updateRankDisplay();
    updateMultiplierDisplay(); // 更新倍数显示
    
    // 检查玩家是否已经出完牌
    if (player->getHand().isEmpty()) {
        handlePlayerFinished(0); // 玩家胜利
        return;
    }
    
    proceedToNextTurn();
}

void MainWindow::onPassButtonClicked() {
    qDebug()<<"Btn pass clicked!";
    if (currentPlayerIndex != 0) return;
    ui->labelHint->setText("你选择跳过");
    playHistory.push_back({});
    updateCurrentPlayDisplay();
    proceedToNextTurn();
}

void MainWindow::updateTurnDisplay() {
    if (ui && ui->labelHint) { // Basic null check
        if (currentPlayerIndex == 0) {
            ui->labelHint->setText(QString("当前轮到玩家: %1 (剩余时间: %2秒)")
                                  .arg(currentPlayerIndex + 1)
                                  .arg(remainingTime));
        } else {
        ui->labelHint->setText(QString("当前轮到玩家: %1").arg(currentPlayerIndex + 1));
        }
    }
}

void MainWindow::onHintButtonClicked() {
    if (currentPlayerIndex != 0) {
        ui->labelHint->setText("还未轮到你出牌");
        return;
    }
    std::vector<std::vector<Card>> validPlays = playerHand.findValidCombinations(game->getCurrentLevel());
    if (validPlays.empty()) {
        ui->labelHint->setText("没有可以出的牌");
        return;
    }
    
    // 找到能压过上家的牌型
    std::vector<std::vector<Card>> validBeats;
    for (const auto& play : validPlays) {
        if (game->getLastPlayed().empty() || game->getRuleChecker().canBeat(game->getLastPlayed(), play)) {
            validBeats.push_back(play);
        }
    }
    
    if (validBeats.empty()) {
        ui->labelHint->setText("没有能压过上家的牌");
        return;
    }
    
    // 如果有多种选择，找出最优的（如最小的单牌或对子，或者最小的炸弹等）
    // 这里简化为推荐第一个有效的牌型
    std::vector<Card> bestPlay = validBeats[0];
    
    // 如果有炸弹，尽量不提示炸弹，除非没有其他选择
    for (const auto& play : validBeats) {
        // 如果不是炸弹，优先选择
        if (play.size() <= 3 || !game->getRuleChecker().isBomb(play)) {
            bestPlay = play;
            break;
        }
    }
    
    // 高亮提示的牌
    ui->listWidgetHand->clearSelection();
    for (const Card& card : bestPlay) {
        for (int i = 0; i < ui->listWidgetHand->count(); ++i) {
            QListWidgetItem* item = ui->listWidgetHand->item(i);
            QVariant v = item->data(Qt::UserRole);
            if (v.isValid() && v.canConvert<Card>()) {
                Card c = v.value<Card>();
                if (c == card) {
                    item->setSelected(true);
                    break;
                }
            }
        }
    }
    
    // 根据提示的牌型给出提示文本
    QString hintText;
    if (bestPlay.size() == 1) {
        hintText = "已提示单牌";
    } else if (bestPlay.size() == 2) {
        hintText = "已提示对子";
    } else if (bestPlay.size() == 3) {
        hintText = "已提示三张";
    } else if (bestPlay.size() == 4 && game->getRuleChecker().isBomb(bestPlay)) {
        hintText = "已提示炸弹";
    } else if (bestPlay.size() == 5 && game->getRuleChecker().isStraight(bestPlay)) {
        hintText = "已提示顺子";
    } else if (bestPlay.size() == 6 && game->getRuleChecker().isConsecutivePairs(bestPlay)) {
        hintText = "已提示连对";
    } else {
        hintText = QString("已提示牌型（%1张）").arg(bestPlay.size());
    }
    
    ui->labelHint->setText(hintText);
}

void MainWindow::onNewGame() {
    QTimer::singleShot(0, [=](){
        // 检查是否已有游戏实例和是否需要开始新一轮
        bool startNewRound = (game != nullptr);
        
        if (startNewRound) {
            // 开始新一轮，保持当前游戏级别和状态
            game->startNewRound();
        } else {
            // 完全重新开始游戏
            game = new Game();
            game->startGame();
            
            // 第一局不需要进贡
            tributeCompleted = true;
            resistTribute = false;
        }
        
        // 使用上一轮的胜利者作为首发玩家
        if (lastWinnerIndex >= 0) {
            currentPlayerIndex = lastWinnerIndex;
        } else {
            currentPlayerIndex = 0; // 如果没有上一轮胜利者，默认玩家1首发
        }
        
        // 重置游戏倍数
        gameMultiplier = 1;
        
        // 隐藏排行榜
        showRankings = false;
        
        playHistory.clear();
        
        // 如果首发是玩家1，更新玩家手牌
        player = game->getPlayers()[0];
        playerHand = player->getHand();
        updateHandDisplay();
        
        updateRemainingDisplay();
        updateMultiplierDisplay();
        updateRankDisplay();
        
        // 显示当前的级别
        Rank currentLevel = game->getCurrentLevel();
        QString levelName;
        
        switch (currentLevel) {
            case TWO: levelName = "2"; break;
            case THREE: levelName = "3"; break;
            case FOUR: levelName = "4"; break;
            case FIVE: levelName = "5"; break;
            case SIX: levelName = "6"; break;
            case SEVEN: levelName = "7"; break;
            case EIGHT: levelName = "8"; break;
            case NINE: levelName = "9"; break;
            case TEN: levelName = "10"; break;
            case JACK: levelName = "J"; break;
            case QUEEN: levelName = "Q"; break;
            case KING: levelName = "K"; break;
            case ACE: levelName = "A"; break;
            case LITTLE_JOKER: levelName = "小王"; break;
            case BIG_JOKER: levelName = "大王"; break;
            default: levelName = QString::number(static_cast<int>(currentLevel)); break;
        }
        
        // 处理进贡逻辑
        if (startNewRound && !tributeCompleted && !resistTribute && game->getRoundNumber() > 1) {
            QString tributeMsg = "开始进贡阶段";
            ui->labelHint->setText(tributeMsg);
            
            // 延迟显示进贡对话框，确保UI已更新
            QTimer::singleShot(500, this, [this, levelName]() {
                // 调用进贡处理函数
                handleTributeForTeamWin();
                
                // 如果在处理进贡后发现已完成或抗贡，更新UI并准备开始新一轮
                if (tributeCompleted || resistTribute) {
                    isNewRound = true;
                    
                    // 重新更新UI状态
                    updateHandDisplay();
                    updateRemainingDisplay();
                    updateCurrentPlayDisplay();
                    
                    QString statusMsg = QString("开始第%1局，当前级别：%2，轮到玩家: %3")
                                       .arg(game->getRoundNumber())
                                       .arg(levelName)
                                       .arg(currentPlayerIndex + 1);
                    ui->labelHint->setText(statusMsg);
                    updateTurnDisplay();
                    
                    // 如果首发不是人类玩家，自动出牌
                    if (currentPlayerIndex != 0) {
                        handleAITurn();
                    } else if (currentPlayerIndex == 0) {
                        // 如果是人类玩家，启动计时器
                        remainingTime = turnTimeLimit;
                        updateRemainingTime(); // 立即更新显示
                        turnTimer->start(1000); // 每秒触发一次
                    }
                }
            });
        } else {
            if (startNewRound) {
                ui->labelHint->setText(QString("开始第%1局，当前级别：%2，轮到玩家: %3")
                                     .arg(game->getRoundNumber())
                                     .arg(levelName)
                                     .arg(currentPlayerIndex + 1));
            } else {
                ui->labelHint->setText(QString("新游戏开始，当前级别：%1，轮到玩家: %2")
                                     .arg(levelName)
                                     .arg(currentPlayerIndex + 1));
            }
            
            updateTurnDisplay();
            
            // 重新播放背景音乐
            if (soundPlayer) {
                soundPlayer->stop();
                soundPlayer->play();
            }
            
            // 设置是否为新一轮首家出牌
            isNewRound = true;
            
            // 如果首发不是人类玩家，自动出牌
            auto players = game->getPlayers();
            if (currentPlayerIndex != 0 && currentPlayerIndex < static_cast<int>(players.size()) && !players[currentPlayerIndex]->getIsHuman()) {
                handleAITurn();
            } else if (currentPlayerIndex == 0) {
                // 如果是人类玩家，启动计时器
                remainingTime = turnTimeLimit;
                updateRemainingTime(); // 立即更新显示
                turnTimer->start(1000); // 每秒触发一次
            }
        }
    });
}

void MainWindow::onShowRules() {
    QString rules = "掼蛋规则：\n\n"
                   "1. 单牌：大王、小王、级牌、A、K、...、2\n"
                   "2. 对子：大小顺序与单牌相同\n"
                   "3. 三张牌：可以是三不带，也可以是三带一对\n"
                   "4. 炸弹：炸弹的种类和大小排序如下：\n"
                   "   - 天王炸（两张大王和两张小王）\n"
                   "   - 八炸（8张相同点数的牌）\n"
                   "   - 七炸（7张相同点数的牌）\n"
                   "   - 六炸（6张相同点数的牌）\n"
                   "   - 同花顺\n"
                   "   - 五炸（5张相同点数的牌）\n"
                   "   - 四炸（4张相同点数的牌）\n"
                   "   同种类型的炸弹点数大的更大\n"
                   "5. 钢板：连续的两组三张牌\n"
                   "6. 顺子：连续的五张单牌\n"
                   "7. 连对：连续的三个对子\n"
                   "8. 癞子：红桃级牌为癞子\n"
                   "9. 升级：一二位升三级，一三位升两级，一四位升一级\n\n"
                   "团队模式规则：\n"
                   "1. 玩家1和玩家3为一队，玩家2和玩家4为一队\n"
                   "2. 当同一队伍的两名玩家先出完牌（头游和二游），牌局立即结束\n"
                   "3. 否则，一旦有任一队伍的两名玩家都已出完牌，则牌局结束\n"
                   "4. 若同一队伍获得头游和二游，则另一队伍的两名玩家按手牌数量少的为三游，多的为下游";
    QMessageBox::information(this, "规则说明", rules);
}

void MainWindow::displayPlayerInfo() {
    // 显示玩家信息
    QMessageBox::information(this, "玩家信息", "当前玩家剩余手牌：" 
                             + QString::number(playerHand.getAllCards().size()));
}

void MainWindow::onCardSelected(QListWidgetItem* item) {
    Q_UNUSED(item);
    // 可用于高亮或显示牌信息
    QList<QListWidgetItem*> selected = ui->listWidgetHand->selectedItems();
    if (!selected.isEmpty()) {
        ui->labelHint->setText("已选择 " + QString::number(selected.size()) + " 张牌");
    }
}

// 新增：获取牌的图片路径
QString MainWindow::getCardImagePath(const Card& card) {
    int rankValue;
    int suitValue;
    
    // 将牌的点数映射到图片文件名中的数字
    switch(card.getRank()) {
        case ACE: rankValue = 1; break;
        case TWO: rankValue = 2; break;
        case THREE: rankValue = 3; break;
        case FOUR: rankValue = 4; break;
        case FIVE: rankValue = 5; break;
        case SIX: rankValue = 6; break;
        case SEVEN: rankValue = 7; break;
        case EIGHT: rankValue = 8; break;
        case NINE: rankValue = 9; break;
        case TEN: rankValue = 10; break;
        case JACK: rankValue = 11; break;
        case QUEEN: rankValue = 12; break;
        case KING: rankValue = 13; break;
        case LITTLE_JOKER: rankValue = 14; break;
        case BIG_JOKER: rankValue = 15; break;
        default: rankValue = 1; break; // 默认为A
    }
    
    // 将牌的花色映射到图片文件名中的数字
    switch(card.getSuit()) {
        case HEART: suitValue = 0; break;   // 红桃
        case DIAMOND: suitValue = 1; break; // 方块
        case CLUB: suitValue = 2; break;    // 梅花
        case SPADE: suitValue = 3; break;   // 黑桃
        case JOKER: suitValue = -1; break;  // 王牌
        default: suitValue = 0; break;      // 默认为红桃
    }
    
    // 构建图片路径
    QString imgPath = QString(":/img/card/%1_%2.png").arg(rankValue).arg(suitValue);
    
    // 检查文件是否存在
    if (!QFile::exists(imgPath)) {
        qDebug() << "警告: 找不到牌图片:" << imgPath;
        // 尝试使用带c后缀的图片路径（可能是压缩版本）
        QString altPath = QString(":/img/card/%1_%2c.png").arg(rankValue).arg(suitValue);
        if (QFile::exists(altPath)) {
            return altPath;
        }
        return ":/img/card/cardback.png"; // 默认背面图片
    }
    
    return imgPath;
}

void MainWindow::updateHandDisplay() {
    ui->listWidgetHand->clear();
    ui->listWidgetHand->setSpacing(10);
    
    // 调试输出玩家手牌的详细信息
    qDebug() << "===== 玩家手牌详细信息 =====";
    for (const Card& card : playerHand.getAllCards()) {
        qDebug() << "牌信息: 花色=" << card.getSuit() << " 点数=" << card.getRank();
    }
    
    // 设置列表样式，使文本标签更明显
    ui->listWidgetHand->setStyleSheet(
        "QListWidget { background: transparent; border: none; }"
        "QListWidget::item { background: transparent; color: white; }"
        "QListWidget::item:selected { background: rgba(255, 255, 0, 0.3); }"
    );
    
    for (const Card& card : playerHand.getAllCards()) {
        // 获取牌的图片路径
        QString imgPath = getCardImagePath(card);
        
        // 将牌添加到显示区域
        QIcon icon(imgPath);
        QListWidgetItem* item = new QListWidgetItem(icon, "");
        item->setSizeHint(QSize(120, 200)); // 增加高度以容纳文本
        
        // 存储牌的实际数据
        QVariant v;
        v.setValue(card);
        item->setData(Qt::UserRole, v);
        
        // 添加文本，显示实际的牌点数和花色
        QString cardText = getCardDisplayName(card);
        item->setText(""); // 不显示文本
        
        // 设置文本位置和样式
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignBottom);
        
        ui->listWidgetHand->addItem(item);
    }
    
    // 允许列表项解析HTML
    ui->listWidgetHand->setTextElideMode(Qt::ElideNone);
}

// 新增：获取牌的显示名称
QString MainWindow::getCardDisplayName(const Card& card) {
    QString rankName;
    QString suitName;
    
    // 获取点数名称
    switch (card.getRank()) {
        case TWO: rankName = "2"; break;
        case THREE: rankName = "3"; break;
        case FOUR: rankName = "4"; break;
        case FIVE: rankName = "5"; break;
        case SIX: rankName = "6"; break;
        case SEVEN: rankName = "7"; break;
        case EIGHT: rankName = "8"; break;
        case NINE: rankName = "9"; break;
        case TEN: rankName = "10"; break;
        case JACK: rankName = "J"; break;
        case QUEEN: rankName = "Q"; break;
        case KING: rankName = "K"; break;
        case ACE: rankName = "A"; break;
        case LITTLE_JOKER: rankName = "小王"; break;
        case BIG_JOKER: rankName = "大王"; break;
        default: rankName = "未知"; break;
    }
    
    // 获取花色名称
    switch (card.getSuit()) {
        case HEART: suitName = "♥"; break;    // 使用Unicode符号
        case SPADE: suitName = "♠"; break;    // 使用Unicode符号
        case DIAMOND: suitName = "♦"; break;  // 使用Unicode符号
        case CLUB: suitName = "♣"; break;     // 使用Unicode符号
        case JOKER: suitName = ""; break;     // 王牌不显示花色
        default: suitName = "?"; break;
    }
    
    // 组合点数和花色
    if (card.getSuit() == JOKER) {
        return rankName; // 王牌只显示"小王"或"大王"
    } else {
        // 只返回花色符号和点数，不使用HTML标签
        return suitName + rankName;
    }
}

void MainWindow::updateCurrentPlayDisplay() {
    ui->listWidgetCurrentPlay->clear();
    const std::vector<Card>& lastPlayed = game->getLastPlayed();
    auto players = game->getPlayers();
    
    // 设置更合适的卡片间距
    ui->listWidgetCurrentPlay->setSpacing(20);
    
    // 添加最近出牌的玩家信息
    QListWidgetItem* separator = new QListWidgetItem;
    
    // 区分人类玩家和AI玩家
    if (currentPlayerIndex == 0) {
        separator->setText(QString("玩家 1 出牌"));
    } else {
        separator->setText(QString("AI %1 出牌").arg(currentPlayerIndex));
    }
    
    separator->setTextAlignment(Qt::AlignCenter);
    ui->listWidgetCurrentPlay->addItem(separator);
    
    ui->listWidgetCurrentPlay->setStyleSheet(
        "QListWidget { background: transparent; border: none; }"
        "QListWidget::item { border-bottom: 1px dashed #666; color: white; }"
        "QListWidget::item:!selected { background: rgba(0,0,0,0.2); }"
    );
    
    // 允许列表项解析HTML
    ui->listWidgetCurrentPlay->setTextElideMode(Qt::ElideNone);
    
    // 显示当前出的牌
    for (const Card& card : lastPlayed) {
        // 获取牌的图片路径
        QString imgPath = getCardImagePath(card);
        
        QIcon icon(imgPath);
        QListWidgetItem* item = new QListWidgetItem(icon, "");
        item->setSizeHint(QSize(130, 210)); // 增加高度以容纳文本
        
        // 添加文本，显示实际的牌点数和花色
        QString cardText = getCardDisplayName(card);
        item->setText(""); // 不显示文本
        
        // 设置文本位置和样式
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignBottom);
        
        ui->listWidgetCurrentPlay->addItem(item);
    }
    
    // 按照游戏逻辑顺序显示AI玩家的出牌历史
    // 计算显示顺序：从当前玩家的下一位开始，按顺时针方向
    std::vector<int> displayOrder;
    
    // 如果当前是玩家0，则显示顺序应该是AI 1, AI 2, AI 3
    // 如果当前是AI 1，则显示顺序应该是AI 2, AI 3, 玩家0
    // 依此类推
    for (int i = 1; i <= 3; i++) {
        int playerIdx = (currentPlayerIndex + i) % 4;
        if (playerIdx != 0) { // 只显示AI玩家
            displayOrder.push_back(playerIdx);
        }
    }
    
    // 如果当前玩家是AI，我们已经显示了他的出牌，所以从显示顺序中移除
    if (currentPlayerIndex != 0) {
        displayOrder.erase(std::remove(displayOrder.begin(), displayOrder.end(), currentPlayerIndex), displayOrder.end());
    }
    
    // 确保AI 1, AI 2, AI 3的固定顺序显示
    std::sort(displayOrder.begin(), displayOrder.end());
    
    for (int i : displayOrder) {
        // 查找该AI玩家最后一次出的牌
        std::vector<Card> playerCards;
        int playerHistoryIndex = -1;
        
        // 遍历历史记录，找到该玩家最后一次出的牌
        for (int j = static_cast<int>(playHistory.size()) - 1; j >= 0; j--) {
            int historyPlayerIndex = (j % players.size());
            if (historyPlayerIndex == i) {
                playerCards = playHistory[j];
                playerHistoryIndex = j;
                break;
            }
        }
        
        // 添加该AI玩家的出牌区
        if (playerHistoryIndex >= 0) {
            QListWidgetItem* aiHeader = new QListWidgetItem(
                QString("AI %1 出牌").arg(i));
            aiHeader->setTextAlignment(Qt::AlignCenter);
            ui->listWidgetCurrentPlay->addItem(aiHeader);
            
            // 如果是空牌组，表示该玩家选择了"跳过"
            if (playerCards.empty()) {
                QListWidgetItem* passItem = new QListWidgetItem("不出");
                passItem->setTextAlignment(Qt::AlignCenter);
                ui->listWidgetCurrentPlay->addItem(passItem);
                continue;
            }
            
            // 显示该AI玩家出的牌
            for (const Card& card : playerCards) {
                // 获取牌的图片路径
                QString imgPath = getCardImagePath(card);
                
                QIcon icon(imgPath);
                QListWidgetItem* item = new QListWidgetItem(icon, "");
                item->setSizeHint(QSize(130, 210)); // 增加高度以容纳文本
                
                // 添加文本，显示实际的牌点数和花色
                QString cardText = getCardDisplayName(card);
                item->setText(""); // 不显示文本
                
                // 设置文本位置和样式
                item->setTextAlignment(Qt::AlignHCenter | Qt::AlignBottom);
                
                ui->listWidgetCurrentPlay->addItem(item);
            }
        } else {
            // 该玩家还没有出过牌
            QListWidgetItem* aiHeader = new QListWidgetItem(
                QString("AI %1 还未出牌").arg(i));
            aiHeader->setTextAlignment(Qt::AlignCenter);
            ui->listWidgetCurrentPlay->addItem(aiHeader);
        }
    }
}

// 改进createAICardAnimation函数，模拟从AI位置出牌
void MainWindow::createAICardAnimation(const std::vector<Card>& cards) {
    if (cards.empty()) return;
    
    // 根据当前玩家索引确定起始位置
    QPoint startPos;
    switch (currentPlayerIndex) {
        case 1: // AI 1 (左侧)
            startPos = QPoint(20, ui->labelAI1->pos().y());
            break;
        case 2: // AI 2 (上方)
            startPos = QPoint(width() / 2, 20);
            break;
        case 3: // AI 3 (右侧)
            startPos = QPoint(width() - 120, ui->labelAI3->pos().y());
            break;
        default:
            startPos = QPoint(50, 100);
    }
    
    // 目标位置是listWidgetCurrentPlay的中心
    QPoint targetPos = ui->listWidgetCurrentPlay->geometry().center();
    
    for (const Card& card : cards) {
        QLabel* aiCard = new QLabel(this);
        
        // 获取牌的图片路径
        QString imgPath = getCardImagePath(card);
        
        QPixmap cardPixmap(imgPath);
        aiCard->setPixmap(cardPixmap.scaled(80, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        aiCard->setGeometry(QRect(startPos.x(), startPos.y(), 80, 120));
        
        aiCard->show();
        aiCard->raise(); // 确保卡片显示在最上层

        // 创建卡片动画
        QPropertyAnimation* anim = new QPropertyAnimation(aiCard, "pos");
        anim->setDuration(500);
        anim->setStartValue(aiCard->pos());
        anim->setEndValue(targetPos);
        anim->setEasingCurve(QEasingCurve::OutQuad);
        connect(anim, &QPropertyAnimation::finished, aiCard, &QLabel::deleteLater);
        anim->start(QAbstractAnimation::DeleteWhenStopped);
        
        // 对每张卡片增加一点延迟，使它们不会同时出现
        targetPos.setX(targetPos.x() + 15);
    }
}

// 修复handleAITurn函数，确保AI出牌
void MainWindow::handleAITurn() {
    auto players = game->getPlayers();
    if (currentPlayerIndex < 0 || currentPlayerIndex >= static_cast<int>(players.size())) {
        qCritical() << "Invalid game state, current player index:" << currentPlayerIndex;
        return;
    }

    qDebug() << "===============================================";
    qDebug() << "AI" << currentPlayerIndex << "开始出牌，isNewRound=" << isNewRound;

    Player* ai = players[currentPlayerIndex];
    if (!ai || ai->getHand().getAllCards().empty()) {
        QTimer::singleShot(1000, this, [=](){
            if (game && QCoreApplication::instance()) {
                handlePlayerFinished(currentPlayerIndex);
            }
        });
        return;
    }
    
    std::vector<Card> aiPlay;
    if (isNewRound) {
        // 新一轮首家可随意出牌
        aiPlay = ai->playCards({}); 
        qDebug() << "AI" << currentPlayerIndex << "是新一轮首家，可以任意出牌";
    } else {
        // 不是新一轮，必须出比上家大的牌
        aiPlay = ai->playCards(game->getLastPlayed());
        
        // 显示上家出的牌
        QString lastCards = "上家牌:";
        for (const auto& card : game->getLastPlayed()) {
            lastCards += QString(" %1(%2)").arg(card.getRank()).arg(card.getSuit());
        }
        qDebug() << lastCards;
        
        // 额外检查：确保选出的牌能打过上家
        if (!aiPlay.empty() && !game->getLastPlayed().empty()) {
            bool canBeat = game->getRuleChecker().canBeat(game->getLastPlayed(), aiPlay);
            qDebug() << "AI选择牌能否打过上家:" << canBeat;
            
            if (!canBeat) {
                qDebug() << "警告：AI选出的牌无法打过上家，强制跳过";
                aiPlay.clear(); // 清空选出的牌，相当于跳过
            }
        }
    }
    
    // 出牌后，不再是新一轮
    if (!aiPlay.empty()) {
        isNewRound = false;
        qDebug() << "AI出牌后设置isNewRound = false";
    }

    if (!aiPlay.empty()) {
        // 调试输出
        QString debugInfo = QString("AI %1 出牌: ").arg(currentPlayerIndex);
        for (const Card& c : aiPlay) {
            debugInfo += QString("%1(%2) ").arg(c.getRank()).arg(c.getSuit());
        }
        qDebug() << debugInfo;

        // 验证牌是否在AI手中
        for (const Card& c : aiPlay) {
            if (std::find(ai->getHand().getAllCards().begin(), ai->getHand().getAllCards().end(), c) == ai->getHand().getAllCards().end()) {
                qCritical() << "AI played a card not in hand, data anomaly";
                return;
            }
        }
        
        game->setLastPlayed(aiPlay);
        playHistory.push_back(aiPlay);
        ai->getHand().removeCards(aiPlay);
        
        updateCurrentPlayDisplay();
        updateMultiplierDisplay(); // 更新倍数显示
        createAICardAnimation(aiPlay);
    } else {
        playHistory.push_back({});
        qDebug() << "AI" << currentPlayerIndex << "选择跳过";
    }

    updateRemainingDisplay();
    updateRankDisplay();
    
    // 检查AI是否出完牌
    if (ai->getHand().isEmpty()) {
        QCoreApplication::processEvents(); // 确保UI更新
        
        // 立即更新排行榜显示
        updateRankDisplay();
        
        QTimer::singleShot(800, this, [=]() {
            handlePlayerFinished(currentPlayerIndex);
        });
        return; // 如果AI赢了，不进入下一轮
    }
    
    QCoreApplication::processEvents();
    QTimer::singleShot(100, this, [=]() {
        proceedToNextTurn();
    });
}

void MainWindow::proceedToNextTurn() {
    qDebug() << "===============================================";
    qDebug() << "进入proceedToNextTurn，当前玩家:" << currentPlayerIndex << "isNewRound=" << isNewRound;
    
    auto players = game->getPlayers();
    int numPlayers = players.size();
    if (numPlayers == 0) return;

    // 停止当前计时器
    turnTimer->stop();

    // 检查是否有玩家手牌为空
    for (int i = 0; i < numPlayers; ++i) {
        if (players[i]->getHand().isEmpty()) {
            // 调用handlePlayerFinished代替直接调用showVictoryDialog
            handlePlayerFinished(i);
        return;
    }
}

    bool allPassed = false;
    if (static_cast<int>(playHistory.size()) >= numPlayers) {
        allPassed = true;
        for (int i = static_cast<int>(playHistory.size()) - numPlayers; i < static_cast<int>(playHistory.size()); ++i) {
            if (!playHistory[i].empty()) {
                allPassed = false;
                break;
            }
        }
    }

    static bool justCleared = false;
    if (allPassed) {
        // 如果所有玩家都跳过，则下一个玩家是最后出牌的玩家，开始新一轮
        // 找到最后一个出牌的玩家
        int lastPlayerWithCards = -1;
        for (int i = static_cast<int>(playHistory.size()) - numPlayers - 1; i >= 0; --i) {
            if (!playHistory[i].empty()) {
                lastPlayerWithCards = i % numPlayers;
                break;
            }
        }
        
        // 如果找不到上一个出牌的玩家（例如游戏刚开始），使用下一个玩家
        if (lastPlayerWithCards == -1) {
            lastPlayerWithCards = (currentPlayerIndex + 1) % numPlayers;
        }
        
        if (justCleared) {
            QMessageBox::information(this, "流局", "所有玩家都无法出牌，游戏结束！");
            onNewGame();
            justCleared = false;
            return;
        }
        
        playHistory.clear();
        game->setLastPlayed({});
        updateCurrentPlayDisplay();
        
        // 设置新的当前玩家为最后出牌的玩家
        currentPlayerIndex = lastPlayerWithCards;
        updateTurnDisplay();
        isNewRound = true;  // 标记为新一轮，可以任意出牌
        qDebug() << "所有玩家都跳过，设置isNewRound=true，新的当前玩家:" << currentPlayerIndex;
        justCleared = true;
    } else {
        // 正常轮到下一个玩家
        currentPlayerIndex = (currentPlayerIndex + 1) % numPlayers;
        updateTurnDisplay();
        justCleared = false;
        qDebug() << "正常进入下一玩家:" << currentPlayerIndex << "isNewRound=" << isNewRound;
    }

    if (currentPlayerIndex < numPlayers && players[currentPlayerIndex] && !players[currentPlayerIndex]->getIsHuman()) {
        handleAITurn();
    } else {
        updateHandDisplay();
        // 如果是人类玩家，启动计时器
        if (currentPlayerIndex == 0) {
            remainingTime = turnTimeLimit;
            updateRemainingTime(); // 立即更新显示
            turnTimer->start(1000); // 每秒触发一次
        }
    }
}

void MainWindow::updateRemainingDisplay() {
    // 按点数统计每种牌的数量
    std::map<Rank, int> playerCardCount; // 玩家自己手中牌数
    std::map<Rank, int> otherPlayersCards; // 其他玩家手中牌数
    std::map<Rank, int> totalCardsInDeck; // 牌组中每种牌的总数
    std::map<Rank, int> playedCards; // 已出的牌
    
    // 初始化牌组中每种牌的总数（两副牌）
    for (int r = TWO; r <= BIG_JOKER; ++r) {
        Rank rank = static_cast<Rank>(r);
        playerCardCount[rank] = 0;
        otherPlayersCards[rank] = 0;
        playedCards[rank] = 0;
        if (rank == LITTLE_JOKER || rank == BIG_JOKER) {
            totalCardsInDeck[rank] = 2; // 两副牌共2张大王或2张小王
        } else {
            totalCardsInDeck[rank] = 8; // 两副牌共8张普通牌（每种点数）
        }
    }
    
    // 统计玩家自己手上的牌
    const auto& playerCards = player->getHand().getAllCards();
    for (const Card& c : playerCards) {
        playerCardCount[c.getRank()]++;
    }
    
    // 输出玩家手牌的详细信息
    qDebug() << "===== 玩家手牌统计 =====";
    for (int r = TWO; r <= BIG_JOKER; ++r) {
        Rank rank = static_cast<Rank>(r);
        if (playerCardCount[rank] > 0) {
            QString rankName;
            switch (rank) {
                case ACE: rankName = "A"; break;
                case KING: rankName = "K"; break;
                case QUEEN: rankName = "Q"; break;
                case JACK: rankName = "J"; break;
                case TEN: rankName = "10"; break;
                case NINE: rankName = "9"; break;
                case EIGHT: rankName = "8"; break;
                case SEVEN: rankName = "7"; break;
                case SIX: rankName = "6"; break;
                case FIVE: rankName = "5"; break;
                case FOUR: rankName = "4"; break;
                case THREE: rankName = "3"; break;
                case TWO: rankName = "2"; break;
                case LITTLE_JOKER: rankName = "小王"; break;
                case BIG_JOKER: rankName = "大王"; break;
                default: rankName = "未知"; break;
            }
            qDebug() << "玩家持有" << rankName << ":" << playerCardCount[rank] << "张";
        }
    }
    
    // 统计已出的牌
    for (const auto& history : playHistory) {
        for (const Card& c : history) {
            playedCards[c.getRank()]++;
        }
    }
    
    // 统计其他玩家手中实际的牌
    std::map<Rank, int> actualOtherCards;
    auto players = game->getPlayers();
    for (size_t i = 1; i < players.size(); ++i) { // 从1开始，跳过玩家自己
        const auto& aiCards = players[i]->getHand().getAllCards();
        for (const Card& c : aiCards) {
            actualOtherCards[c.getRank()]++;
        }
    }
    
    // 验证和修正牌数
    for (int r = TWO; r <= BIG_JOKER; ++r) {
        Rank rank = static_cast<Rank>(r);
        
        // 计算理论上应该存在的牌数
        int totalAvailable = totalCardsInDeck[rank] - playerCardCount[rank] - playedCards[rank];
        if (totalAvailable < 0) totalAvailable = 0;
        
        // 如果实际统计的数量超过理论数量，使用理论数量
        otherPlayersCards[rank] = std::min(actualOtherCards[rank], totalAvailable);
    }
    
    // 清空记牌器显示
    ui->listWidgetRemaining->clear();
    
    // 按点数从大到小显示其他玩家手中的牌数
    for (int r = BIG_JOKER; r >= TWO; --r) {
        Rank rank = static_cast<Rank>(r);
        QString rankName;
        switch (rank) {
            case TWO: rankName = "2"; break;
            case THREE: rankName = "3"; break;
            case FOUR: rankName = "4"; break;
            case FIVE: rankName = "5"; break;
            case SIX: rankName = "6"; break;
            case SEVEN: rankName = "7"; break;
            case EIGHT: rankName = "8"; break;
            case NINE: rankName = "9"; break;
            case TEN: rankName = "10"; break;
            case JACK: rankName = "J"; break;
            case QUEEN: rankName = "Q"; break;
            case KING: rankName = "K"; break;
            case ACE: rankName = "A"; break;
            case LITTLE_JOKER: rankName = "小王"; break;
            case BIG_JOKER: rankName = "大王"; break;
            default: rankName = "未知"; break;
        }
        
        // 显示牌的数量信息
        if (otherPlayersCards[rank] > 0) {
            // 统计数据是否异常
            int totalCardCount = playerCardCount[rank] + otherPlayersCards[rank] + playedCards[rank];
            bool isCountAbnormal = totalCardCount > totalCardsInDeck[rank];
            
            // 显示完整信息
            QString displayInfo;
            if (isCountAbnormal) {
                // 显示详细的异常信息
                displayInfo = QString("%1: 剩余%2张 [您持有:%3张 已出:%4张 总数:%5/%6张]")
                    .arg(rankName)
                    .arg(otherPlayersCards[rank])
                    .arg(playerCardCount[rank])
                    .arg(playedCards[rank])
                    .arg(totalCardCount)
                    .arg(totalCardsInDeck[rank]);
            } else {
                // 正常情况，仅显示剩余数量
                displayInfo = QString("%1: 剩余%2张")
                    .arg(rankName)
                    .arg(otherPlayersCards[rank]);
            }
            
            ui->listWidgetRemaining->addItem(displayInfo);
        }
    }
    
    // 显示初始化时AI手牌情况的调试信息
    qDebug() << "=== AI手牌情况 ===";
    for (size_t i = 1; i < players.size(); ++i) {
        const auto& aiCards = players[i]->getHand().getAllCards();
        qDebug() << "AI" << i << "总牌数:" << aiCards.size();
        
        // 统计每种点数的牌
        std::map<Rank, int> aiCardsByRank;
        for (const Card& c : aiCards) {
            aiCardsByRank[c.getRank()]++;
        }
        
        // 显示各点数牌的数量
        for (int r = TWO; r <= BIG_JOKER; ++r) {
            Rank rank = static_cast<Rank>(r);
            if (aiCardsByRank[rank] > 0) {
                QString rankName;
                switch (rank) {
                    case ACE: rankName = "A"; break;
                    case KING: rankName = "K"; break;
                    case QUEEN: rankName = "Q"; break;
                    case JACK: rankName = "J"; break;
                    case TEN: rankName = "10"; break;
                    case NINE: rankName = "9"; break;
                    case EIGHT: rankName = "8"; break;
                    case SEVEN: rankName = "7"; break;
                    case SIX: rankName = "6"; break;
                    case FIVE: rankName = "5"; break;
                    case FOUR: rankName = "4"; break;
                    case THREE: rankName = "3"; break;
                    case TWO: rankName = "2"; break;
                    case LITTLE_JOKER: rankName = "小王"; break;
                    case BIG_JOKER: rankName = "大王"; break;
                    default: rankName = QString::number(rank); break;
                }
                qDebug() << "AI" << i << "的" << rankName << "牌数量:" << aiCardsByRank[rank];
            }
        }
    }
}

void MainWindow::updateMultiplierDisplay() {
    // 重新计算当前倍数
    gameMultiplier = 1;
    
    // 遍历所有历史出牌记录
    for (const auto& history : playHistory) {
        // 跳过空牌组（表示玩家选择了跳过）
        if (history.empty()) {
            continue;
        }
        
        // 检查是否为炸弹
        if (history.size() >= 4) {
            // 判断是否所有牌点数相同（炸弹）
            bool isBomb = true;
            Rank firstRank = history[0].getRank();
            for (size_t i = 1; i < history.size(); ++i) {
                if (history[i].getRank() != firstRank) {
                    isBomb = false;
                    break;
                }
            }
            
            if (isBomb) {
                // 根据炸弹大小增加倍数
                if (history.size() == 4) {
                    // 四炸，倍数×2
                    gameMultiplier *= 2;
                } else if (history.size() == 5) {
                    // 五炸，倍数×2
                    gameMultiplier *= 2;
                } else if (history.size() == 6) {
                    // 六炸，倍数×3
                    gameMultiplier *= 3;
                } else if (history.size() == 7) {
                    // 七炸，倍数×4
                    gameMultiplier *= 4;
                } else if (history.size() == 8) {
                    // 八炸，倍数×5
                    gameMultiplier *= 5;
                }
            }
        }
        
        // 检查是否为天王炸（两大王+两小王）
        if (history.size() == 4) {
            int bigJokerCount = 0;
            int littleJokerCount = 0;
            
            for (const Card& card : history) {
                if (card.getRank() == BIG_JOKER) {
                    bigJokerCount++;
                } else if (card.getRank() == LITTLE_JOKER) {
                    littleJokerCount++;
                }
            }
            
            if (bigJokerCount == 2 && littleJokerCount == 2) {
                // 天王炸，倍数×10
                gameMultiplier *= 10;
            }
        }
        
        // 检查是否为同花顺
        if (history.size() >= 5) {
            bool isStraightFlush = true;
            
            // 检查是否同花
            Suit firstSuit = history[0].getSuit();
            for (size_t i = 1; i < history.size(); ++i) {
                if (history[i].getSuit() != firstSuit || firstSuit == JOKER) {
                    isStraightFlush = false;
                    break;
                }
            }
            
            // 如果同花，检查是否顺子
            if (isStraightFlush) {
                // 提取点数
                std::vector<int> ranks;
                for (const Card& card : history) {
                    ranks.push_back(static_cast<int>(card.getRank()));
                }
                
                // 排序
                std::sort(ranks.begin(), ranks.end());
                
                // 检查是否连续
                for (size_t i = 1; i < ranks.size(); ++i) {
                    if (ranks[i] != ranks[i-1] + 1) {
                        isStraightFlush = false;
                        break;
                    }
                }
                
                if (isStraightFlush) {
                    // 同花顺，倍数×3
                    gameMultiplier *= 3;
                }
            }
        }
    }
    
    // 获取当前级别
    Rank currentLevel = game ? game->getCurrentLevel() : Rank::TWO;
    QString levelName;
    
    switch (currentLevel) {
        case TWO: levelName = "2"; break;
        case THREE: levelName = "3"; break;
        case FOUR: levelName = "4"; break;
        case FIVE: levelName = "5"; break;
        case SIX: levelName = "6"; break;
        case SEVEN: levelName = "7"; break;
        case EIGHT: levelName = "8"; break;
        case NINE: levelName = "9"; break;
        case TEN: levelName = "10"; break;
        case JACK: levelName = "J"; break;
        case QUEEN: levelName = "Q"; break;
        case KING: levelName = "K"; break;
        case ACE: levelName = "A"; break;
        case LITTLE_JOKER: levelName = "小王"; break;
        case BIG_JOKER: levelName = "大王"; break;
        default: levelName = QString::number(static_cast<int>(currentLevel)); break;
    }
    
    // 更新显示：同时显示倍数和当前级别
    ui->labelMultiplier->setText(QString("当前倍数：%1  |  当前级别：%2")
                                .arg(gameMultiplier)
                                .arg(levelName));
}

void MainWindow::updateRankDisplay() {
    // 如果没有设置显示排行榜，则隐藏排行榜区域并返回
    if (!showRankings) {
        ui->listWidgetRank->clear();
        // 添加提示信息
        QListWidgetItem* item = new QListWidgetItem("游戏进行中，排行榜暂不可见");
        item->setTextAlignment(Qt::AlignCenter);
        ui->listWidgetRank->addItem(item);
        return;
    }
    
    ui->listWidgetRank->clear();
    auto players = game->getPlayers();
    
    // 按照玩家级别（currentLevel）排序显示
    std::vector<std::pair<int, int>> playerLevels; // <玩家索引, 级别>
    
    for (size_t i = 0; i < players.size(); ++i) {
        playerLevels.push_back({static_cast<int>(i), players[i]->getCurrentLevel()});
    }
    
    // 根据级别从高到低排序
    // 修正：2是最小的级别，级别数字越大，牌值越大
    std::sort(playerLevels.begin(), playerLevels.end(), 
        [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second > b.second; // 级别越高，值越大，排序越靠前
        });
    
    // 显示排序后的玩家
    for (size_t i = 0; i < playerLevels.size(); ++i) {
        int playerIndex = playerLevels[i].first;
        int level = playerLevels[i].second;
        
        // 添加队伍信息（如果启用团队模式）
        QString teamInfo = "";
        if (teamModeEnabled) {
            int team = game->getTeam(playerIndex);
            teamInfo = QString(" [队伍%1]").arg(team + 1);
        }
        
        // 区分人类玩家和AI玩家
        QString playerLabel;
        if (playerIndex == 0) {
            playerLabel = QString("玩家%1").arg(playerIndex + 1);
        } else {
            playerLabel = QString("AI %1").arg(playerIndex);
        }
        
        // 显示玩家的级别
        QString levelName;
        switch (level) {
            // 掼蛋中 2是最小的，依次递增
            case TWO: levelName = "2 (最小)"; break;
            case THREE: levelName = "3"; break;
            case FOUR: levelName = "4"; break;
            case FIVE: levelName = "5"; break;
            case SIX: levelName = "6"; break;
            case SEVEN: levelName = "7"; break;
            case EIGHT: levelName = "8"; break;
            case NINE: levelName = "9"; break;
            case TEN: levelName = "10"; break;
            case JACK: levelName = "J"; break;
            case QUEEN: levelName = "Q"; break;
            case KING: levelName = "K"; break;
            case ACE: levelName = "A"; break;
            case LITTLE_JOKER: levelName = "小王"; break;
            case BIG_JOKER: levelName = "大王 (最大)"; break;
            default: levelName = QString::number(level); break;
        }
        
        ui->listWidgetRank->addItem(QString("%1: 级别 %2%3").arg(playerLabel).arg(levelName).arg(teamInfo));
    }
}

// 显示回合结束后的排行榜
void MainWindow::showEndOfRoundRanking() {
    showRankings = true;
    updateRankDisplay();
}

// 更新回合剩余时间
void MainWindow::updateRemainingTime() {
    remainingTime--;
    if (remainingTime >= 0) {
        ui->labelHint->setText(QString("当前轮到玩家: %1 (剩余时间: %2秒)")
                              .arg(currentPlayerIndex + 1)
                              .arg(remainingTime));
    } else {
        // 时间到，自动跳过
        turnTimer->stop();
        if (currentPlayerIndex == 0) {
            onPassButtonClicked();
        }
    }
}

// 设置按钮点击事件处理
void MainWindow::onSettingsClicked() {
    // 创建设置对话框
    QDialog settingsDialog(this);
    settingsDialog.setWindowTitle("游戏参数设置");
    settingsDialog.setMinimumWidth(350);
    settingsDialog.setStyleSheet("background-color: #2e8b57; color: white;");
    
    QVBoxLayout* layout = new QVBoxLayout(&settingsDialog);
    
    // 出牌时间限制设置
    QSpinBox* timeSpinBox = new QSpinBox(&settingsDialog);
    timeSpinBox->setMinimum(10);
    timeSpinBox->setMaximum(120);
    timeSpinBox->setValue(turnTimeLimit);
    timeSpinBox->setSuffix(" 秒");
    timeSpinBox->setStyleSheet("QSpinBox { color: black; background-color: white; }");
    
    // 音量设置
    QSlider* volumeSlider = new QSlider(Qt::Horizontal, &settingsDialog);
    volumeSlider->setMinimum(0);
    volumeSlider->setMaximum(100);
    volumeSlider->setValue(static_cast<int>(soundVolume * 100));
    volumeSlider->setStyleSheet("QSlider::groove:horizontal { background: white; height: 10px; }"
                               "QSlider::handle:horizontal { background: #f44336; width: 20px; margin: -6px 0; border-radius: 10px; }");
    
    // 团队模式设置
    QCheckBox* teamModeCheckBox = new QCheckBox("启用团队模式", &settingsDialog);
    teamModeCheckBox->setChecked(teamModeEnabled);
    teamModeCheckBox->setStyleSheet("QCheckBox { color: white; }");
    
    // 创建表单布局
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setLabelAlignment(Qt::AlignRight);
    formLayout->addRow("出牌时间限制:", timeSpinBox);
    formLayout->addRow("背景音乐音量:", volumeSlider);
    formLayout->addRow("", teamModeCheckBox);
    
    layout->addLayout(formLayout);
    
    // 添加确定和取消按钮
    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttonBox->setStyleSheet("QPushButton { background-color: white; color: black; padding: 5px 15px; }");
    layout->addWidget(buttonBox);
    
    connect(buttonBox, &QDialogButtonBox::accepted, &settingsDialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &settingsDialog, &QDialog::reject);
    
    // 实时连接音量滑块
    connect(volumeSlider, &QSlider::valueChanged, [=](int value) {
        if (soundPlayer && soundPlayer->audioOutput()) {
            float vol = static_cast<float>(value) / 100.0f;
            soundPlayer->audioOutput()->setVolume(vol);
        }
    });
    
    // 如果用户点击确定，保存设置
    if (settingsDialog.exec() == QDialog::Accepted) {
        turnTimeLimit = timeSpinBox->value();
        soundVolume = static_cast<float>(volumeSlider->value()) / 100.0f;
        teamModeEnabled = teamModeCheckBox->isChecked();
        
        // 更新音量设置
        if (soundPlayer && soundPlayer->audioOutput()) {
            soundPlayer->audioOutput()->setVolume(soundVolume);
        }
        
        // 如果人类玩家回合正在进行，更新计时器
        if (currentPlayerIndex == 0 && turnTimer && turnTimer->isActive()) {
            turnTimer->stop();
            remainingTime = turnTimeLimit;
            updateRemainingTime();
            turnTimer->start(1000);
        }
        
        // 保存设置到文件
        saveSettings();
        
        // 更新界面以反映团队模式变化
        updateRankDisplay();
        
        QMessageBox::information(this, "设置已保存", "游戏设置已成功保存！");
    }
}

// 从文件加载设置
void MainWindow::loadSettings() {
    QSettings settings("GuanDanGame", "Settings");
    
    // 设置默认值
    turnTimeLimit = 30;    // 默认30秒
    soundVolume = 0.3;     // 默认音量30%
    teamModeEnabled = true; // 默认启用团队模式
    
    // 加载保存的设置
    if (settings.contains("TurnTimeLimit")) {
        turnTimeLimit = settings.value("TurnTimeLimit").toInt();
    }
    if (settings.contains("SoundVolume")) {
        soundVolume = settings.value("SoundVolume").toFloat();
    }
    if (settings.contains("TeamModeEnabled")) {
        teamModeEnabled = settings.value("TeamModeEnabled").toBool();
    }
    
    qDebug() << "设置已加载: 出牌时间=" << turnTimeLimit << "音量=" << soundVolume << "团队模式=" << teamModeEnabled;
}

// 保存设置到文件
void MainWindow::saveSettings() {
    QSettings settings("GuanDanGame", "Settings");
    settings.setValue("TurnTimeLimit", turnTimeLimit);
    settings.setValue("SoundVolume", soundVolume);
    settings.setValue("TeamModeEnabled", teamModeEnabled);
    
    // 强制同步保存到磁盘
    settings.sync();
    qDebug() << "设置已保存: 出牌时间=" << turnTimeLimit << "音量=" << soundVolume << "团队模式=" << teamModeEnabled;
}

// 实现进贡卡牌选择的槽函数
void MainWindow::onTributeCardSelected(QListWidgetItem* item) {
    if (!item) return;
    
    // 获取选中的牌
    QVariant v = item->data(Qt::UserRole);
    if (!v.isValid() || !v.canConvert<Card>()) {
        return;
    }
    
    Card selectedCard = v.value<Card>();
    
    // 确保选择的不是级牌和红桃级牌
    if (selectedCard.getRank() == game->getCurrentLevel() && 
        selectedCard.getSuit() == HEART) {
        QMessageBox::warning(this, tr("进贡错误"), 
            tr("不能选择红桃级牌进贡！"));
        return;
    }
    
    // 显示选中的牌信息
    QMessageBox::information(this, "进贡",
        QString("你选择了 %1 作为进贡").arg(getCardDisplayName(selectedCard)));
    
    // 从玩家手中移除该牌
    player->getHand().removeCards({selectedCard});
    
    // 找到接收者并将牌添加到他的手中
    if (!pendingTributePairs.empty()) {
        for (const auto& pair : pendingTributePairs) {
            if (pair.first == 0) { // 玩家是进贡者
                int taker = pair.second;
                game->getPlayers()[taker]->getHand().addCard(selectedCard);
            }
        }
    }
    
    updateHandDisplay();
    
    // 如果玩家是头游，等待接收还牌
    for (const auto& pair : pendingTributePairs) {
        if (pair.second == 0) { // 玩家是接收者
            int giver = pair.first;
            showReturnCardDialog(giver);
        }
    }
    
    // 标记进贡完成
    tributeCompleted = true;
}

// 实现还牌卡牌选择的槽函数
void MainWindow::onReturnCardSelected(QListWidgetItem* item) {
    if (!item) return;
    
    // 获取选中的牌
    QVariant v = item->data(Qt::UserRole);
    if (!v.isValid() || !v.canConvert<Card>()) {
        return;
    }
    
    Card selectedCard = v.value<Card>();
    
    // 显示选中的牌信息
    QMessageBox::information(this, tr("还牌"),
        tr("你选择了 %1 作为还牌").arg(getCardDisplayName(selectedCard)));
    
    // 从玩家手中移除该牌
    player->getHand().removeCards({selectedCard});
    
    // 找到接收者并将牌添加到他的手中
    int receiverId = -1;
    for (const auto& pair : pendingTributePairs) {
        if (pair.second == 0) { // 玩家是接收者
            receiverId = pair.first;
            break;
        }
    }
    
    if (receiverId != -1) {
        game->getPlayers()[receiverId]->getHand().addCard(selectedCard);
    }
    
    updateHandDisplay();
}

// 处理团队胜利的进贡逻辑
void MainWindow::handleTributeForTeamWin() {
    qDebug() << "执行进贡处理 tributeCompleted=" << tributeCompleted 
             << " roundNumber=" << game->getRoundNumber() 
             << " needsTribute=" << game->needsTribute();
    
    // 如果已完成进贡或第一局，不再处理
    if (tributeCompleted || game->getRoundNumber() <= 1) {
        tributeCompleted = true; // 确保标记为已完成
        return;
    }
    
    // 获取所有进贡对
    pendingTributePairs = game->getAllTributePairs();
    
    // 如果没有进贡对，说明不需要进贡
    if (pendingTributePairs.empty()) {
        qDebug() << "没有进贡对，跳过进贡";
        tributeCompleted = true;
        return;
    }
    
    // 检查是否满足抗贡条件
    if (game->canResistTribute()) {
        qDebug() << "满足抗贡条件，显示抗贡对话框";
        showResistTributeDialog();
        tributeCompleted = true;
        resistTribute = true;
        return;
    }
    
    // 打印进贡对信息
    qDebug() << "进贡对数量: " << pendingTributePairs.size();
    for (const auto& pair : pendingTributePairs) {
        qDebug() << "进贡: 玩家" << pair.first << " -> 玩家" << pair.second;
    }
    
    // 遍历所有进贡对，处理进贡逻辑
    for (const auto& tributePair : pendingTributePairs) {
        int giver = tributePair.first;
        int taker = tributePair.second;
        
        qDebug() << "处理进贡: 玩家" << giver << " -> 玩家" << taker;
        
        // 如果进贡者是人类玩家，显示进贡对话框
        if (giver == 0) {
            qDebug() << "人类玩家需要进贡，显示进贡对话框";
            QTimer::singleShot(100, this, [this]() {
                showTributeDialog();
            });
            break;
        } else {
            // AI进贡：自动选择最大的非级牌
            Card highestCard = game->getHighestNonLevelCard(giver);
            if (highestCard.getRank() != UNKNOWN) {
                qDebug() << "AI" << giver << "进贡牌: " << highestCard.getRank() << "-" << highestCard.getSuit();
                
                // 从AI手中移除该牌
                game->getPlayers()[giver]->getHand().removeCards({highestCard});
                
                // 将牌添加到接收者手中
                game->getPlayers()[taker]->getHand().addCard(highestCard);
                
                // 如果接收者是人类玩家，显示获得牌的消息
                if (taker == 0) {
                    QMessageBox::information(this, tr("收到贡牌"), 
                        tr("你从AI %1 收到了贡牌: %2").arg(giver).arg(getCardDisplayName(highestCard)));
                    
                    // 更新人类玩家手牌显示
                    playerHand = player->getHand();
                    updateHandDisplay();
                    
                    // 显示还牌对话框
                    QTimer::singleShot(200, this, [this, giver]() {
                        showReturnCardDialog(giver);
                    });
                } else if (taker != 0 && giver != 0) {
                    // AI之间的进贡和还牌
                    // AI自动还牌 - 选择一张随机牌
                    const auto& takerCards = game->getPlayers()[taker]->getHand().getAllCards();
                    if (!takerCards.empty()) {
                        int randomIndex = rand() % takerCards.size();
                        Card returnCard = takerCards[randomIndex];
                        
                        // 从接收者手中移除该牌
                        game->getPlayers()[taker]->getHand().removeCards({returnCard});
                        
                        // 将牌添加到进贡者手中
                        game->getPlayers()[giver]->getHand().addCard(returnCard);
                        
                        qDebug() << "AI" << taker << "还牌给AI" << giver << ": " 
                                << returnCard.getRank() << "-" << returnCard.getSuit();
                    }
                }
            } else {
                qDebug() << "AI" << giver << "没有找到合适的进贡牌";
            }
        }
    }
    
    // 进贡完成后的UI更新
    updateRemainingDisplay();
    updateHandDisplay();
}

// 显示抗贡对话框
void MainWindow::showResistTributeDialog() {
    // 创建抗贡对话框
    QDialog resistDialog(this);
    resistDialog.setWindowTitle(tr("抗贡"));
    resistDialog.setMinimumWidth(400);
    
    QVBoxLayout* layout = new QVBoxLayout(&resistDialog);
    
    // 判断是双下还是非双下情况
    bool isDoubleDown = false;
    if (game->getFinishOrder().size() >= 3) {
        int lastPlayer = game->getFinishOrder().back();
        int thirdPlayer = game->getFinishOrder()[game->getFinishOrder().size() - 2];
        isDoubleDown = (game->getTeam(lastPlayer) == game->getTeam(thirdPlayer));
    }
    
    // 设置抗贡对话框的内容
    QString message;
    if (isDoubleDown) {
        message = tr("你方玩家拥有两张大王，可以抗贡！");
    } else {
        message = tr("你拥有两张大王，可以抗贡！");
    }
    
    QLabel* label = new QLabel(message, &resistDialog);
    layout->addWidget(label);
    
    // 显示大王牌图片
    QListWidget* cardList = new QListWidget(&resistDialog);
    cardList->setViewMode(QListView::IconMode);
    cardList->setIconSize(QSize(100, 150));
    cardList->setMinimumHeight(180);
    layout->addWidget(cardList);
    
    // 获取玩家的大王牌
    const std::vector<Card>& playerCards = player->getHand().getAllCards();
    for (const Card& card : playerCards) {
        if (card.getRank() == BIG_JOKER) {
            QListWidgetItem* item = new QListWidgetItem;
            item->setIcon(QIcon(getCardImagePath(card)));
            cardList->addItem(item);
        }
    }
    
    // 如果是双下情况，还需要显示队友的大王牌
    if (isDoubleDown) {
        int teamMate = -1;
        for (int i = 1; i < 4; i++) {
            if (game->getTeam(i) == game->getTeam(0)) {
                teamMate = i;
                break;
            }
        }
        
        if (teamMate != -1) {
            QLabel* teamLabel = new QLabel(tr("队友 (AI %1) 的大王:").arg(teamMate), &resistDialog);
            layout->addWidget(teamLabel);
            
            QListWidget* teamCardList = new QListWidget(&resistDialog);
            teamCardList->setViewMode(QListView::IconMode);
            teamCardList->setIconSize(QSize(100, 150));
            teamCardList->setMinimumHeight(180);
            layout->addWidget(teamCardList);
            
            const std::vector<Card>& teamCards = game->getPlayers()[teamMate]->getHand().getAllCards();
            for (const Card& card : teamCards) {
                if (card.getRank() == BIG_JOKER) {
                    QListWidgetItem* item = new QListWidgetItem;
                    item->setIcon(QIcon(getCardImagePath(card)));
                    teamCardList->addItem(item);
                }
            }
        }
    }
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
    layout->addWidget(buttonBox);
    
    connect(buttonBox, &QDialogButtonBox::accepted, &resistDialog, &QDialog::accept);
    
    resistDialog.exec();
}

// 显示还牌对话框
void MainWindow::showReturnCardDialog(int receiverId) {
    // Clear any previous selection
    selectedCards.clear();
    
    // Create a return card dialog window
    QDialog returnDialog(this);
    returnDialog.setWindowTitle(tr("还牌"));
    returnDialog.setMinimumWidth(400);
    
    QVBoxLayout* layout = new QVBoxLayout(&returnDialog);
    QLabel* label = new QLabel(tr("请选择一张牌还给AI %1").arg(receiverId), &returnDialog);
    layout->addWidget(label);
    
    QListWidget* cardList = new QListWidget(&returnDialog);
    cardList->setViewMode(QListView::IconMode);
    cardList->setIconSize(QSize(100, 150));
    cardList->setMinimumHeight(180);
    layout->addWidget(cardList);
    
    // Populate the list with the player's cards
    for (const Card& card : player->getHand().getAllCards()) {
        QListWidgetItem* item = new QListWidgetItem;
        item->setText(getCardDisplayName(card));
        item->setData(Qt::UserRole, QVariant::fromValue(card));
        item->setIcon(QIcon(getCardImagePath(card)));
        cardList->addItem(item);
    }
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttonBox);
    
    connect(buttonBox, &QDialogButtonBox::accepted, &returnDialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &returnDialog, &QDialog::reject);
    
    // Show the dialog
    if (returnDialog.exec() == QDialog::Accepted && cardList->currentItem()) {
        QVariant v = cardList->currentItem()->data(Qt::UserRole);
        if (v.isValid() && v.canConvert<Card>()) {
            onReturnCardSelected(cardList->currentItem());
        }
    }
}

// Implementation for the showTributeDialog function
void MainWindow::showTributeDialog() {
    // Clear any previous selection
    selectedCards.clear();
    
    // Create a simple tribute dialog window instead of using UI elements that don't exist
    QDialog tributeDialog(this);
    tributeDialog.setWindowTitle(tr("进贡"));
    tributeDialog.setMinimumWidth(400);
    
    QVBoxLayout* layout = new QVBoxLayout(&tributeDialog);
    QLabel* label = new QLabel(tr("请选择一张牌进贡给对家(不能选择红桃级牌)"), &tributeDialog);
    layout->addWidget(label);
    
    QListWidget* cardList = new QListWidget(&tributeDialog);
    cardList->setViewMode(QListView::IconMode);
    cardList->setIconSize(QSize(100, 150));
    cardList->setMinimumHeight(180);
    layout->addWidget(cardList);
    
    // 获取玩家手牌中除红桃级牌外最大的牌
    Card highestCard = game->getHighestNonLevelCard(0);
    bool hasValidCard = (highestCard.getRank() != UNKNOWN);
    
    // Populate the list with the player's cards
    std::vector<Card> validCards;
    for (const Card& card : player->getHand().getAllCards()) {
        // 排除红桃级牌
        if (!(card.getRank() == game->getCurrentLevel() && card.getSuit() == HEART)) {
            QListWidgetItem* item = new QListWidgetItem;
            item->setText(getCardDisplayName(card));
            item->setData(Qt::UserRole, QVariant::fromValue(card));
            item->setIcon(QIcon(getCardImagePath(card)));
            
            // 高亮最大牌
            if (hasValidCard && card == highestCard) {
                item->setBackground(QBrush(QColor(255, 255, 0, 100))); // 黄色高亮
                item->setSelected(true);
                cardList->setCurrentItem(item);
            }
            
            cardList->addItem(item);
            validCards.push_back(card);
        }
    }
    
    // 如果没有有效的牌，显示提示并禁用确定按钮
    if (validCards.empty()) {
        QLabel* noCardLabel = new QLabel(tr("你没有可以进贡的牌！"), &tributeDialog);
        noCardLabel->setStyleSheet("color: red;");
        layout->addWidget(noCardLabel);
    }
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttonBox);
    
    if (validCards.empty()) {
        buttonBox->button(QDialogButtonBox::Ok)->setEnabled(false);
    }
    
    connect(buttonBox, &QDialogButtonBox::accepted, &tributeDialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &tributeDialog, &QDialog::reject);
    
    // Show the dialog
    if (tributeDialog.exec() == QDialog::Accepted && cardList->currentItem()) {
        QVariant v = cardList->currentItem()->data(Qt::UserRole);
        if (v.isValid() && v.canConvert<Card>()) {
            onTributeCardSelected(cardList->currentItem());
        }
    }
}

// 析构函数
MainWindow::~MainWindow() {
    // 停止背景音乐
    if (soundPlayer) {
        soundPlayer->stop();
    }
    
    // 停止计时器
    if (turnTimer) {
        turnTimer->stop();
    }
    
    // 保存设置
    saveSettings();
    
    delete ui;
    if (player) delete player;
    if (game) delete game;
}

// Implementation for the handlePlayerFinished function
void MainWindow::handlePlayerFinished(int playerIndex) {
    // Check if the player has finished their cards
    if (game->getPlayers()[playerIndex]->getHand().getAllCards().empty()) {
        // 启用排行榜显示
        showRankings = true;
        
        // If team mode is enabled, check for team victory
        if (teamModeEnabled) {
            // Check if both players in a team have finished (empty hands)
            int teamIndex = game->getTeam(playerIndex);
            bool teamHasWon = true;
            
            for (int i = 0; i < 4; i++) {
                if (game->getTeam(i) == teamIndex && !game->getPlayers()[i]->getHand().getAllCards().empty()) {
                    teamHasWon = false;
                    break;
                }
            }
            
            if (teamHasWon) {
                // Create vector of winning team indices
                std::vector<int> winningTeam;
                for (int i = 0; i < 4; i++) {
                    if (game->getTeam(i) == teamIndex) {
                        winningTeam.push_back(i);
                    }
                }
                
                // Show team victory dialog (which will handle game restart)
                showTeamVictoryDialog(winningTeam);
                
                // Handle tribute logic for team win
                handleTributeForTeamWin();
                return; // Exit after handling team victory
            }
        }
        
        // Individual victory, show victory dialog
        showVictoryDialog(playerIndex);
        
        // Reset game state for next round
        isNewRound = true;
        updateRankDisplay();
    }
}

// Implementation for the isValidReturnCard function
bool MainWindow::isValidReturnCard(const Card& card) {
    // Logic to determine if the card is valid for returning
    // This depends on your game rules, but typical checks might include:
    
    // Check if the card's rank is high enough (e.g., must be higher than a certain rank)
    // Use the proper enum value directly instead of Card::Rank::Ten
    if (card.getRank() < TEN) {
        return false;
    }
    
    // Additional checks according to game rules
    // For example, maybe the return card needs to be of the same suit as the tribute card
    
    return true;
}


// Implementation for showVictoryDialog function
void MainWindow::showVictoryDialog(int winnerIndex) {
    QString message;
    if (winnerIndex == 0) {
        message = "恭喜你获胜！";
    } else {
        message = QString("AI %1 获胜！").arg(winnerIndex);
    }
    
    // 显示游戏结束信息
    if (game) {
        // 获取当前级别的牌面值
        Rank currentLevel = game->getCurrentLevel();
        QString levelName;
        
        switch (currentLevel) {
            case TWO: levelName = "2"; break;
            case THREE: levelName = "3"; break;
            case FOUR: levelName = "4"; break;
            case FIVE: levelName = "5"; break;
            case SIX: levelName = "6"; break;
            case SEVEN: levelName = "7"; break;
            case EIGHT: levelName = "8"; break;
            case NINE: levelName = "9"; break;
            case TEN: levelName = "10"; break;
            case JACK: levelName = "J"; break;
            case QUEEN: levelName = "Q"; break;
            case KING: levelName = "K"; break;
            case ACE: levelName = "A"; break;
            case LITTLE_JOKER: levelName = "小王"; break;
            case BIG_JOKER: levelName = "大王"; break;
            default: levelName = QString::number(static_cast<int>(currentLevel)); break;
        }
        
        // 获取完成顺序和队伍信息
        const std::vector<int>& finishOrder = game->getFinishOrder();
        
        // 只显示级别信息，不进行升级(升级已在handleGameEnd中完成)
        message += QString("\n\n当前游戏级别：%1").arg(levelName);
        
        // 只有第二局开始才会进行晋级
        if (game->getRoundNumber() > 1) {
            int firstTeam = game->getTeam(finishOrder[0]);
            int secondTeam = -1;
            if (finishOrder.size() >= 2) {
                secondTeam = game->getTeam(finishOrder[1]);
            }
            
            int thirdTeam = -1;
            int fourthTeam = -1;
            if (finishOrder.size() >= 3) {
                thirdTeam = game->getTeam(finishOrder[2]);
            }
            if (finishOrder.size() >= 4) {
                fourthTeam = game->getTeam(finishOrder[3]);
            }
            
            // 确定升级信息提示
            if (firstTeam == secondTeam) {
                // 一方阵营的两人分别是头游和二游，升3级
                message += "\n\n队伍获得双下，升3级！";
            }
            else if (firstTeam == thirdTeam) {
                // 一方阵营的两人分别是头游和三游，升2级
                message += "\n\n队伍成员获得头游和三游，升2级！";
            }
            else if (firstTeam == fourthTeam) {
                // 一方阵营的两人分别是头游和末游，升1级
                message += "\n\n队伍成员获得头游和末游，升1级！";
            }
            else {
                message += "\n\n没有符合升级条件，级别保持不变。";
            }
            
            // 下一局需要进贡的提示
            tributeCompleted = false;
            resistTribute = false;
            
            if (game->needsTribute()) {
                if (game->canResistTribute()) {
                    message += "\n\n下一局有抗贡条件，可以不进贡。";
                } else {
                    // 检查是否为双下
                    bool isDoubleDown = false;
                    if (finishOrder.size() >= 3) {
                        int lastPlayer = finishOrder.back();
                        int thirdPlayer = finishOrder[finishOrder.size() - 2];
                        isDoubleDown = (game->getTeam(lastPlayer) == game->getTeam(thirdPlayer));
                    }
                    
                    if (isDoubleDown) {
                        message += "\n\n下一局将进行双下进贡。";
                    } else {
                        message += "\n\n下一局需要进贡。";
                    }
                }
            }
        }
        else {
            message += "\n\n第一局结束，下局开始应用晋级规则。";
        }
    }
    
    // 显示排行榜
    showRankings = true;
    updateRankDisplay();
    
    // Add other details like score, rank, etc.
    message += "\n\n点击确定开始新游戏。";
    
    // Store the winner index for the next round
    lastWinnerIndex = winnerIndex;
    
    // 在堆上创建对话框对象
    QMessageBox* victoryBox = new QMessageBox(this);
    victoryBox->setWindowTitle("游戏结束");
    victoryBox->setText(message);
    victoryBox->setIcon(QMessageBox::Information);
    victoryBox->setStandardButtons(QMessageBox::Ok);
    
    // 在对话框关闭时处理结果并删除对话框
    connect(victoryBox, &QMessageBox::finished, [this, victoryBox](int result) {
        if (result == QMessageBox::Ok) {
            // 重置排行榜显示状态
            showRankings = false;
            // 启动新游戏
            QTimer::singleShot(50, this, &MainWindow::onNewGame);
        }
        victoryBox->deleteLater();  // 删除对话框
    });
    
    // 显示对话框
    victoryBox->open();
}

// Implementation for showTeamVictoryDialog function
void MainWindow::showTeamVictoryDialog(const std::vector<int>& winningTeam) {
    if (winningTeam.empty()) return;
    
    // Create player list string
    QString playerList;
    for (size_t i = 0; i < winningTeam.size(); ++i) {
        if (i > 0) playerList += ", ";
        playerList += QString("玩家 %1").arg(winningTeam[i] + 1);
    }
    
    QString message = QString("恭喜队伍获得胜利！\n\n获胜队伍成员：%1\n\n点击确定开始新游戏。").arg(playerList);
    
    QMessageBox teamVictoryBox;
    teamVictoryBox.setWindowTitle("团队胜利");
    teamVictoryBox.setText(message);
    teamVictoryBox.setIcon(QMessageBox::Information);
    teamVictoryBox.setStandardButtons(QMessageBox::Ok);
    
    // Store the last winner index (first player in winning team)
    if (!winningTeam.empty()) {
        lastWinnerIndex = winningTeam[0];
    }
    
    // When dialog is closed, start a new game
    if (teamVictoryBox.exec() == QDialog::Accepted) {
        // 重置排行榜显示状态
        showRankings = false;
        onNewGame();
    }
}
