#include "Earth.hpp"

using namespace std;
using namespace Kros::Aux::Geolocation;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;

Earth::Earth()
{
}

void Earth::AddLandmarkImpl(const shared_ptr<MovableEntity> &entity, const Status &status)
{
	AddChild(entity);
	MoveLandmark(entity, status);
}

void Earth::RemoveLandmark(const shared_ptr<MovableEntity> &entity)
{
	RemoveChild(entity);
}

Status Earth::GetLandmarkStatus(const shared_ptr<MovableEntity> &entity) const
{
	if (GetChildren().count(entity.get()))
		return Status(entity->GetPose());
	else
		throw logic_error("Entity is not a landmark of this Earth.");
}

void Earth::MoveLandmark(const shared_ptr<MovableEntity> &entity, const Status &status)
{
	entity->SetPose((const Pose &)(status));
}
