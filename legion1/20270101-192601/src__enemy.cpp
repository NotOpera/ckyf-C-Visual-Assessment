#include "enemy.h"
#include "report.h"
#include <cmath>
#include <utility>
#include <algorithm>
namespace abyss {



    Enemy::Enemy(std::string id , std::string name, int hp, int attack,
         double resist_): Unit(id, name, hp, attack), 
         resist_(resist_) {}

        bool Enemy::IsHero() const
        {
            return false;
        }

    int Enemy::Power() const 
    {
        return Unit::Power();
    }

    int Enemy::TakeDamage(int damage)
        {
            int hurt = static_cast<int> ( std::floor ( damage * (1.0-resist_) ) );

            return Unit::TakeDamage(hurt);
        }
    
    Goblin::Goblin(std::string id) : Enemy(std::move(id) ,"哥布林" , 55 , 16 , 0.0 ){}

    Archer::Archer(std::string id) : Enemy(std::move(id) ,"骷髅弓箭手" , 40 , 12 , 0.0 ){}

    BoneGuard::BoneGuard(std::string id) : Enemy(std::move(id) ,"骸骨卫士" , 75 , 18 , 0.3 ){}

    Skeleton::Skeleton(std::string id) : Enemy(std::move(id) ,"召唤骷髅" , 35 , 11 , 0.0 ){}

    Mage::Mage(std::string id) : Enemy(std::move(id) ,"深渊法师" , 130 , 15 , 0.0 ){}

    void Mage::OnTurn(BattleContext& ctx) 
    {
        auto alives = ctx.AliveOf(true);

        auto it = std::min_element
        (
            alives.begin() , alives.end() ,
            [](const Unit* const a,const Unit* const b)
            {
                return 
                  (  a->Hp() )
                               <
                  (  b->Hp() );
            }

        );

        if (it != alives.end())
        {
            Unit *healen_one = *it;
            if(healen_one->Hp() < healen_one->MaxHp())
            {
                healen_one->Heal(14);
            }
        }

        ++mage_turn;
        
        if( mage_turn % 3 == 0 )
        {
            auto enemies = ctx.AliveOf(false);


                //count the 骷髅们
                auto count = std::count_if
                (
                    enemies.begin() , enemies.end() ,
                    [](const Unit* enemy)
                    {
                        return dynamic_cast<const Skeleton*>(enemy) != nullptr;
                    }
                );

            
            if( count<5 )
            {
                std::string id = "skel" + std::to_string(++bone_timer);

                auto bone = std::make_shared<Skeleton>(id);

                ctx.SpawnEnemyUnit( std::move(bone) );
            }
                    
        }
    }

    Dragen::Dragen(std::string id) : Enemy( std::move(id) , "深渊巨龙" , 360 , 32 , 0.0 ){}

    int Dragen::Power() const
    {
        return power_;
    }

    void Dragen::StartRound(BattleContext& ctx)
    {
        ++dragen_round;

        if((dragen_round-1)%4 != 0 ) return;

        int vary = ( (dragen_round - 1 ) / 4 ) % 3;

        switch(vary)
        {
            //霜之哀伤
            case 0:
            power_ = 22;
            resist_ = 0.5;
            break;

            //传火啦
            case 1:
            power_ = 48;
            resist_ = 0.0;
            break;

            //钟离假死(岩)
            case 2:
            power_ = 32;
            resist_ = 0.1;
            break;
        }

        auto killer_alives = ctx.AliveOf(true);
        
        auto target = std::max_element
        (
            killer_alives.begin() , killer_alives.end() , 
            [](const Unit* a, const Unit* b)
            {
                return a->Hp() < b->Hp();
            }
        );
        if (target != killer_alives.end())
        {
            ctx.Petrify( (*target)->Id() , 2);
        }
        

    }

    DarkSoul::DarkSoul(std::string id) : Enemy(std::move(id) , "灵魂" , 90 , 28 , 0.3 )
    {}

    void Dragen::SummonSoul(BattleContext& ctx)
    {
        if(darksoul || !Alive() || Hp()>90 ) return;

        darksoul = true;

        Heal( MaxHp() - Hp() );

        auto soul = std::make_shared<DarkSoul>("soul");

        ctx.SpawnEnemyUnit(std::move(soul));
    }

    bool Dragen::HasSummonSoul() const
    {
        return darksoul;
    }

    void DarkSoul::OnTurn(BattleContext& ctx)
    {
        auto heroes = ctx.AliveOf(true);

        for(Unit* hero : heroes)
        {
            //全体打20
            hero-> Unit::TakeDamage(20);

            if(!hero->Alive()) Die(hero->Id());
        }
    }

}  // namespace abyss
