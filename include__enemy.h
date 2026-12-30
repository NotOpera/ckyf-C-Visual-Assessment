// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

class Enemy : public Unit {
    
    protected: double resist_;

    public:

    Enemy(std::string id , std::string name, int hp, int attack,
         double resist_);

        bool IsHero() const override;

        int TakeDamage(int damage) override;
};

}  // namespace abyss

#endif  // ENEMY_H_
