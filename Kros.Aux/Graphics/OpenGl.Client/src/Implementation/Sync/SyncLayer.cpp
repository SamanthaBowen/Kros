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

#include "SyncLayer.hpp"

#include "Originals/gl_core/Synchronization.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void SyncLayer::Finish()
{
	Originals::gl_core::Finish();
}

void SyncLayer::Flush()
{
	Originals::gl_core::Flush();
}

SyncObject SyncLayer::CreateFenceSync(GLenum condition, GLbitfield flags)
{
	return GetSync(Originals::gl_core::FenceSync(condition, flags));
}

void SyncLayer::DeleteSync(SyncObject sync)
{
	Originals::gl_core::DeleteSync(sync.Pointer);
}
