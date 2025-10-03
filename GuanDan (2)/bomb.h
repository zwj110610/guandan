#ifndef BOMB_H
#define BOMB_H

#include "cardcombination.h"

class Bomb : public CardCombination {
public:
    Bomb(const std::vector<Card>& c, Rank level);
    
    bool operator>(const CardCombination& other) const override;
    bool isValid() const override;
    
private:
    // 获取炸弹的点数
    Rank getBombRank() const;
    
    // 检查是否为王炸（两张大王两张小王）
    bool isKingOfBombs() const;
};

#endif // BOMB_H