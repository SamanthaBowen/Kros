#ifndef Kros_Core_Symbolic_Opaques_OpaqueProc_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueProc_hpp

#include <functional>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include "detail/OpaqueProcFunc.hpp"

namespace Kros::Core
{
	struct OpaqueProc
	{
		public:
			static FiatDataClass symbolic_type();

			OpaqueProcFunc Function;
			Object Argument;

			bool operator ==(const OpaqueProc& rhs) const;
			bool operator !=(const OpaqueProc& rhs) const;

			Object operator ()() const;

			size_t hash_code() const;
			std::string to_string() const;

			Object Invoke() const;
	};

	inline bool OpaqueProc::operator ==(const OpaqueProc& rhs) const
	{
		return
			(Function == rhs.Function) and
			(Argument == rhs.Argument);
	}

	inline bool OpaqueProc::operator !=(const OpaqueProc& rhs) const
	{
		return !(*this == rhs);
	}

	inline Object OpaqueProc::operator ()() const
	{
		return Invoke();
	}

	inline size_t OpaqueProc::hash_code() const
	{
		return Utils::combined_hash(Function, Argument);
	}

	inline Object OpaqueProc::Invoke() const
	{
		return Function.ApplyAndInvoke(Argument);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueProc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueProc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
