#ifndef Kros_Core_Symbolic_detail_ObjectDataExtra_hpp
#define Kros_Core_Symbolic_detail_ObjectDataExtra_hpp

#include <memory>
#include <vector>

#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataExtra
	{
		std::vector<std::shared_ptr<OpaqueStub>> OpaqueStubs;
	};
}

#endif
