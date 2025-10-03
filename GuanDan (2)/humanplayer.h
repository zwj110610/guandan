#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "player.h"
#include<QObject>
class HumanPlayer : public Player {
public:
    HumanPlayer(Rank level);
    int getCurrentLevel() const override { return static_cast<int>(currentLevel); }
    std::vector<Card> playCards(const std::vector<Card>& lastPlayed) override;

private:
    // 这里可以添加GUI相关的成员变量
};

#endif // HUMANPLAYER_H
