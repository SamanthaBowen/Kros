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

#include "MaterialSpec.hpp"

#include "Groups/ModelStyle.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;

bool MaterialSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const
{
	if (const auto option = std::get_if<MaterialSpecOption>(&mValue))
	{
		switch (*option)
		{
			case MaterialSpecOption::Unspecified:
			case MaterialSpecOption::Inherit:
				return false;
			case MaterialSpecOption::Foreground:
			case MaterialSpecOption::Background:
				return model.GetIsFullySpecified(colors);
		}
	}
	else
		return GetIsFullySpecified(colors);
}

poly_any<Material> MaterialSpec::Compute
(
	const ColorStyle &colorStyle,
	optional<reference_wrapper<const ModelStyle>> modelStyle,
	optional<reference_wrapper<const Material>> parent
) const
{
	if (const auto option = std::get_if<MaterialSpecOption>(&mValue))
	{
		switch (*option)
		{
			case Unspecified:
			case Inherit:
				return parent.value().get();
			case Foreground:
				if (modelStyle)
					return modelStyle.value().get().Material;
				else
					throw logic_error("Foreground Material can not be referenced before ModelStyle is fully defined.");
				break;
			case Background:
				if (modelStyle)
					return modelStyle.value().get().BackgroundMaterial;
				else
					throw logic_error("Background Material can not be referenced before ModelStyle is fully defined.");
				break;
		}
	}
	else if (const auto solidColorMaterialSpec = std::get_if<SolidColorMaterialSpec>(&mValue))
		return solidColorMaterialSpec->Compute(colorStyle);
	else if (const auto phongMaterialSpec = std::get_if<PhongMaterialSpec>(&mValue))
		return phongMaterialSpec->Compute(colorStyle);
	else if (const auto material = std::get_if<Utils::poly_any<Material>>(&mValue))
		return *material;
	else
		throw std::bad_variant_access();
}
