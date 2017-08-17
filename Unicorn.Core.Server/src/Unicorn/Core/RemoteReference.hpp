#ifndef Unicorn_Core_RemoteReference_hpp
#define Unicorn_Core_RemoteReference_hpp

#include <cstdint>
#include <Unicorn/Utils/combined_hash.hpp>

namespace Unicorn
{
namespace Core
{
	struct RemoteReference
	{
		uint64_t Fragment;
		uint64_t LocalReference;

		RemoteReference() = default;

		constexpr RemoteReference(uint64_t fragment, uint64_t localReference) :
			Fragment(fragment),
			LocalReference(localReference)
		{
		}

		constexpr bool operator ==(const RemoteReference &rhs) const
		{
			return
				(Fragment == rhs.Fragment) &&
				(LocalReference == rhs.LocalReference);
		}

		constexpr bool operator !=(const RemoteReference &rhs) const
		{
			return
				(Fragment != rhs.Fragment) ||
				(LocalReference != rhs.LocalReference);
		}

		inline size_t hash_code() const
		{
			return Utils::combined_hash(Fragment, LocalReference);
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
