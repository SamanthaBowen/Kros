#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Text_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Text_hpp

#include <string>
#include <Kros/Utils/Text/utf.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<char32_t>
	{
		static bool Is(const Object& obj);
		static char32_t FromObject(const Object &obj);
		static Object ToObject(const char32_t& obj);
	};

	template <>
	struct ObjectCaster<Utils::Text::utf8>
	{
		static bool Is(const Object& obj);
		static Utils::Text::utf8 FromObject(const Object &obj);
		static Object ToObject(const Utils::Text::utf8& obj);
	};

	template <>
	struct ObjectCaster<Utils::Text::utf8_view>
	{
		inline static bool Is(const Object& obj)
		{
			return ObjectCaster<Utils::Text::utf8>::Is(obj);
		}

		inline static Object ToObject(Utils::Text::utf8_view obj)
		{
			// TODO: Optimize
			return ObjectCaster<Utils::Text::utf8>::ToObject(obj);
		}
	};

	template <typename T>
	struct ObjectCasterStringImpl
	{
		inline static bool Is(const Object &obj)
		{
			return ObjectCaster<Utils::Text::utf8>::Is(obj);
		}

		inline static T FromObject(const Object &obj)
		{
			return ObjectCaster<Utils::Text::utf8>::FromObject(obj);
		}

		inline static Object ToObject(const Utils::Text::utf8& obj)
		{
			return ObjectCaster<Utils::Text::utf8>::ToObject(obj);
		}
	};

	template <>
	struct ObjectCaster<Utils::Text::utf16> :
		ObjectCasterStringImpl<Utils::Text::utf16>
	{
	};

	template <>
	struct ObjectCaster<Utils::Text::utf32> :
		ObjectCasterStringImpl<Utils::Text::utf32>
	{
	};

	template <>
	struct ObjectCaster<std::u8string> :
		ObjectCasterStringImpl<std::u8string>
	{
	};

	template <>
	struct ObjectCaster<std::u16string> :
		ObjectCasterStringImpl<std::u16string>
	{
	};

	template <>
	struct ObjectCaster<std::u32string> :
		ObjectCasterStringImpl<std::u32string>
	{
	};
}

#endif
