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

#ifndef Kros_XrUi_Scenes_Sampler_hpp
#define Kros_XrUi_Scenes_Sampler_hpp

#include <cstdint>
#include <boost/qvm/vec.hpp>

namespace Kros::XrUi::Scenes
{
	enum class Filter :
		uint8_t
	{
		Nearest,
		Linear,
		Anisotropic
	};

	enum class MipsFilter :
		uint8_t
	{
		None,
		Nearest,
		Linear,
	};

	enum class TextureEdge :
		uint8_t
	{
		Wrap,
		Mirror,
		Clamp,
	};

	struct Sampler
	{
		Filter MinificationFilter;
		Filter MagnificationFilter;
		MipsFilter MipsFilter;

		boost::qvm::vec<TextureEdge, 3> Edges;

		Sampler();
		Sampler(Filter filter, enum MipsFilter mipsFilter);
	};
}

namespace boost
{
	namespace qvm
	{
		template <>
		struct is_scalar<Kros::XrUi::Scenes::TextureEdge> :
			public std::true_type
		{
		};
	}
}

#endif
