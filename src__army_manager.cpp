#include "army_manager.h"

namespace abyss {

void ArmyManager::Add(std::shared_ptr<Unit> member) {members.push_back(std::move(member));}

}  // namespace abyss
