#ifndef Kros_Core_Symbolic_Opaques_ConcreteConstructor_hpp
#define Kros_Core_Symbolic_Opaques_ConcreteConstructor_hpp

#include "Constructor.hpp"

namespace Kros::Core
{
	class ConcreteConstructor
	{
		public:
			template <typename S>
			friend auto& operator <<(S& lhs, const ConcreteConstructor& rhs)
			{
				return lhs << rhs.to_string();
			}

			explicit ConcreteConstructor(Constructor other);
			explicit ConcreteConstructor(Object other);

			operator Constructor() const;

			bool operator ==(const ConcreteConstructor& rhs) const;
			bool operator !=(const ConcreteConstructor& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;

			OpaqueAccess CreateInstance() const;
		private:
			Constructor mValue;
	};

	inline ConcreteConstructor::ConcreteConstructor(Constructor other) :
		mValue(std::move(other))
	{
		if (!mValue.GetInfo().IsConcrete)
			throw std::bad_cast();
	}

	inline ConcreteConstructor::ConcreteConstructor(Object other) :
		mValue(std::move(other))
	{
		if (!mValue.GetInfo().IsConcrete)
			throw std::bad_cast();
	}

	inline bool ConcreteConstructor::operator ==(const ConcreteConstructor& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ConcreteConstructor::operator !=(const ConcreteConstructor& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t ConcreteConstructor::hash_code() const
	{
		return mValue.hash_code();
	}

	inline std::string ConcreteConstructor::to_string() const
	{
		return mValue.to_string();
	}

	inline ConstructorInfo ConcreteConstructor::GetInfo() const
	{
		return mValue.GetInfo();
	}

	inline OpaqueClass ConcreteConstructor::GetConstructedClass() const
	{
		return mValue.GetConstructedClass();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::ConcreteConstructor>
	{
		inline size_t operator ()(const Kros::Core::ConcreteConstructor& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

#endif
