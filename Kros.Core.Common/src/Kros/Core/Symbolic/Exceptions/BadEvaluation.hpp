#ifndef Unicorn_Core_Symbolic_Exceptions_BadEvaluation_hpp
#define Unicorn_Core_Symbolic_Exceptions_BadEvaluation_hpp

#include <string>
#include <typeinfo>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class BadEvaluation :
		public std::exception
	{
		public:
			explicit BadEvaluation(const std::string &message);
			virtual ~BadEvaluation() = default;

			virtual const char *what() const noexcept override;
		private:
			const std::string mMessage;
	};
}
}
}

#endif
