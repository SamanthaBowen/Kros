#ifndef Kros_Core_MajorVersion_hpp
#define Kros_Core_MajorVersion_hpp

namespace Kros::Core
{
	struct MajorVersion
	{
		uint32_t Major;

		constexpr MajorVersion(uint32_t major);

		constexpr bool operator ==(MajorVersion rhs) const;
		constexpr bool operator !=(MajorVersion rhs) const;
		constexpr bool operator <(MajorVersion rhs) const;
		constexpr bool operator <=(MajorVersion rhs) const;
		// TODO: <=> operator

		constexpr size_t hash_code() const;
	};

	inline constexpr MajorVersion::MajorVersion(uint32_t major) :
		Major(major)
	{
	}

	inline constexpr bool MajorVersion::operator ==(MajorVersion rhs) const
	{
		return Major == rhs.Major;
	}

	inline constexpr bool MajorVersion::operator !=(MajorVersion rhs) const
	{
		return Major != rhs.Major;
	}

	inline constexpr bool MajorVersion::operator <(MajorVersion rhs) const
	{
		return Major < rhs.Major;
	}

	inline constexpr bool MajorVersion::operator <=(MajorVersion rhs) const
	{
		return Major <= rhs.Major;
	}

	inline constexpr size_t MajorVersion::hash_code() const
	{
		return std::hash<uint32_t>()(Major);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::MajorVersion>
	{
		constexpr size_t operator ()(Kros::Core::MajorVersion obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
