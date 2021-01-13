#ifndef Kros_Core_Symbolic_Exceptions_SymbolNotFound_hpp
#define Kros_Core_Symbolic_Exceptions_SymbolNotFound_hpp

#include <string>
#include <typeinfo>

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class SymbolNotFound :
		public std::exception
	{
		public:
			explicit SymbolNotFound(const std::string &message);
			virtual ~SymbolNotFound() = default;

			virtual const char *what() const noexcept override;
		private:
			const std::string mMessage;
	};
}
}
}

#endif
