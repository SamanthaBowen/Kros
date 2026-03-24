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

#ifndef Kros_Utils_Macros_HashableMacros_hpp
#define Kros_Utils_Macros_HashableMacros_hpp

/*!
	\brief Declare and define a specialization of std::hash that calls the member function hash_code.

	This must be used in a global scope.
	This should be used in a header file.

	\param x The type to specialize for.
*/
#define DECLARE_AND_DEFINE_STD_HASH(x) \
	namespace std \
	{ \
		template<> \
		struct hash< x > \
		{ \
			std::size_t operator()(const x &obj) const \
			{ \
				return obj.hash_code(); \
			} \
		}; \
	} \
	struct SemicolonRequirement

#endif
