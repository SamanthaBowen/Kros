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

#include "CompositionState.hpp"

#include <OgrePass.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

const CompositionState CompositionState::Opaque
{
	DepthState { DepthTest::LessOrEqual, true },
	BlendState::Replace,
	TransparancySorting::Off
};

const CompositionState CompositionState::Transparent
{
	DepthState { DepthTest::LessOrEqual, false },
	BlendState::AlphaBlending,
	TransparancySorting::Automatic
};

const CompositionState CompositionState::Add
{
	DepthState { DepthTest::LessOrEqual, false },
	BlendState::Add,
	TransparancySorting::Automatic
};

namespace
{
	Ogre::CompareFunction ToOgre(DepthTest kros)
	{
		switch (kros)
		{
			case DepthTest::Always:
				return Ogre::CompareFunction::CMPF_ALWAYS_PASS;
			case DepthTest::Never:
				return Ogre::CompareFunction::CMPF_ALWAYS_FAIL;
			case DepthTest::Less:
				return Ogre::CompareFunction::CMPF_LESS;
			case DepthTest::LessOrEqual:
				return Ogre::CompareFunction::CMPF_LESS_EQUAL;
			case DepthTest::Equal:
				return Ogre::CompareFunction::CMPF_EQUAL;
			case DepthTest::GreaterOrEqual:
				return Ogre::CompareFunction::CMPF_GREATER_EQUAL;
			case DepthTest::Greater:
				return Ogre::CompareFunction::CMPF_GREATER;
			case DepthTest::NotEqual:
				return Ogre::CompareFunction::CMPF_NOT_EQUAL;
		}
	}

	Ogre::SceneBlendFactor ToOgre(ColorBlendFactor kros)
	{
		switch (kros)
		{
			case ColorBlendFactor::Zero:
				return Ogre::SceneBlendFactor::SBF_ZERO;
			case ColorBlendFactor::One:
				return Ogre::SceneBlendFactor::SBF_ONE;
			case ColorBlendFactor::Source:
				return Ogre::SceneBlendFactor::SBF_SOURCE_COLOUR;
			case ColorBlendFactor::OneMinusSource:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_SOURCE_COLOUR;
			case ColorBlendFactor::Destination:
				return Ogre::SceneBlendFactor::SBF_DEST_COLOUR;
			case ColorBlendFactor::OneMinusDestination:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_DEST_COLOUR;
			case ColorBlendFactor::SourceAlpha:
				return Ogre::SceneBlendFactor::SBF_SOURCE_ALPHA;
			case ColorBlendFactor::OneMinusSourceAlpha:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_SOURCE_ALPHA;
			case ColorBlendFactor::DestinationAlpha:
				return Ogre::SceneBlendFactor::SBF_DEST_ALPHA;
			case ColorBlendFactor::OneMinusDestinationAlpha:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_DEST_ALPHA;
		}
	}

	Ogre::SceneBlendFactor ToOgre(AlphaBlendFactor kros)
	{
		switch (kros)
		{
			case AlphaBlendFactor::Zero:
				return Ogre::SceneBlendFactor::SBF_ZERO;
			case AlphaBlendFactor::One:
				return Ogre::SceneBlendFactor::SBF_ONE;
			case AlphaBlendFactor::Source:
				return Ogre::SceneBlendFactor::SBF_SOURCE_ALPHA;
			case AlphaBlendFactor::OneMinusSource:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_SOURCE_ALPHA;
			case AlphaBlendFactor::Destination:
				return Ogre::SceneBlendFactor::SBF_DEST_ALPHA;
			case AlphaBlendFactor::OneMinusDestination:
				return Ogre::SceneBlendFactor::SBF_ONE_MINUS_DEST_ALPHA;
		}
	}

	Ogre::SceneBlendOperation ToOgre(BlendOperation kros)
	{
		switch (kros)
		{
			case BlendOperation::Add:
				return Ogre::SceneBlendOperation::SBO_ADD;
			case BlendOperation::Subtract:
				return Ogre::SceneBlendOperation::SBO_SUBTRACT;
			case BlendOperation::ReverseSubtract:
				return Ogre::SceneBlendOperation::SBO_REVERSE_SUBTRACT;
			case BlendOperation::Min:
				return Ogre::SceneBlendOperation::SBO_MIN;
			case BlendOperation::Max:
				return Ogre::SceneBlendOperation::SBO_MAX;
		}
	}
}

void CompositionState::WriteToOgre(Ogre::Pass* pass) const
{
	pass->setDepthFunction(ToOgre(Depth.Test));
	pass->setDepthCheckEnabled(Depth.Test != DepthTest::Always);
	pass->setDepthWriteEnabled(Depth.Writes);

	if (Blend.GetIsColorAndAlphaEquivalent())
	{
		pass->setSceneBlending(ToOgre(Blend.Color.SourceFactor), ToOgre(Blend.Color.DestinationFactor));
		pass->setSceneBlendingOperation(ToOgre(Blend.Color.Operation));
	}
	else
	{
		pass->setSeparateSceneBlending
		(
			ToOgre(Blend.Color.SourceFactor), ToOgre(Blend.Color.DestinationFactor),
			ToOgre(Blend.Alpha.SourceFactor), ToOgre(Blend.Alpha.DestinationFactor)
		);

		pass->setSeparateSceneBlendingOperation
		(
			ToOgre(Blend.Color.Operation), ToOgre(Blend.Alpha.Operation)
		);
	}

	bool isTransparancySortingEnabled = false;

	switch (TransparancySorting)
	{
		case TransparancySorting::Off:
			isTransparancySortingEnabled = false;
			break;
		case TransparancySorting::Automatic:
			// TODO: Something fancier.
			isTransparancySortingEnabled = (Blend != BlendState::Replace);
			break;
	}

	pass->setTransparentSortingEnabled(isTransparancySortingEnabled);
}
