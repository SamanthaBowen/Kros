#ifndef Unicorn_Utils_Id_hpp
#define Unicorn_Utils_Id_hpp

#include <string>
#include <boost/uuid/uuid.hpp>

#include "Text/utf.hpp"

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
			boost::uuids::uuid Uuid;		//!< The UUID embedded in this identifier.
			Text::utf8 ReverseDomainName;	//!< The Reverse Domain Name embedded in this identifier.

			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			inline Id(const boost::uuids::uuid &uuid, const Text::utf8 &reverseDomainName) :
				Uuid(uuid), ReverseDomainName(reverseDomainName)
			{
			}

			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			inline Id(const boost::uuids::uuid &uuid, Text::utf8 &&reverseDomainName) :
				Uuid(uuid), ReverseDomainName(std::move(reverseDomainName))
			{
			}

			bool operator==(const Id &rhs) const;
			bool operator!=(const Id &rhs) const;
			bool operator<(const Id &rhs) const;
			bool operator>(const Id &rhs) const;
			bool operator<=(const Id &rhs) const;
			bool operator>=(const Id &rhs) const;
	};

	inline bool Id::operator==(const Id &rhs) const
	{
		return (Uuid == rhs.Uuid) && (ReverseDomainName == rhs.ReverseDomainName);
	}

	inline bool Id::operator!=(const Id &rhs) const
	{
		return (Uuid != rhs.Uuid) || (ReverseDomainName != rhs.ReverseDomainName);
	}

	inline bool Id::operator<(const Id &rhs) const
	{
		return (Uuid != rhs.Uuid) ? (Uuid < rhs.Uuid) : (ReverseDomainName < rhs.ReverseDomainName);
	}

	inline bool Id::operator>(const Id &rhs) const
	{
		return (Uuid != rhs.Uuid) ? (Uuid > rhs.Uuid) : (ReverseDomainName > rhs.ReverseDomainName);
	}

	inline bool Id::operator<=(const Id &rhs) const
	{
		return (Uuid != rhs.Uuid) ? (Uuid <= rhs.Uuid) : (ReverseDomainName <= rhs.ReverseDomainName);
	}

	inline bool Id::operator>=(const Id &rhs) const
	{
		return (Uuid != rhs.Uuid) ? (Uuid >= rhs.Uuid) : (ReverseDomainName >= rhs.ReverseDomainName);
	}
}
}

#endif
