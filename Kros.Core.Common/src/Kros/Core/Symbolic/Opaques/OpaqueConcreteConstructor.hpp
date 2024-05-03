#ifndef Kros_Core_Symbolic_Opaques_OpaqueConcreteConstructor_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConcreteConstructor_hpp

#include "OpaqueConstructor.hpp"

namespace Kros::Core
{
	class OpaqueConcreteConstructor
	{
		public:
			Object Argument;

			explicit OpaqueConcreteConstructor(OpaqueConstructor other);
			explicit OpaqueConcreteConstructor(Object other);

			operator OpaqueConstructor() const;
			operator Object() const;

			bool operator ==(const OpaqueConcreteConstructor& rhs) const;
			bool operator !=(const OpaqueConcreteConstructor& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;

			OpaqueAccess CreateInstance() const;

			OpaqueConstructorFunc GetFunction() const;
		private:
			OpaqueConstructorFunc mFunction;
	};

	inline OpaqueConcreteConstructor::OpaqueConcreteConstructor(OpaqueConstructor other) :
		mFunction(std::move(other.Function)),
		Argument(std::move(other.Argument))
	{
		if (!mFunction.GetInfo().IsConcrete)
			throw std::bad_cast();
	}

	inline OpaqueConcreteConstructor::OpaqueConcreteConstructor(Object other) :
		OpaqueConcreteConstructor((OpaqueConstructor)std::move(other))
	{
	}

	inline OpaqueConcreteConstructor::operator OpaqueConstructor() const
	{
		return OpaqueConstructor { mFunction, Argument };
	}

	inline OpaqueConcreteConstructor::operator Object() const
	{
		return (OpaqueConstructor)(*this);
	}

	inline bool OpaqueConcreteConstructor::operator ==(const OpaqueConcreteConstructor& rhs) const
	{
		return
			(mFunction == rhs.mFunction) and
			(Argument == rhs.Argument);
	}

	inline bool OpaqueConcreteConstructor::operator !=(const OpaqueConcreteConstructor& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t OpaqueConcreteConstructor::hash_code() const
	{
		return Utils::combined_hash(mFunction, Argument);
	}

	inline ConstructorInfo OpaqueConcreteConstructor::GetInfo() const
	{
		return mFunction.GetInfo();
	}

	inline OpaqueClass OpaqueConcreteConstructor::GetConstructedClass() const
	{
		return mFunction.GetConstructedClass();
	}

	inline OpaqueConstructorFunc OpaqueConcreteConstructor::GetFunction() const
	{
		return mFunction;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueConcreteConstructor>
	{
		inline size_t operator ()(const Kros::Core::OpaqueConcreteConstructor& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

#endif
