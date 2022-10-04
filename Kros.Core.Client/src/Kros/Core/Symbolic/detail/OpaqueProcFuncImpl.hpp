#ifndef Kros_Core_Symbolic_detail_OpaqueProcFuncImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueProcFuncImpl_hpp

#include <Kros/Core/Symbolic/Object.hpp>

#include "Kros/Core/Symbolic/Opaque.hpp"

namespace Kros::Core::detail
{
	template <typename T> class OpaqueFactoryImpl;
	template <typename T> class Derived;

	class OpaqueProcFuncImpl :
		public virtual Opaque
	{
		friend detail::OpaqueFactoryImpl<OpaqueProcFuncImpl>;
		friend detail::Derived<OpaqueProcFuncImpl>;

		public:
			static OpaqueClass symbolic_type();

			// TODO: OpaqueProcFuncImpl(std::function<Object(const Object&)> other);

			Object ApplyAndInvoke(const Object& argument);
		private:
			OpaqueProcFuncImpl(std::shared_ptr<detail::OpaqueStub> stub);
	};
}

#endif
