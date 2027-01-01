// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

void CreateHeroes(ArmyManager& army);

void CreateStage1(ArmyManager& army);
void CreateStage2(ArmyManager& army);
void CreateStage3(ArmyManager& army);
// 在这里声明构造三关的函数

}  // namespace abyss

#endif  // STAGES_H_
