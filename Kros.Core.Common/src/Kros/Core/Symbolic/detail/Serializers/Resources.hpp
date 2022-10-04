#ifndef Kros_Core_Symbolic_detail_Serializers_Resources_hpp
#define Kros_Core_Symbolic_detail_Serializers_Resources_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include <boost/uuid/uuid.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<boost::uuids::uuid>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static boost::uuids::uuid Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, boost::uuids::uuid obj);
	};
}

#endif
