#ifndef PAIR_H
#define PAIR_H

#include "cardcombination.h"

class Pair : public CardCombination {
public:
    Pair(const std::vector<Card>& cards, Rank level);
    bool operator>(const CardCombination& other) const override;
    bool isValid() const override;
};

#endif // PAIR_H 