#ifndef Kros_Core_Symbolic_detail_OpaqueProcFuncImpl_hpp
#define Kros_Core_Symbolic_detail_OpaqueProcFuncImpl_hpp

#include <functional>

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Opaque.hpp"

namespace Kros::Core::detail
{
	class OpaqueProcFuncImpl :
		public Opaque
	{
		public:
			OpaqueProcFuncImpl(std::function<Object(const Object&)> implementation);

			Object ApplyAndInvoke(const Object& argument) const;
		private:
			std::function<Object(const Object&)> mImplementation;
	};
}

#endif
