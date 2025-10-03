#include "humanplayer.h"

HumanPlayer::HumanPlayer(Rank level)
    : Player(true, level) {}

std::vector<Card> HumanPlayer::playCards(const std::vector<Card>& lastPlayed) {
    Q_UNUSED(lastPlayed);
    // TODO: 实现GUI交互逻辑
    // 这里需要通过GUI让玩家选择要出的牌
    // 暂时返回空vector，表示不出牌
    return std::vector<Card>();
}
