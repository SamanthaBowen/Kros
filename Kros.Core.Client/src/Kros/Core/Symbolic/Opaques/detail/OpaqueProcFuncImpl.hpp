#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp

#include <Kros/Core/Symbolic/Object.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core::detail
{
	template <typename T> class OpaqueClassAdaptorImpl;
	template <typename T> class Derived;

	class OpaqueProcFuncImpl :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<OpaqueProcFuncImpl>;
		friend detail::Derived<OpaqueProcFuncImpl>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			OpaqueProcFuncImpl(std::function<Object(const Object&)> implementation);

			bool GetIsThisRuntimeProvided() const;
			Object ApplyAndInvoke(const Object& argument);
		private:
			std::function<Object(const Object&)> mImplementation;

			OpaqueProcFuncImpl(OpaqueAccess access);
	};
}

#endif
