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

#include "ComputeDimension.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

GLint ComputeDimension::GetMaxWorkGroupCount() const
{
	GLint result;

	OriginalGet(GL_MAX_COMPUTE_WORK_GROUP_COUNT, GLuint(mName), &result);
	return result;
}

GLint ComputeDimension::GetMaxWorkGroupSize() const
{
	GLint result;

	OriginalGet(GL_MAX_COMPUTE_WORK_GROUP_SIZE, GLuint(mName), &result);
	return result;
}
