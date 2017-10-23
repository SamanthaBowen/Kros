#ifndef Unicorn_Core_Symbolic_Interop_Port_hpp
#define Unicorn_Core_Symbolic_Interop_Port_hpp

#include "Import.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	namespace Interop
	{
		template <typename CppType, typename Enable = void>
		struct PortType;

		template <typename CppType>
		struct PortType
		<
			CppType,
			void
		> :
			public ImportType<CppType>
		{
			using ImportType<CppType>::symbol;
			using ImportType<CppType>::expression;
			using ImportType<CppType>::Symbolize;
			using ImportType<CppType>::TryLocalize;
		};
	}
	}
	}
}

#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

#endif
