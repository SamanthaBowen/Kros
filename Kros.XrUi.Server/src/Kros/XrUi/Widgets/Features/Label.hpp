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

#ifndef Kros_XrUi_Widgets_Features_Label_hpp
#define Kros_XrUi_Widgets_Features_Label_hpp

#include <Kros/Utils/Text/utf.hpp>

#include "BasicTextFeature.hpp"
#include "Feature.hpp"

namespace Kros::XrUi
{
	namespace detail
	{
		class Theme;
	}

	namespace Widgets
	{
		namespace Features
		{
			//! \brief A readonly label that binds to text.
			class Label :
				public BasicTextFeature
			{
				public:
					Label();

					Label(const Utils::Text::utf8 &name);
					Label(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
					Label(const Utils::Text::utf8 &name, const Utils::Text::utf32 &value);
					Label(const Utils::Text::utf8 &name, std::shared_ptr<Sources::Source<Utils::Text::utf8>> source);

					Label(std::shared_ptr<Sources::Source<Utils::Text::utf8>> source);

					template <typename U>
					Label(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						Label(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					template <typename U>
					Label(const std::shared_ptr<Sources::Source<U>> &source) :
						Label(std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					virtual ~Label() = default;
				protected:
					virtual bool IsWritable() const override;
			};
		}
	}
}

#endif
