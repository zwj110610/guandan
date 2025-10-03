#ifndef SINGLE_H
#define SINGLE_H

#include "cardcombination.h"

class Single : public CardCombination {
public:
    Single(const std::vector<Card>& cards, Rank level);
    bool operator>(const CardCombination& other) const override;
    bool isValid() const override;
};

#endif // SINGLE_H 