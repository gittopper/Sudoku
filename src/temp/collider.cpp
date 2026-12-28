#include <game/collider.h>
#include <game/objects/gameobjects.h>
#include <math/gamemath.h>

using namespace Math;

namespace Game {
void Collider::visit(IObject& gameobject) {
    scene->visitAll(gameobject);
}
}  // namespace Game
