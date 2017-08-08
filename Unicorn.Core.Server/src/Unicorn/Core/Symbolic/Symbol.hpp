#ifndef Unicorn_Core_Symbolic_Symbol_hpp
#define Unicorn_Core_Symbolic_Symbol_hpp

#include <memory>
#include <string>
#include <unordered_map>

#include "SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
	class Interface;

	namespace Symbolic
	{
		class Symbol
		{
			friend class Core::Interface;
			friend class SymbolRef;

			public:
				std::shared_ptr<const Core::Interface> GetInterface() const;
				std::shared_ptr<Core::Interface> GetInterface();
				std::shared_ptr<const Symbol> GetSupersymbol() const;
				std::string GetName() const;
				std::string GetFullName() const;
				std::shared_ptr<const Symbol> GetSubsymbol(const std::string &name) const;
				std::shared_ptr<Symbol> GetSubsymbol(const std::string &name);

				std::shared_ptr<Symbol> CreateSubsymbol(const std::string &name);
			protected:
				Symbol(Core::Interface *interface, uint32_t supersymbolIndex, const std::string &name, uint32_t index);
				~Symbol();
			private:
				Core::Interface *mInterface;
				uint32_t mSupersymbolIndex;
				std::string mName;
				std::unordered_map<std::string, uint32_t> mSubsymbolsIndexesByName;
				uint32_t mIndex;
		};
	}
}
}

#endif
