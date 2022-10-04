#include "ObjectEncodingType.hpp"

#ifndef Kros_Core_Symbolic_detail_ObjectDataView_hpp
#define Kros_Core_Symbolic_detail_ObjectDataView_hpp

#include <Kros/Utils/array_view.hpp>

#include "ObjectDataExtra.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataView
	{
		ObjectEncodingType Type;
		Utils::array_view<uint8_t> CanonicalEncoded;
		const ObjectDataExtra* Extra;
	};
}

#endif
