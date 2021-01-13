#include "MovableEntity.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;

MovableEntity::MovableEntity() :
	MovableEntity("Unnamed Movable Entity")
{
}

MovableEntity::MovableEntity(const utf8 &name) :
	Entity(name)
{
}

MovableEntity::MovableEntity(utf8 &&name) :
	Entity(move(name))
{
}
