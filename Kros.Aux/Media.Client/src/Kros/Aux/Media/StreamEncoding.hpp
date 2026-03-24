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

#ifndef Kros_Aux_Media_StreamEncoding_hpp
#define Kros_Aux_Media_StreamEncoding_hpp

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>

namespace Kros::Aux::Media
{
	//! \brief Represents a general protocol of encoding Messages in a Stream.
	class StreamEncoding :
		public Utils::cloneable<StreamEncoding>,
		public Utils::equatable<StreamEncoding>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::StreamEncoding>
	{
		std::size_t operator()(const Kros::Aux::Media::StreamEncoding &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
