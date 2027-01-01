#include "battle.h"
#include "stages.h"
#include "report.h"

namespace abyss {

// 在这里实现三关的主循环
void RunAllStages()
{
    ArmyManager army;
    
    StageMark(1 ,"腐化前哨");
    
    CreateHeroes(army);
    
    CreateStage1(army); 
    
    
}

}  // namespace abyss
