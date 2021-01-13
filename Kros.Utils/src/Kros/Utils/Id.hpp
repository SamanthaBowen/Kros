#ifndef Unicorn_Utils_Id_hpp
#define Unicorn_Utils_Id_hpp

#include <string>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>

#include "Hash/hash.hpp"
#include "Text/utf.hpp"

namespace Unicorn::Utils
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

			size_t hash_code() const;

			/*!
				\brief Convert to string.

				\returns A string of the format `"{`UUID`, "`Reverse Domain Name`"}"`.
			*/
			Text::utf8 to_string() const;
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

	inline size_t Id::hash_code() const
	{
		return combined_hash(Uuid, ReverseDomainName);
	}

	inline Text::utf8 Id::to_string() const
	{
		return "{" + boost::uuids::to_string(Uuid) + ", \"" + ReverseDomainName + "\"}";
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Utils::Id>
	{
		size_t operator()(const Unicorn::Utils::Id &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
