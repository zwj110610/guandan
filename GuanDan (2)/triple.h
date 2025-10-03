#ifndef TRIPLE_H
#define TRIPLE_H

#include "cardcombination.h"

class Triple : public CardCombination {
public:
    Triple(const std::vector<Card>& cards, Rank level);
    bool operator>(const CardCombination& other) const override;
    bool isValid() const override;
};

#endif // TRIPLE_H 