#ifndef Kros_Core_Symbolic_OpaqueProcFunc_hpp
#define Kros_Core_Symbolic_OpaqueProcFunc_hpp

#include <functional>
#include <memory>

#include <iostream>
#include <Kros/Utils/Casts.hpp>

namespace Kros::Core
{
	class Object;
	class Opaque;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueProcFuncImpl;

		template <typename T, typename Enabled>
		struct Serializer;
	}

	class OpaqueProcFunc
	{
		friend detail::OpaqueProcFuncImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		public:
			static OpaqueClass symbolic_type();

			OpaqueProcFunc(const OpaqueProcFunc& other) = default;
			OpaqueProcFunc(OpaqueProcFunc&& other) = default;
			explicit OpaqueProcFunc(Object other);

			explicit OpaqueProcFunc(std::function<Object(const Object&)> implementation);

			template <typename R, typename Arg>
			explicit OpaqueProcFunc(R (*implementation)(Arg));

			template <typename R, typename This>
			explicit OpaqueProcFunc(R (This::*implementation)());

			template <typename R, typename This>
			explicit OpaqueProcFunc(R (This::*implementation)() const);

			~OpaqueProcFunc();

			operator std::shared_ptr<Opaque>() const;

			bool operator ==(const OpaqueProcFunc& rhs) const;
			bool operator !=(const OpaqueProcFunc& rhs) const;

			Object operator ()(const Object& argument) const;

			size_t hash_code() const;

			Object ApplyAndInvoke(const Object& argument) const;
		private:
			std::shared_ptr<detail::OpaqueProcFuncImpl> mImpl;

			OpaqueProcFunc(std::shared_ptr<detail::OpaqueProcFuncImpl> impl);
	};

	inline bool OpaqueProcFunc::operator ==(const OpaqueProcFunc& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueProcFunc::operator !=(const OpaqueProcFunc& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueProcFunc::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueProcFuncImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueProcFunc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueProcFunc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"

namespace Kros::Core
{
	template <typename R, typename Arg>
	OpaqueProcFunc::OpaqueProcFunc(R (*implementation)(Arg)) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				return (Object)(implementation((Arg)arg));
			}
		)
	{
	}

	template <typename R, typename This>
	OpaqueProcFunc::OpaqueProcFunc(R (This::*implementation)()) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				return std::invoke(implementation, static_cast<This&>(arg));
			}
		)
	{
	}

	template <typename R, typename This>
	OpaqueProcFunc::OpaqueProcFunc(R (This::*implementation)() const) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				return std::invoke(implementation, Utils::temp_static_cast<This>(arg));
			}
		)
	{
	}

	inline Object OpaqueProcFunc::operator ()(const Object& argument) const
	{
		return ApplyAndInvoke(argument);
	}
}

#endif
