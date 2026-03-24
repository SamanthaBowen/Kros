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

#ifndef Kros_Core_Tasks_IntentClass_hpp
#define Kros_Core_Tasks_IntentClass_hpp

#include <memory>
#include <optional>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>

namespace Kros::Core
{
	class IntentClassInfo;
	class ActivityIntentClass;
	class ServiceIntentClass;

	namespace detail
	{
		struct IntentClassImpl;
	}

	namespace Intents
	{
		struct Classes;
	}

	class IntentClass
	{
		friend ActivityIntentClass;
		friend ServiceIntentClass;

		public:
			IntentClass(Symbol name, IntentClassInfo info);
			~IntentClass();

			bool operator ==(const IntentClass& rhs) const;
			bool operator !=(const IntentClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			Symbol GetName() const;
			const IntentClassInfo& GetInfo() const;

			bool SubtypeOf(const IntentClass& type) const;
		private:
			std::shared_ptr<detail::IntentClassImpl> mImpl;
			
			// TODO: Use Impl.
	};

	struct IntentClassInfo
	{
		// TODO: Enforce base to not be null unless this is a special base class (like ActivityIntent).
		std::optional<IntentClass> DirectIntentBase;

		bool operator ==(const IntentClassInfo& rhs) const;
		bool operator !=(const IntentClassInfo& rhs) const;

		size_t hash_code() const;
	};

	class ActivityIntentClass
	{
		friend Intents::Classes;

		public:
			operator IntentClass() const;

			explicit ActivityIntentClass(IntentClass value);

			ActivityIntentClass(Symbol name);
			ActivityIntentClass(Symbol name, ActivityIntentClass directIntentBase);

			bool operator ==(const ActivityIntentClass& rhs) const;
			bool operator !=(const ActivityIntentClass& rhs) const;

			size_t hash_code() const;

			Symbol GetName() const;
			const IntentClassInfo& GetInfo() const;

			bool SubtypeOf(const ActivityIntentClass& type) const;
		private:
			IntentClass mValue;

			ActivityIntentClass(Symbol name, IntentClassInfo info);
	};

	class ServiceIntentClass
	{
		friend Intents::Classes;

		public:
			operator IntentClass() const;

			explicit ServiceIntentClass(IntentClass value);

			ServiceIntentClass(Symbol name);
			ServiceIntentClass(Symbol name, ServiceIntentClass directIntentBase);

			bool operator ==(const ServiceIntentClass& rhs) const;
			bool operator !=(const ServiceIntentClass& rhs) const;

			size_t hash_code() const;

			Symbol GetName() const;
			const IntentClassInfo& GetInfo() const;

			bool SubtypeOf(const ServiceIntentClass& type) const;
		private:
			IntentClass mValue;

			ServiceIntentClass(Symbol name, IntentClassInfo info);
	};

	inline bool IntentClass::operator ==(const IntentClass& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool IntentClass::operator !=(const IntentClass& rhs) const
	{
		return *this != rhs;
	}

	inline bool ActivityIntentClass::operator ==(const ActivityIntentClass& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ActivityIntentClass::operator !=(const ActivityIntentClass& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline bool ServiceIntentClass::operator ==(const ServiceIntentClass& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ServiceIntentClass::operator !=(const ServiceIntentClass& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t IntentClass::hash_code() const
	{
		return Utils::combined_hash(mImpl);
	}

	inline size_t ActivityIntentClass::hash_code() const
	{
		return mValue.hash_code();
	}

	inline size_t ServiceIntentClass::hash_code() const
	{
		return mValue.hash_code();
	}
}

#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<IntentClassInfo> :
		GeneratedDataClassSymbolicTraits
		<
			IntentClassInfo,
			SymbolicTypeExportTraits<detail::symbols::IntentClassInfo::symbol>,
			SymbolicTypeImportTraits<detail::symbols::IntentClassInfo::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::IntentClassInfo::DirectIntentBase::symbol, [](const IntentClassInfo& obj) { return Nullable<IntentClass>(obj.DirectIntentBase); }>
		>
	{
	};

	template <>
	struct SymbolicTraits<IntentClass> :
		GeneratedDataClassSymbolicTraits
		<
			IntentClass,
			SymbolicTypeExportTraits<detail::symbols::IntentClass::symbol>,
			SymbolicTypeImportTraits<detail::symbols::IntentClass::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::IntentClass::Name::symbol, &IntentClass::GetName>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::IntentClass::Info::symbol, &IntentClass::GetInfo>
		>
	{
	};
};

namespace std
{
	template <>
	struct hash<Kros::Core::IntentClass>
	{
		inline size_t operator ()(const Kros::Core::IntentClass& obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::Core::ActivityIntentClass>
	{
		inline size_t operator ()(const Kros::Core::ActivityIntentClass& obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::Core::ServiceIntentClass>
	{
		inline size_t operator ()(const Kros::Core::ServiceIntentClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
