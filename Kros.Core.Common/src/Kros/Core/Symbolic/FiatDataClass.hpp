#ifndef Kros_Core_Symbolic_FiatDataClass_hpp
#define Kros_Core_Symbolic_FiatDataClass_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Symbol.hpp"
#include "DataClassInfo.hpp"

namespace Kros::Core
{
	class Object;
	class DataClass;

	class FiatDataClass
	{
		public:
			static FiatDataClass GetSymbolicType();

			FiatDataClass(Symbol name, DataClassInfo info);

			operator DataClass() const;

			Symbol GetName() const;
			const DataClassInfo& GetInfo() const;

			bool operator ==(const FiatDataClass& rhs) const;
			bool operator !=(const FiatDataClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;
		private:
			Symbol mName;
			DataClassInfo mInfo;
			
			// TODO: Use Impl.
	};

	inline bool FiatDataClass::operator ==(const FiatDataClass& rhs) const
	{
		return
			(mName == rhs.mName) and
			(mInfo == rhs.mInfo);
	}

	inline bool FiatDataClass::operator !=(const FiatDataClass& rhs) const
	{
		return *this != rhs;
	}

	inline size_t FiatDataClass::hash_code() const
	{
		return Utils::combined_hash(mName, mInfo);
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
