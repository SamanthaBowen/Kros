#ifndef Kros_Core_Tasks_Intent_hpp
#define Kros_Core_Tasks_Intent_hpp

#include <Kros/Core/Symbolic/DataClass.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

#include "IntentClass.hpp"

namespace Kros::Core
{
	struct IntentType;

	class Intent
	{
		public:
			Intent(IntentClass class_, Struct arguments);

			const IntentClass& GetClass() const;
			const Struct& GetArguments() const;

			bool Is(const IntentType& type) const;
		private:
			IntentClass mClass;
			Struct mArguments;
	};

	inline const IntentClass& Intent::GetClass() const
	{
		return mClass;
	}

	inline const Struct& Intent::GetArguments() const
	{
		return mArguments;
	}

	template <>
	struct SymbolicTraits<Intent> :
		GeneratedDataClassSymbolicTraits
		<
			Intent,
			SymbolicTypeExportTraits<detail::symbols::Intent::symbol>,
			SymbolicTypeImportTraits<detail::symbols::Intent::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Intent::Class::symbol, &Intent::GetClass>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Intent::Arguments::symbol, &Intent::GetArguments>
		>
	{
	};
};

#endif
