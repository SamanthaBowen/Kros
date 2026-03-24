/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_Poly_bad_poly_any_cast_hpp
#define Kros_Utils_Poly_bad_poly_any_cast_hpp

#include <memory>
#include <stdexcept>
#include <string>

namespace Kros::Utils
{
	//! \brief An exception type thrown when a bad cast with poly_any occurs.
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
