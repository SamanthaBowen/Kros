#ifndef Kros_Core_Symbolic_Function_hpp
#define Kros_Core_Symbolic_Function_hpp

#include "Lambda.hpp"
#include "IntrinsicFuncs.hpp"
#include "Opaques/detail/OpaqueProcFunc.hpp"
#include "Opaques/OpaqueConstructorFunc.hpp"

namespace Kros::Core
{
	class Object;

	namespace detail
	{
		template <typename T, typename Enabled>
		struct SymbolicTraits;
	}

	class Function
	{
		public:
			template <typename T>
			friend const T* get_if(const Function* obj);

			template <typename T>
			friend T* get_if(Function* obj);

			template <typename S>
			friend auto& operator <<(S& lhs, const Function& rhs)
			{
				return lhs << rhs.to_string();
			}

			template <typename T, typename Enabled>
			friend struct detail::SymbolicTraits;

			Function(Lambda other);
			Function(IntrinsicFunc other);
			Function(OpaqueProcFunc other);
			Function(OpaqueConstructorFunc other);

			operator Object() const;
			explicit operator Lambda() const;
			explicit operator IntrinsicFunc() const;
			explicit operator OpaqueProcFunc() const;
			explicit operator OpaqueConstructorFunc() const;

			bool operator ==(const Function& rhs) const;
			bool operator !=(const Function& rhs) const;

			Object operator ()(const Object& arg) const;

			size_t hash_code() const;
			std::string to_string() const;

			Object Apply(Object arg) const;
		private:
			using FunctionVariant =
				std::variant
				<
					Lambda, IntrinsicFunc, OpaqueProcFunc, OpaqueConstructorFunc
				>;

			static FunctionVariant MakeFunctionVariant(Object obj);

			FunctionVariant mValue;

			Function(FunctionVariant value);
	};

	template <typename T>
	const T* get_if(const Function* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	T* get_if(Function* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	inline Function::Function(Lambda other) :
		mValue(std::move(other))
	{
	}

	inline Function::Function(IntrinsicFunc other) :
		mValue(std::move(other))
	{
	}

	inline Function::Function(OpaqueProcFunc other) :
		mValue(std::move(other))
	{
	}

	inline Function::Function(OpaqueConstructorFunc other) :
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

	inline Object Function::operator ()(const Object& arg) const
	{
		return Apply(arg);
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

#include "Kros/Core/Symbolic/Object.hpp"

#endif
