#include "player.h"

Player::Player(bool human, Rank level)
    : isHuman(human), currentLevel(level) {}

void Player::receiveCard(const Card& card) {
    hand.addCard(card);
}

void Player::setCurrentLevel(Rank newLevel) {
    currentLevel = newLevel;
}

int Player::getCurrentLevel() const {
    return static_cast<int>(currentLevel);
}

Hand& Player::getHand() {
    return hand;
}