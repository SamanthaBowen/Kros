#ifndef Kros_Core_Symbolic_Interop_Import_hpp
#define Kros_Core_Symbolic_Interop_Import_hpp

#include <variant>

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	namespace Interop
	{
		struct InteropFlags
		{
		};

		template <typename CppType>
		struct ImportType;

		/*
		template <typename CppType>
		struct ImportType
		{
			static const Symbol &symbol;
			static Expression? expression();

			static SymbolicObject Symbolize(const CppType &obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, CppType &out);
		};
		*/
	}
	}
	}
}

#include "ImportPrimitives.hpp"
#include "Kros/Core/Symbolic/SymbolicObject.hpp"

#endif
