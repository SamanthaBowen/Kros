#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp

#include <functional>

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Opaques/ConstructorInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Function.hpp"

namespace Kros::Core
{
	class OpaqueConstructorFuncData;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;
	class OpaqueClassPrivateImpl;
	class OpaqueStubImpl;

	class OpaqueConstructorFuncImpl :
		public Opaque
	{
		friend OpaqueClassImpl;
		friend OpaqueClassPrivateImpl;
		friend OpaqueStubImpl;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;
		private:
			using Implementation = std::function<void (const OpaqueStub& stub, Object arg)>;

			OpaqueClass mConstructedClass;
			ConstructorInfo mInfo;
			Implementation mImplementation;

			OpaqueConstructorFuncImpl(OpaqueClass constructedClass, OpaqueConstructorFuncData data);
			OpaqueConstructorFuncImpl(OpaqueClass class_, OpaqueClass constructedClass, OpaqueConstructorFuncData data);

			const Implementation& GetImplementation() const;
	};

	inline const OpaqueConstructorFuncImpl::Implementation& OpaqueConstructorFuncImpl::GetImplementation() const
	{
		return mImplementation;
	}
}

#endif
