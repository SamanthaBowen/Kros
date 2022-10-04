#ifndef Kros_Core_ApiVersion_hpp
#define Kros_Core_ApiVersion_hpp

#include "MajorVersion.hpp"

namespace Kros::Core
{
	struct ApiVersion
	{
		uint32_t Major;
		uint32_t Minor;
		
		constexpr MajorVersion GetMajorVersion() const;
	};
	
	inline constexpr MajorVersion ApiVersion::GetMajorVersion() const
	{
		return MajorVersion(Major);
	}
}

#endif
