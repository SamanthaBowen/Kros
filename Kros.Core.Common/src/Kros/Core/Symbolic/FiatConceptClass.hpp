#include "ConceptClassInfo.hpp"

#ifndef Kros_Core_Symbolic_FiatConceptClass_hpp
#define Kros_Core_Symbolic_FiatConceptClass_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Symbol.hpp"

namespace Kros::Core
{
	class ConceptClass;
	class FiatDataClass;

	class FiatConceptClass
	{
		public:
			static FiatDataClass GetSymbolicType();

			template <typename T>
			static FiatConceptClass Export();

			FiatConceptClass(Symbol name, ConceptClassInfo info);

			Symbol GetName() const;
			const ConceptClassInfo& GetInfo() const;

			bool operator ==(const FiatConceptClass& rhs) const;
			bool operator !=(const FiatConceptClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;
		private:
			Symbol mName;
			ConceptClassInfo mInfo;
	};

	inline bool FiatConceptClass::operator ==(const FiatConceptClass& rhs) const
	{
		return (mName == rhs.mName);
	}

	inline bool FiatConceptClass::operator !=(const FiatConceptClass& rhs) const
	{
		return *this != rhs;
	}

	inline size_t FiatConceptClass::hash_code() const
	{
		return Utils::combined_hash(mName);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::FiatConceptClass>
	{
		inline size_t operator ()(const Kros::Core::FiatConceptClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "ConceptClass.hpp"
#include "FiatDataClass.hpp"

#endif
