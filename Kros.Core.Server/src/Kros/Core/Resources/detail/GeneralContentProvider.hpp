#ifndef Kros_Core_detail_Resources_GeneralContentProvider_hpp
#define Kros_Core_detail_Resources_GeneralContentProvider_hpp

#include "Kros/Core/Resources/ContentProvider.hpp"

namespace Kros::Core
{
	class Domain;
}

namespace Kros::Core::detail
{
	class GeneralContentProvider :
		public ContentProvider
	{
		friend Domain;
		
		public:
			virtual Utils::error_or<ContentGetAccess> Get(const ContentRequest& request) const override final;
		private:
			const Domain* mDomain;
			
			GeneralContentProvider(const Domain* domain);
	};
};

#endif
