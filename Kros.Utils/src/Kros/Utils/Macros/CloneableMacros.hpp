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

#ifndef Kros_Utils_Macros_CloneableMacros_hpp
#define Kros_Utils_Macros_CloneableMacros_hpp

/*!
	\brief Declare overrides for cloneable's functions.

	This must be used in the declaration of the derived class of clonable.
	This should be used in a header file.

	\param base The element type of the cloneable specialization.
	\param x The derived type.
*/
#define DECLARE_CLONE_OVERRIDES(base, x) \
	virtual x *clone() const& override; \
	virtual x *clone() && override; \
	virtual std::shared_ptr< base > clone_shared() const& override; \
	virtual std::shared_ptr< base > clone_shared() && override

/*!
	\brief Define overrides for cloneable's functions.

	This must be used in the same scope where x makes sense.
	This should be used in a source file.

	\param base The element type of the cloneable specialization.
	\param x The derived type.
*/
#define DEFINE_CLONE_OVERRIDES(base, x) \
	x * x :: clone() const& \
	{ \
		return new x (*this); \
	} \
	x * x :: clone() && \
	{ \
		return new x (std::move(*this)); \
	} \
	std::shared_ptr< base > x :: clone_shared() const& \
	{ \
		return std::make_shared< x >(*this); \
	} \
	std::shared_ptr< base > x :: clone_shared() && \
	{ \
		return std::make_shared< x >(std::move(*this)); \
	} \
	struct SemicolonRequirement

/*!
	\brief Declare and define overrides for cloneable's functions.

	This must be used in the declaration of the derived class of clonable.
	This should be used in a header file.

	\param base The element type of the cloneable specialization.
	\param x The derived type.
*/
#define DECLARE_AND_DEFINE_CLONE_OVERRIDES(base, x) \
	virtual x *clone() const& override \
	{ \
		return new x (*this); \
	} \
	virtual x *clone() && override \
	{ \
		return new x (std::move(*this)); \
	} \
	virtual std::shared_ptr< base > clone_shared() const& override \
	{ \
		return std::make_shared< x >(*this); \
	} \
	virtual std::shared_ptr< base > clone_shared() && override \
	{ \
		return std::make_shared< x >(std::move(*this)); \
	} \
	struct SemicolonRequirement

#endif
