#ifndef Unicorn_Core_RemoteReference_hpp
#define Unicorn_Core_RemoteReference_hpp

#include <cstdint>

#include <Unicorn/Utils/combined_hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	struct RemoteReference
	{
		uint64_t Unit;
		uint64_t LocalReference;

		RemoteReference() = default;

		constexpr RemoteReference(uint64_t unit, uint64_t localReference) :
			Unit(unit),
			LocalReference(localReference)
		{
		}

		constexpr bool operator ==(const RemoteReference &rhs) const
		{
			return
				(Unit == rhs.Unit) &&
				(LocalReference == rhs.LocalReference);
		}

		constexpr bool operator !=(const RemoteReference &rhs) const
		{
			return
				(Unit != rhs.Unit) ||
				(LocalReference != rhs.LocalReference);
		}

		inline size_t hash_code() const
		{
			return Utils::combined_hash(Unit, LocalReference);
		}

		inline Utils::Text::utf8 to_string() const
		{
			std::stringstream s;

			s << "[" << std::hex << Unit << ", " << std::hex << LocalReference << "]";
			return s.str();
		}
	};
}
}

namespace std
{
	template<>
	struct hash<Unicorn::Core::RemoteReference>
	{
		std::size_t operator()(const Unicorn::Core::RemoteReference &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
