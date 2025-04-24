#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Resources_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Resources_hpp

#include <filesystem>
#include <boost/uuid/uuid.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<std::filesystem::path>
	{
		static bool Is(const Object& obj);
		static std::filesystem::path FromObject(const Object &obj);
		static Object ToObject(const std::filesystem::path& obj);
	};

	template <>
	struct ObjectCaster<boost::uuids::uuid>
	{
		static bool Is(const Object& obj);
		static boost::uuids::uuid FromObject(const Object &obj);
		static Object ToObject(const boost::uuids::uuid& obj);
	};
}

#endif
