#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp

#include <functional>

#include "Kros/Core/Symbolic/Object.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate;

	class OpaqueConstructorFunc;
	class OpaqueConstructor;
	class OpaqueConstructorFuncData;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;

	class OpaqueClassPrivateImpl :
		public Opaque
	{
		friend OpaqueClassImpl;
		friend OpaqueClassPrivate<void>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();
		private:
			OpaqueClass mObject;

			OpaqueClassPrivateImpl(OpaqueClass object);
			OpaqueClassPrivateImpl(OpaqueClass class_, OpaqueClass object);

			OpaqueConstructorFunc CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data);
			void ConstructBase(OpaqueConstructor baseConstructor, OpaqueStub stub);
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
