#ifndef Unicorn_Core_Symbolic_Exceptions_InterfaceNotFound_hpp
#define Unicorn_Core_Symbolic_Exceptions_InterfaceNotFound_hpp

#include <string>
#include <typeinfo>

namespace Unicorn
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
