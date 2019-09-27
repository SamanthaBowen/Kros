#include "MovableEntity.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr;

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
