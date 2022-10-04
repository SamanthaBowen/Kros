#ifndef Kros_Core_Symbolic_detail_Serializers_Functions_hpp
#define Kros_Core_Symbolic_detail_Serializers_Functions_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core
{
	class Lambda;
	struct OpaqueProc;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Lambda>
	{
		static Lambda Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Lambda& obj);
	};

	template <>
	struct Serializer<OpaqueProc>
	{
		static OpaqueProc Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const OpaqueProc& obj);
	};
}

#endif
