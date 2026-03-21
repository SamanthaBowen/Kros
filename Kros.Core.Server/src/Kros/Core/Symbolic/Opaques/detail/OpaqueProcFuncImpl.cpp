#include "OpaqueProcFuncImpl.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "OpaqueClassImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	OpaqueClass ExportOpaqueClass(OpaqueClass class_)
	{
		OpaqueClassManager::Register<OpaqueProcFuncImpl>(class_).detach();
		return class_;
	}
}

OpaqueClass OpaqueProcFuncImpl::symbolic_type()
{
	static OpaqueClass sInstance = ExportOpaqueClass(OpaqueClassImpl::GetBootstrappedClasses().OpaqueProcFunc);

	return sInstance;
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(function<Object(const Object&)> implementation) :
	OpaqueProcFuncImpl(OpaqueProcFunc::symbolic_type(), move(implementation))
{
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(SelfReferentialTag_t tag, function<Object(OpaqueProc)> selfReferentialImplementation) :
	Opaque(OpaqueProcFunc::symbolic_type()),
	mImplementation
	(
		[this, selfReferentialImplementation=move(selfReferentialImplementation)]
		(const Object& arg)
		{
			return selfReferentialImplementation(OpaqueProcFunc(shared_from_this()).Apply(arg));
		}
	)
{
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(OpaqueStub stub, SelfReferentialTag_t tag, function<Object(OpaqueProc)> selfReferentialImplementation) :
	Opaque(move(stub)),
	mImplementation
	(
		[this, selfReferentialImplementation=move(selfReferentialImplementation)]
		(const Object& arg)
		{
			return selfReferentialImplementation(OpaqueProcFunc(shared_from_this()).Apply(arg));
		}
	)
{
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(OpaqueClass class_, function<Object(const Object&)> implementation) :
	Opaque(move(class_)),
	mImplementation(move(implementation))
{
}

Object OpaqueProcFuncImpl::ApplyAndInvoke(const Object& argument) const
{
	return mImplementation(argument);
}
