#include "OpaqueConstructorFuncImpl.hpp"

#include <Kros/Core/Symbolic/Procedure.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>

#include "OpaqueClassImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	OpaqueClass ExportOpaqueClass(OpaqueClass class_)
	{
		OpaqueClassManager::Register<OpaqueConstructorFuncImpl>(class_).detach();
		return class_;
	}
}

OpaqueClass OpaqueConstructorFuncImpl::symbolic_type()
{
	static OpaqueClass sInstance = ExportOpaqueClass(OpaqueClassImpl::GetBootstrappedClasses().OpaqueConstructorFunc);

	return sInstance;
}

OpaqueConstructorFuncImpl::OpaqueConstructorFuncImpl(OpaqueClass constructedClass, OpaqueConstructorFuncData data) :
	OpaqueConstructorFuncImpl(OpaqueConstructorFunc::symbolic_type(), move(constructedClass), move(data))
{
}

OpaqueConstructorFuncImpl::OpaqueConstructorFuncImpl(OpaqueClass class_, OpaqueClass constructedClass, OpaqueConstructorFuncData data) :
	Opaque(move(class_)),
	mConstructedClass(move(constructedClass)),
	mInfo(move(data.Info)),
	mImplementation
	(
		[implementation { move(data.Implementation) }](const OpaqueStub& stub, Object arg)
		{
			object_cast<Procedure>
			(
				object_cast<Function>(implementation(stub))(arg)
			).Invoke();
		}
	)
{
}

ConstructorInfo OpaqueConstructorFuncImpl::GetInfo() const
{
	return mInfo;
}

OpaqueClass OpaqueConstructorFuncImpl::GetConstructedClass() const
{
	return mConstructedClass;
}
