#ifndef Kros_Core_Symbolic_detail_ObjectDataMeta_hpp
#define Kros_Core_Symbolic_detail_ObjectDataMeta_hpp

#include <memory>
#include <vector>

#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataMeta
	{
		std::vector<std::shared_ptr<OpaqueStub>> OpaqueStubs;
	};
}

#endif
