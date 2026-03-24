/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Core_Misc_Id_hpp
#define Kros_Core_Misc_Id_hpp

#include <string>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Core
{
	//! \brief Represents unique identifiers used throughout the entire Kros platform.
	struct Id
	{
		public:
			boost::uuids::uuid Uuid;				//!< The UUID embedded in this identifier.
			Utils::Text::utf8 ReverseDomainName;	//!< The Reverse Domain Name embedded in this identifier.

			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			inline Id(const boost::uuids::uuid &uuid, const Utils::Text::utf8 &reverseDomainName) :
				Uuid(uuid), ReverseDomainName(reverseDomainName)
			{
			}

			/*!
				\brief Construct

				\param uuid UUID
				\param reverseDomainName Reverse Domain Name (e.g. "com.example.MyLittleApp")
			*/
			inline Id(const boost::uuids::uuid &uuid, Utils::Text::utf8 &&reverseDomainName) :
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
			Utils::Text::utf8 to_string() const;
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
		return Utils::combined_hash(Uuid, ReverseDomainName);
	}

	inline Utils::Text::utf8 Id::to_string() const
	{
		return "{" + boost::uuids::to_string(Uuid) + ", \"" + ReverseDomainName + "\"}";
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Id>
	{
		size_t operator()(const Kros::Core::Id &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
