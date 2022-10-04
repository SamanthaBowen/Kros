#ifndef Kros_Core_Resources_ContentProvider_hpp
#define Kros_Core_Resources_ContentProvider_hpp

#include <istream>
#include <Kros/Utils/error_or.hpp>

#include "ContentRequest.hpp"
#include "ContentGetAccess.hpp"

namespace Kros::Core
{
	class ContentProvider
	{
		public:
			virtual ~ContentProvider() = default;
			
			virtual Utils::error_or<ContentGetAccess> Get(const ContentRequest& request) const = 0;
	};
};

#endif
