#ifndef Kros_Core_Symbolic_Exceptions_InterfaceNotFound_hpp
#define Kros_Core_Symbolic_Exceptions_InterfaceNotFound_hpp

#include <string>
#include <typeinfo>

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class InterfaceNotFound :
		public std::exception
	{
		public:
			explicit InterfaceNotFound(const std::string &message);
			virtual ~InterfaceNotFound() = default;

			virtual const char *what() const noexcept override;
		private:
			const std::string mMessage;
	};
}
}
}

#endif
