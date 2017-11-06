#ifndef Unicorn_Core_Symbolic_detail_UniqueImpl_hpp
#define Unicorn_Core_Symbolic_detail_UniqueImpl_hpp

#include <memory>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
		class Namespace;
		class Function;
		class Procedure;
	}

	namespace CurrentContext
	{
		uint64_t GetNamespaceIndex(const Symbolic::Namespace &namespace_);
		uint64_t GetFunctionIndex(const Symbolic::Function &function);
		uint64_t GetProcedureIndex(const Symbolic::Procedure &procedure);
	}

	namespace Symbolic
	{
	namespace detail
	{
		class UniqueImpl
		{
			friend uint64_t CurrentContext::GetNamespaceIndex(const Namespace &namespace_);
			friend uint64_t CurrentContext::GetFunctionIndex(const Function &function);
			friend uint64_t CurrentContext::GetProcedureIndex(const Procedure &procedure);

			public:
				~UniqueImpl();
			protected:
				UniqueImpl(uint64_t index);
			private:
				uint64_t mIndex;
		};
	}
	}
}
}

#endif
