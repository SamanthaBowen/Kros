#ifndef Unicorn_Utils_Id_hpp
#define Unicorn_Utils_Id_hpp

#include <string>
#include <boost/uuid/uuid.hpp>

namespace Unicorn
{
namespace Utils
{

	/*!
		\brief Represents unique identifiers used throughout the entire Unicorn platform.
	*/
	struct Id
	{
		public:
			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			constexpr Id(const boost::uuids::uuid &uuid, const std::string &reverseDomainName) :
				mUuid(uuid), mReverseDomainName(reverseDomainName)
			{
			}

			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			constexpr Id(const boost::uuids::uuid &uuid, std::string &&reverseDomainName) :
				mUuid(uuid), mReverseDomainName(std::move(reverseDomainName))
			{
			}

			/*!
				\return The UUID embedded in this identifier.
			*/
			constexpr boost::uuids::uuid GetUuid() const { return mUuid; }

			/*!
				\return The Reverse Domain Name embedded in this identifier.
			*/
			constexpr std::string GetReverseDomainName() const { return mReverseDomainName; }
		private:
			boost::uuids::uuid mUuid;
			std::string mReverseDomainName;
	};
}
}

#endif
