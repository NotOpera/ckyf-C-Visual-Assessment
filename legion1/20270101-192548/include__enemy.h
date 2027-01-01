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

        int Power() const override;

        int TakeDamage(int damage) override;
};


//stage1
class Goblin : public Enemy
{
    public: 
    explicit Goblin(std::string id);
};

class Archer : public Enemy
{
    public: 
    explicit Archer(std::string id);
};


//stage2

class BoneGuard : public Enemy
{
    public:
    explicit BoneGuard(std::string id);
};

class Skeleton : public Enemy
{
    public:
    explicit Skeleton(std::string id);
};

class Mage : public Enemy
{
    private:

    int mage_turn = 0 ;
    int bone_timer= 0 ;


    public:
    explicit Mage(std::string id);

    void OnTurn(BattleContext& ctx) override;

};

//stage 3
class Dragen : public Enemy
{
    private :
    int dragen_round = 0;
    int power_ = 32;
    bool darksoul = false;

    public :
    void SummonSoul(BattleContext& ctx);

    bool HasSummonSoul() const;

    explicit Dragen(std::string id);

    int Power() const override;

    void StartRound(BattleContext& ctx);
};

class DarkSoul : public Enemy
{
    public:
    explicit DarkSoul(std::string id);
    void OnTurn (BattleContext& ctx) override;
};


}  // namespace abyss

#endif  // ENEMY_H_
