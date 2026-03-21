#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp

#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Opaques/ConstructorInfo.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp"

namespace Kros::Core::detail
{
	class OpaqueConcreteConstructor;
	template <typename T> class OpaqueClassAdaptorImpl;
	template <typename T> class Derived;

	class OpaqueConstructorFuncImpl :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<OpaqueConstructorFuncImpl>;
		friend detail::Derived<OpaqueConstructorFuncImpl>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			OpaqueClass GetConstructedClass() const;
			ConstructorInfo GetInfo() const;

			OpaqueAccess CreateInstance(Object argument) const;
		private:
			mutable std::optional<OpaqueClass> mConstructedClassCached;
			mutable std::optional<ConstructorInfo> mInfoCached;

			OpaqueConstructorFuncImpl(OpaqueAccess access);
	};
}

#endif
