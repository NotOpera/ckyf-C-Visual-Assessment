#include "battle.h"
#include "stages.h"
#include "report.h"

namespace abyss {

static void AttakPerformer
(const Unit& good_hunter , Unit& beast)
{
    if ( !good_hunter.Alive() || !beast.Alive() ) return ;

    int damage = good_hunter.Power();
    int true_damage = beast.TakeDamage(damage);

    Attack ( good_hunter.Id() , beast.Id() , true_damage );

    if( !beast.Alive() ) Die( beast.Id() );

} 

// 在这里实现三关的主循环
void RunAllStages()
{
    ArmyManager army;
    
    StageMark(1 ,"腐化前哨");
    
    CreateHeroes(army);
    
    CreateStage1(army); 


    
    
}

}  // namespace abyss
