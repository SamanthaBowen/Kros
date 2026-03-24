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

#include "ExtensionManager.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::Protocol;

ExtensionManager::ExtensionManager() :
	BigRequests(CreateExtension("BIG-REQUESTS")),
	/* TODO:
		Composite
		DAMAGE
		DPMS
		Double Buffer
		Extended Visual Info
		DRI2
	*/
	GenericEvents(CreateExtension("Generic Event Extension")),
	/* TODO:
		XFIXES
		X Input 1.5
		X Input 2.0
	*/
	Keyboard(CreateExtension("XKEYBOARD")),
	/* TODO:
		MIT-SHM
		RandR
		Record Extension
		Rendering
		Resource
		Security
		Nonrectangular Shape
		Screen Saver
		Sync
		XC-MISC
		XTEST
		Video
	*/
	Glx(CreateExtension("GLX"))
{
}

bool ExtensionManager::TryGetExtension(const latin1 &name, Extension *&out) const
{
	if (mExtensionsByName.count(name))
	{
		out = mExtensionsByName.at(name).get();
		return true;
	}
	else
		return false;
}

Extension *ExtensionManager::CreateExtension(latin1 name)
{
	Extension *extension;

	{
		unique_ptr<Extension> extensionUp
		(
			new Extension(move(name))
		);

		extension = extensionUp.get();
		AddExtension(move(extensionUp));
	}

	return extension;
}

void ExtensionManager::AddExtension(unique_ptr<Extension> extension)
{
	// This binding should be OK since its binding to a member of Extension, not the unique pointer.
	const latin1 &name = extension->GetName();

	mExtensionsByName.emplace(name, move(extension));
}
