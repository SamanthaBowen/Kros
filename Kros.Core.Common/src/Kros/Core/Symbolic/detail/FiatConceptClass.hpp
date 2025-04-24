#include "Kros/Core/Symbolic/ConceptClassInfo.hpp"

#ifndef Kros_Core_Symbolic_detail_FiatConceptClass_hpp
#define Kros_Core_Symbolic_detail_FiatConceptClass_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Base.hpp"

namespace Kros::Core
{
	class FiatDataClass;

	class FiatConceptClass
	{
		public:
			static FiatDataClass symbolic_type();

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

	class Object;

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

#include "FiatDataClass.hpp"

#endif
