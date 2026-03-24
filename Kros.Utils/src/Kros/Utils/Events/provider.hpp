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

#ifndef Kros_Utils_Events_provider_hpp
#define Kros_Utils_Events_provider_hpp

#include "event.hpp"

namespace Kros::Utils::Events
{
	template <typename F>
	class provider;

	template <typename TReturn, typename... TArgs>
	class provider<TReturn(TArgs...)> :
		public event<TReturn(TArgs...)>
	{
		public:
			~provider() = default;

			TReturn operator()(TArgs... args)
			{
				return event<TReturn(TArgs...)>::invoke(args...);
			}
	};
}

#endif
