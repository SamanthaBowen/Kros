#ifndef Unicorn_Core_RemoteReference_hpp
#define Unicorn_Core_RemoteReference_hpp

#include <Unicorn/Utils/Hash/hash.hpp>
#include <cstdint>

#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	struct RemoteReference
	{
		uint64_t Domain;
		uint64_t LocalReference;

		RemoteReference() = default;

		constexpr RemoteReference(std::nullptr_t np) :
			Domain(0),
			LocalReference(0)
		{
		}

		constexpr RemoteReference(uint64_t unit, uint64_t localReference) :
			Domain(unit),
			LocalReference(localReference)
		{
		}

		constexpr bool operator ==(const RemoteReference &rhs) const
		{
			return
				(Domain == rhs.Domain) &&
				(LocalReference == rhs.LocalReference);
		}

		constexpr bool operator !=(const RemoteReference &rhs) const
		{
			return
				(Domain != rhs.Domain) ||
				(LocalReference != rhs.LocalReference);
		}

		constexpr bool operator <(const RemoteReference &rhs) const
		{
			return (Domain != rhs.Domain) ? (Domain < rhs.Domain) : (LocalReference < rhs.LocalReference);
		}

		constexpr bool operator >(const RemoteReference &rhs) const
		{
			return (Domain != rhs.Domain) ? (Domain > rhs.Domain) : (LocalReference > rhs.LocalReference);
		}

		constexpr bool operator <=(const RemoteReference &rhs) const
		{
			return (Domain != rhs.Domain) ? (Domain <= rhs.Domain) : (LocalReference <= rhs.LocalReference);
		}

		constexpr bool operator >=(const RemoteReference &rhs) const
		{
			return (Domain != rhs.Domain) ? (Domain >= rhs.Domain) : (LocalReference >= rhs.LocalReference);
		}

		inline size_t hash_code() const
		{
			return Utils::combined_hash(Domain, LocalReference);
		}

		inline Utils::Text::utf8 to_string() const
		{
			std::stringstream s;

			s << "[" << std::hex << Domain << ", " << std::hex << LocalReference << "]";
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
