/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
