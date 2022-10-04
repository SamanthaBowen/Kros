#ifndef Kros_Core_Resources_ContentGetAccess_hpp
#define Kros_Core_Resources_ContentGetAccess_hpp

#include <istream>
#include <memory>

#include "ContentInfo.hpp"

namespace Kros::Core
{
	class ContentGetAccess
	{
		public:
			ContentGetAccess(ContentInfo info, std::shared_ptr<std::istream> stream);
			
			const ContentInfo& GetInfo() const;
			std::shared_ptr<std::istream> GetStream();
		private:
			ContentInfo mInfo;
			std::shared_ptr<std::istream> mStream;
	};
	
	inline const ContentInfo& ContentGetAccess::GetInfo() const
	{
		return mInfo;
	}
};

#endif
