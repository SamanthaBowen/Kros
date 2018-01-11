#include "OpenvrTrackedEntity.hpp"

#include "Unicorn/Xr/Cursor.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Viewers::Openvr;

OpenvrTrackedEntity::OpenvrTrackedEntity(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracked Entity", viewer, index)
{
}

OpenvrTrackedEntity::OpenvrTrackedEntity(const utf8 &name, const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	Entity(name),
	mViewer(viewer),
	mIndex(index)
{
	AddChild(yield_shared(new Cursor()));
}

void OpenvrTrackedEntity::Update()
{
}
