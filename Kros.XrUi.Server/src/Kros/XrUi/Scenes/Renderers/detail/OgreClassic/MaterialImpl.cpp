#include "MaterialImpl.hpp"

#include "../../OgreClassicRenderer.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::MaterialImpl::MaterialImpl(shared_ptr<Ogre::Material> material) :
	Material(move(material))
{
}
