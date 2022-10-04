#ifndef Kros_Core_Symbolic_FiatDataClass_hpp
#define Kros_Core_Symbolic_FiatDataClass_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Symbol.hpp"

namespace Kros::Core
{
	class Object;
	class DataClass;

	class FiatDataClass
	{
		public:
			static FiatDataClass GetSymbolicType();

			FiatDataClass(Symbol name, std::unordered_set<Symbol> canonicalFields);

			operator DataClass() const;

			Symbol GetName() const;
			const std::unordered_set<Symbol>& GetCanonicalFields() const;

			bool operator ==(const FiatDataClass& rhs) const;
			bool operator !=(const FiatDataClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;
		private:
			Symbol mName;
			std::unordered_set<Symbol> mCanonicalFields;
			
			// TODO: Use Impl.
	};

	inline bool FiatDataClass::operator ==(const FiatDataClass& rhs) const
	{
		return
			(mName == rhs.mName) and
			(mCanonicalFields == rhs.mCanonicalFields);
	}

	inline bool FiatDataClass::operator !=(const FiatDataClass& rhs) const
	{
		return *this != rhs;
	}

	inline size_t FiatDataClass::hash_code() const
	{
		return Utils::combined_hash(mName, mCanonicalFields);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::FiatDataClass>
	{
		inline size_t operator ()(const Kros::Core::FiatDataClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "DataClass.hpp"

#endif
