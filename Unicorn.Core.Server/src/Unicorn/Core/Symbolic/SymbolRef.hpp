#ifndef Unicorn_Core_Symbolic_SymbolRef_hpp
#define Unicorn_Core_Symbolic_SymbolRef_hpp

#include <memory>
#include <vector>

namespace Unicorn
{
namespace Core
{
	class Interface;

	namespace Symbolic
	{
		class Symbol;

		class SymbolRef
		{
			public:
				SymbolRef(const std::shared_ptr<const Symbol> &symbol);
				SymbolRef(const std::shared_ptr<Symbol> &symbol);
				~SymbolRef();

				operator const Symbol *() const;
				operator std::shared_ptr<const Symbol>() const;
			private:
				SymbolRef(const Symbol *symbol);

				std::shared_ptr<const Core::Interface> mInterface;
				uint32_t mHalfIndex;
		};
	}
}
}

#endif
