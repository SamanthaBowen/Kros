#ifndef Kros_Core_Symbolic_Exceptions_BadSymbolicCast_hpp
#define Kros_Core_Symbolic_Exceptions_BadSymbolicCast_hpp

#include <string>
#include <typeinfo>

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class BadSymbolicCast :
		public std::bad_cast
	{
		public:
			explicit BadSymbolicCast(const std::string &message);
			virtual ~BadSymbolicCast() = default;

			virtual const char *what() const noexcept override;
		private:
			const std::string mMessage;
	};
}
}
}

#endif
