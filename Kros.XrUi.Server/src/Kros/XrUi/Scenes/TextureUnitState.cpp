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

#include "TextureUnitState.hpp"

#include <OgreTextureManager.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

TextureUnitState::TextureUnitState() :
	Sampler(Ogre::TextureManager::getSingleton().getDefaultSampler())
{
}

TextureUnitState::TextureUnitState(ImageHandle texture, SamplerHandle sampler) :
	Texture(move(texture)),
	Sampler(move(sampler))
{
}
