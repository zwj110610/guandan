#ifndef AIPLAYER_H
#define AIPLAYER_H

#include "player.h"
#include "rulechecker.h"

class AIPlayer : public Player {
public:
    AIPlayer(Rank level);

    int getCurrentLevel() const override;
    
    std::vector<Card> playCards(const std::vector<Card>& lastPlayed) override;

private:
    RuleChecker* ruleChecker;
    std::vector<Card> findOptimalPlay(const std::vector<Card>& lastPlayed);
};

#endif // AIPLAYER_H