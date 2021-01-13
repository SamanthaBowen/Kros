#ifndef Kros_Core_Symbolic_Interop_Port_hpp
#define Kros_Core_Symbolic_Interop_Port_hpp

#include "Import.hpp"

namespace Kros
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

#include "Kros/Core/Symbolic/SymbolicObject.hpp"

#endif
