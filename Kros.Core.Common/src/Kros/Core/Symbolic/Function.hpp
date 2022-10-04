#ifndef Kros_Core_Symbolic_Function_hpp
#define Kros_Core_Symbolic_Function_hpp

#include "Lambda.hpp"
#include "OpaqueProcFunc.hpp"

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core
{
	class Function
	{
		public:
			Function(Lambda other);
			Function(OpaqueProcFunc other);
			explicit Function(Object other);

			operator Object() const;
			explicit operator Lambda() const;
			explicit operator OpaqueProcFunc() const;

			bool operator ==(const Function& rhs) const;
			bool operator !=(const Function& rhs) const;

			size_t hash_code() const;

			Object Apply(const Object& arg) const;
		private:
			using FunctionVariant = std::variant<Lambda, OpaqueProcFunc, Object>;

			static FunctionVariant MakeFunctionVariant(Object obj);

			FunctionVariant mValue;

			Function(FunctionVariant value);
	};

	inline Function::Function(Lambda other) :
		mValue(std::move(other))
	{
	}

	inline Function::Function(OpaqueProcFunc other) :
		mValue(std::move(other))
	{
	}

	inline bool Function::operator ==(const Function& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool Function::operator !=(const Function& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t Function::hash_code() const
	{
		return std::hash<FunctionVariant>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Function>
	{
		inline size_t operator ()(const Kros::Core::Function& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
