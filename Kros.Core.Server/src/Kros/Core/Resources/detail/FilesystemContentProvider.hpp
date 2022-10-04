#ifndef Kros_Core_detail_Resources_FilesystemContentProvider_hpp
#define Kros_Core_detail_Resources_FilesystemContentProvider_hpp

#include <memory>
#include "Kros/Core/Resources/ContentProvider.hpp"

namespace Kros::Core
{
	class Domain;
}

namespace Kros::Core::detail
{
	class FilesystemContentProvider :
		public ContentProvider
	{
		friend Domain;
		
		public:
			FilesystemContentProvider() = default;
			
			virtual Utils::error_or<ContentGetAccess> Get(const ContentRequest& request) const override final;
	};
};

#endif
