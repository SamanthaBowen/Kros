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

#include "OpaqueClassPrivateImpl.hpp"

#include <stdexcept>

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructor.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>

#include "OpaqueConstructorFuncImpl.hpp"
#include "OpaqueStubImpl.hpp"
#include "OpaqueClassImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	OpaqueClass ExportOpaqueClass(OpaqueClass class_)
	{
		OpaqueClassManager::Register<OpaqueClassPrivateImpl>(class_).detach();
		return class_;
	}
}

OpaqueClass OpaqueClassPrivateImpl::symbolic_type()
{
	static OpaqueClass sInstance = ExportOpaqueClass(OpaqueClassImpl::GetBootstrappedClasses().OpaqueClassPrivate);

	return sInstance;
}

OpaqueClassPrivateImpl::OpaqueClassPrivateImpl(OpaqueClass object) :
	OpaqueClassPrivateImpl(OpaqueClassPrivate<void>::symbolic_type(), move(object))
{
}

OpaqueClassPrivateImpl::OpaqueClassPrivateImpl(OpaqueClass class_, OpaqueClass object) :
	Opaque(move(class_)),
	mObject(move(object))
{
}

OpaqueConstructorFunc OpaqueClassPrivateImpl::CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data)
{
	return shared_ptr<OpaqueConstructorFuncImpl>(new OpaqueConstructorFuncImpl(mObject, move(data)));
}

void OpaqueClassPrivateImpl::ConstructBase(OpaqueConstructor baseConstructor, OpaqueStub stub)
{
	if (stub.GetClass().SubtypeOf(mObject))
	{
		if (mObject.GetInfo().DirectOpaqueBases.count(baseConstructor.GetConstructedClass()))
			stub.mImpl->ConstructBase(baseConstructor);
		else
			throw invalid_argument("Wrong base class."); // TODO: Essentially an incorrect argument type error.
	}
	else
		throw invalid_argument("Wrong class."); // TODO: Or maybe "ConstructBase" should be a type-protected field, except it's not a field of the actual opaque, but only of the stub?
}
