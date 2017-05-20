#ifndef Unicorn_Core_Symbol_hpp
#define Unicorn_Core_Symbol_hpp

#include <memory>
#include <string>

namespace Unicorn
{
namespace Core
{
	class Interface;

	namespace Expressive
	{
		class Symbol;

		class Symbol :
			public std::enable_shared_from_this<Symbol>
		{
			friend class Core::Interface;

			public:
				std::shared_ptr<Symbol> GetSupersymbol() const;
				std::string GetName() const;
				std::string GetFullName() const;

				std::shared_ptr<Symbol> CreateSubsymbol(const std::string &name);
				std::shared_ptr<Symbol> CreateSubsymbol(std::string &&name);
			private:
				std::shared_ptr<Symbol> mSupersymbol;
				std::string mName;

				Symbol(std::shared_ptr<Symbol> supersymbol, const std::string &name);
		};
	}
}
}

#endif
