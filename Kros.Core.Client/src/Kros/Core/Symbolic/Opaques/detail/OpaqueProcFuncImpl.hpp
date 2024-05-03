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
			static OpaqueClass symbolic_type();

			// TODO: OpaqueProcFuncImpl(std::function<Object(const Object&)> other);

			Object ApplyAndInvoke(const Object& argument);
		private:
			OpaqueProcFuncImpl(OpaqueAccess access);
	};
}

#endif
