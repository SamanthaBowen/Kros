#ifndef Kros_Core_Runtimes_LowLevel_Architecture_hpp
#define Kros_Core_Runtimes_LowLevel_Architecture_hpp

#include <string>

namespace Kros::Core::LowLevel
{
	enum class Architecture
	{
		Wasm64,
		Wasm32,
		X86_64,
	};

	inline std::string to_string(Architecture obj)
	{
		switch (obj)
		{
			case Architecture::Wasm64:
				return "wasm64";
			case Architecture::Wasm32:
				return "wasm32";
			case Architecture::X86_64:
				return "x86_64";
		}

		throw std::invalid_argument("Invalid enum value.");
	}

	inline constexpr Architecture MakeArchitecture(std::string_view str)
	{
		if (str == "wasm64")
			return Architecture::Wasm64;
		else if (str == "wasm32")
			return Architecture::Wasm32;
		else if (str == "x86_64")
			return Architecture::X86_64;
		else
			throw std::invalid_argument("Unknown enum value string.");
	}
}

#endif
