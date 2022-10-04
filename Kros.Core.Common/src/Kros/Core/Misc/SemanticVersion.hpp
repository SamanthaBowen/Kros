#ifndef Kros_Core_SemanticVersion_hpp
#define Kros_Core_SemanticVersion_hpp

#include "Branch.hpp"
#include "ApiVersion.hpp"

namespace Kros::Core
{
	struct SemanticVersion
	{
		uint32_t Major;
		uint32_t Minor;
		Branch Branch;
		uint32_t Revision;
		
		constexpr MajorVersion GetMajorVersion() const;
		constexpr ApiVersion GetApiVersion() const;
	};
	
	inline constexpr MajorVersion SemanticVersion::GetMajorVersion() const
	{
		return MajorVersion(Major);
	}
	
	inline constexpr ApiVersion SemanticVersion::GetApiVersion() const
	{
		return ApiVersion(Major, Minor);
	}
}

#endif
