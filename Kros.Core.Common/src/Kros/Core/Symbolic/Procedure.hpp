#ifndef Kros_Core_Symbolic_Procedure_hpp
#define Kros_Core_Symbolic_Procedure_hpp

#include <variant>

#include "IntrinsicProcs.hpp"
#include "Opaques/OpaqueProc.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core
{
	namespace detail
	{
		template <typename T, typename Enabled>
		struct SymbolicTraits;
	}

	class Procedure
	{
		template <typename T, typename Enabled>
		friend struct detail::SymbolicTraits;

		public:
			Procedure(OpaqueProc other);

			operator Object() const;
			explicit operator OpaqueProc() const;

			bool operator ==(const Procedure& rhs) const;
			bool operator !=(const Procedure& rhs) const;

			size_t hash_code() const;

			Object Invoke() const;
		private:
			using ProcedureVariant = std::variant<ReturnProc, OpaqueProc>;

			ProcedureVariant mValue;

			Procedure(ProcedureVariant value);
	};

	inline Procedure::Procedure(OpaqueProc other) :
		mValue(std::move(other))
	{
	}

	inline Procedure::operator Object() const
	{
		return std::visit([](auto o) { return (Object)o; }, mValue);
	}

	inline bool Procedure::operator ==(const Procedure& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool Procedure::operator !=(const Procedure& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t Procedure::hash_code() const
	{
		return std::hash<ProcedureVariant>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Procedure>
	{
		inline size_t operator ()(const Kros::Core::Procedure& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
