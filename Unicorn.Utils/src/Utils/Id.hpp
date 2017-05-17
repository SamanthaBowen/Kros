#ifndef Unicorn_Utils_Id_hpp
#define Unicorn_Utils_Id_hpp

#include <string>
#include <boost/uuid/uuid.hpp>

namespace Unicorn
{
namespace Utils
{
	struct Id
	{
		public:
			inline Id(const boost::uuids::uuid &uuid, const std::string &reverseDomainName) :
				mUuid(uuid), mReverseDomainName(reverseDomainName)
			{
			}

			inline Id(boost::uuids::uuid &&uuid, std::string &&reverseDomainName) :
				mUuid(std::move(uuid)), mReverseDomainName(std::move(reverseDomainName))
			{
			}

			inline const boost::uuids::uuid &GetUuid() const { return mUuid; }
			inline const std::string &GetReverseDomainName() const { return mReverseDomainName; }
		private:
			boost::uuids::uuid mUuid;
			std::string mReverseDomainName;
	};
}
}

#endif
