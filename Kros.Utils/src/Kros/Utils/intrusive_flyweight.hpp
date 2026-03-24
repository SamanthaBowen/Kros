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

#ifndef Kros_Utils_intrusive_flyweight_hpp
#define Kros_Utils_intrusive_flyweight_hpp

#include <boost/flyweight.hpp>
#include <boost/flyweight/key_value.hpp>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		struct intrusive_flyweight_key_extractor
		{
			const auto& operator()(const T& obj) const
			{
				return obj.get_key();
			}
		};

		template <typename T>
		using intrusive_flyweight_key_type = std::decay_t<decltype(std::declval<T>().get_key())>;
	}

	template <typename T>
	using intrusive_flyweight =
		boost::flyweights::flyweight
		<
			boost::flyweights::key_value
			<
				detail::intrusive_flyweight_key_type<T>,
				T,
				detail::intrusive_flyweight_key_extractor<T>
			>
		>;
}

#endif
