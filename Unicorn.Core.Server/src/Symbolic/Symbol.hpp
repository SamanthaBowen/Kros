#ifndef Unicorn_Core_Symbolic_Symbol_hpp
#define Unicorn_Core_Symbolic_Symbol_hpp

#include <memory>
#include <string>
#include <unordered_map>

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

			public:
				virtual std::shared_ptr<Core::Interface> GetInterface();
				std::shared_ptr<Symbol> GetSupersymbol() const;
				std::string GetName() const;
				std::string GetFullName() const;
				std::shared_ptr<Symbol> GetSubsymbol(const std::string &name);

				std::shared_ptr<Symbol> CreateSubsymbol(const std::string &name);
			private:
				std::shared_ptr<Core::Interface> mInterface;
				std::weak_ptr<Symbol> mSupersymbol;
				std::string mName;
				std::unordered_map<std::string, std::unique_ptr<Symbol>> mSubsymbolsByName;

				Symbol(std::shared_ptr<Core::Interface> interface, Symbol *supersymbol, const std::string &name);
		};
	}
}
}

#endif
