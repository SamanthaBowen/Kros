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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Site.hpp"

#include "Kros/XrUi/Input/Skeletons/Skeleton.hpp"

using namespace std;
using namespace Kros::Aux::Input;

using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;

Site::Site() :
	mSpaceOrigin(make_shared<SpaceOrigin>())
{
}

Space Site::GetSpace() const
{
	return mSpaceOrigin;
}

shared_ptr<SpaceOrigin> Site::GetSpaceOrigin()
{
	return mSpaceOrigin;
}
