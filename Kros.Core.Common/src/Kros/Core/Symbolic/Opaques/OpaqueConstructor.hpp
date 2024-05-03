#ifndef Kros_Core_Symbolic_Opaques_OpaqueConstructor_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConstructor_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <Kros/Core/Symbolic/Object.hpp>
#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "ConstructorInfo.hpp"
#include "OpaqueConstructorFunc.hpp"

namespace Kros::Core
{
	struct OpaqueConstructor
	{
		public:
			static FiatDataClass symbolic_type();

			OpaqueConstructorFunc Function;
			Object Argument;

			bool operator ==(const OpaqueConstructor& rhs) const;
			bool operator !=(const OpaqueConstructor& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;
	};

	inline bool OpaqueConstructor::operator ==(const OpaqueConstructor& rhs) const
	{
		return
			(Function == rhs.Function) and
			(Argument == rhs.Argument);
	}

	inline bool OpaqueConstructor::operator !=(const OpaqueConstructor& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t OpaqueConstructor::hash_code() const
	{
		return Utils::combined_hash(Function, Argument);
	}

	inline ConstructorInfo OpaqueConstructor::GetInfo() const
	{
		return Function.GetInfo();
	}

	inline OpaqueClass OpaqueConstructor::GetConstructedClass() const
	{
		return Function.GetConstructedClass();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueConstructor>
	{
		inline size_t operator ()(const Kros::Core::OpaqueConstructor& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
