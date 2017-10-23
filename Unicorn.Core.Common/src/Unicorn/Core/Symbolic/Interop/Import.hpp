#ifndef Unicorn_Core_Symbolic_Interop_Import_hpp
#define Unicorn_Core_Symbolic_Interop_Import_hpp

#include <variant>

namespace Unicorn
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
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

#endif
