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

#include "GnuLinuxRuntimeFactory.hpp"

#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"
#include "GnuLinuxRuntimeManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

GnuLinuxRuntimeFactory::GnuLinuxRuntimeFactory() :
	RuntimeFactory({ SymbolicTraits<GnuLinuxRuntimeSetup>::GetType() }),
	mManager(GnuLinuxRuntimeManager::GetInstance())
{
}

GnuLinuxRuntimeFactory::~GnuLinuxRuntimeFactory()
{
}

shared_ptr<Runtime> GnuLinuxRuntimeFactory::CreateRuntimeImpl(const RuntimeSetup& obj)
{
	return mManager->CreateRuntime(dynamic_cast<const GnuLinuxRuntimeSetup &>(obj));
}
