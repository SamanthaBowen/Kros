#ifndef Unicorn_Core_RemoteReference_hpp
#define Unicorn_Core_RemoteReference_hpp

#include <cstdint>
#include <iomanip>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	struct RemoteReference
	{
		uint64_t Value;

		RemoteReference() = default;

		constexpr RemoteReference(std::nullptr_t np) :
			Value(0)
		{
		}

		constexpr explicit RemoteReference(uint64_t value) :
			Value(value)
		{
		}

		constexpr bool operator ==(const RemoteReference &rhs) const
		{
			return Value == rhs.Value;
		}

		constexpr bool operator !=(const RemoteReference &rhs) const
		{
			return Value != rhs.Value;
		}

		constexpr bool operator <(const RemoteReference &rhs) const
		{
			return Value < rhs.Value;
		}

		constexpr bool operator >(const RemoteReference &rhs) const
		{
			return Value > rhs.Value;
		}

		constexpr bool operator <=(const RemoteReference &rhs) const
		{
			return Value <= rhs.Value;
		}

		constexpr bool operator >=(const RemoteReference &rhs) const
		{
			return Value >= rhs.Value;
		}

		inline size_t hash_code() const
		{
			return Utils::combined_hash(Value);
		}

		inline Utils::Text::utf8 to_string() const
		{
			std::stringstream s;

			s << "[" <<
				std::setfill('0') << std::setw(16) << std::hex << Value <<
				"]";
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
