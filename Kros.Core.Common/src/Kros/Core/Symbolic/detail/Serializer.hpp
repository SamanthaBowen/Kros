#ifndef Kros_Core_Symbolic_detail_Serializer_hpp
#define Kros_Core_Symbolic_detail_Serializer_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Serializers/Base.hpp"
#include "Serializers/Basic.hpp"
#include "Serializers/Collections.hpp"
#include "Serializers/Functions.hpp"
#include "Serializers/Integers.hpp"
#include "Serializers/Structures.hpp"
#include "Serializers/Object.hpp"
#include "Serializers/Reflection.hpp"
#include "Serializers/Resources.hpp"
#include "Serializers/Text.hpp"
#include "Serializers/Types.hpp"
#include "Serializers/Misc.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"

namespace Kros::Core
{
	class FiatDataClass;
}

namespace Kros::Core::detail
{
	class ObjectEncodingType;

	template <>
	struct Serializer<ObjectEncodingType>
	{
		static ObjectEncodingType Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const ObjectEncodingType& obj);
	};
}

#endif
