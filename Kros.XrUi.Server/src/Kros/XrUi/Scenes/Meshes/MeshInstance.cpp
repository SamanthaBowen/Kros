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

#include "MeshInstance.hpp"

#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreSubMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Renderers/detail/OgreClassic/MaterialImpl.hpp"
#include "Kros/XrUi/Scenes/Renderers/detail/OgreClassic/MeshImpl.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

MeshInstance::MeshInstance(MeshHandle mesh) :
	mMesh(move(mesh)),
	mScale({ 1*si::meter, 1*si::meter, 1*si::meter })
{
	InitializeOgre();

	const auto subCount = mOgre->getNumSubEntities();
	mSubs.reserve(subCount);

	for (size_t i = 0; i < subCount; ++i)
		mSubs.push_back(SubmeshInstance(mOgre->getSubEntity(i)));
}

MeshInstance::MeshInstance(MeshHandle mesh, MaterialHandle material) :
	MeshInstance(move(mesh))
{
	SetMaterial(move(material));
}

void MeshInstance::InitializeOgre()
{
	UpdateScale();

	const auto sceneNode = GetSceneNode();
	mOgre = sceneNode->getCreator()->createEntity(checked_dynamic_pointer_cast<OgreClassic::MeshImpl>(mMesh.mImpl)->Mesh);
	sceneNode->attachObject(mOgre);

	mIsPresentedEffectiveChangedConnection =
		AddEffectiveIsPresentedChangedHandler(bind(&MeshInstance::HandleEffectiveIsPresentedChanged, this, _1));

	mOgre->setVisible(false);
}

vec<Length, 3> MeshInstance::GetScale() const
{
	return mScale;
}

void MeshInstance::SetScale(vec<Length, 3> scale)
{
	mScale = scale;
	UpdateScale();
}

void MeshInstance::UpdateScale()
{
	// HACK: Lighting is broken when scale is 0.
	const auto epsilon = numeric_limits<Ogre::Real>::epsilon();

	GetSceneNode()->setScale
	(
		max(epsilon, Ogre::Real(X(mScale).value())),
		max(epsilon, Ogre::Real(Y(mScale).value())),
		max(epsilon, Ogre::Real(Z(mScale).value()))
	);
}

void MeshInstance::SetMaterial(MaterialHandle material)
{
	const auto renderer = Renderer::GetInstance();

	mOgre->setMaterial(checked_dynamic_pointer_cast<OgreClassic::MaterialImpl>(move(material.mImpl))->Material);
}

void MeshInstance::ResetMaterials()
{
	for (auto& sub : mSubs)
		sub.ResetMaterial();
}

const SubmeshInstance &MeshInstance::GetSubmeshInstance(size_t index) const
{
	return mSubs.at(index);
}

SubmeshInstance &MeshInstance::GetSubmeshInstance(size_t index)
{
	return mSubs.at(index);
}

void MeshInstance::HandleEffectiveIsPresentedChanged(bool newIsPresented)
{
	mOgre->setVisible(newIsPresented);
}

SubmeshInstance::SubmeshInstance(Ogre::SubEntity *ogre) :
	mOgre(ogre)
{
}

void SubmeshInstance::SetMaterial(MaterialHandle material)
{
	const auto renderer = Renderer::GetInstance();

	mOgre->setMaterial(checked_dynamic_pointer_cast<OgreClassic::MaterialImpl>(move(material.mImpl))->Material);
}

void SubmeshInstance::ResetMaterial()
{
	mOgre->setMaterial(mOgre->getSubMesh()->getMaterial());
}
