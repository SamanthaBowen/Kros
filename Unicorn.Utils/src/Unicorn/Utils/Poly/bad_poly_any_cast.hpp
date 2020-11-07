#ifndef Unicorn_Utils_Poly_bad_poly_any_cast_hpp
#define Unicorn_Utils_Poly_bad_poly_any_cast_hpp

#include <memory>
#include <stdexcept>
#include <string>

namespace Unicorn::Utils
{
	/*!
		\brief An exception type thrown when a bad cast with poly_any occurs.
	*/
	class bad_poly_any_cast :
		public std::bad_cast
	{
		public:
			bad_poly_any_cast();
			bad_poly_any_cast(const bad_poly_any_cast &other) noexcept = default;
			bad_poly_any_cast(const std::string &message);
			bad_poly_any_cast(const char *message);

			virtual const char *what() const noexcept override;
		private:
			std::shared_ptr<std::string> mMessage;
	};
}

#endif
