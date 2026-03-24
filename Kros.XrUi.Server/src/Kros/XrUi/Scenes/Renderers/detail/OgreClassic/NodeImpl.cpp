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

#include "NodeImpl.hpp"

#include "Kros/XrUi/Scenes/Nodes/TreeNode.hpp"
#include "Kros/XrUi/Scenes/Renderers/OgreClassicRenderer.hpp"

#include "Interop.hpp"

using namespace std;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::NodeImpl::NodeImpl(OgreClassicRenderer* renderer) :
	mRenderer(renderer),
	mSceneNode(nullptr),
	mIsVisibleSpecified(true),
	mIsVisibleEffective(false)
{
}

void OgreClassic::NodeImpl::HandleParentChanged(TreeNode* parent)
{
	if (parent)
	{
		const auto parentImpl = dynamic_cast<OgreClassic::NodeImpl*>(mRenderer->GetImpl(parent));

		if (parentImpl)
		{
			const auto parentSceneNode = parentImpl->mSceneNode;

			if (mSceneNode)
			{
				if ((parentSceneNode ? parentSceneNode->getCreator() : nullptr) != mSceneNode->getCreator())
				{
					mSceneNode->getCreator()->destroySceneNode(mSceneNode);
					mSceneNode = nullptr;
				}
			}

			if (parentSceneNode)
			{
				mSceneNode = parentSceneNode->getCreator()->createSceneNode();
				mSceneNode->getUserObjectBindings().setUserAny(this);
				
				parentSceneNode->addChild(mSceneNode);
				// TODO: Initial pose from Scenes::Node?

				GenerateOgre();

				// TODO: what about Root node?
			}
		}
	}
	else
	{
		if (mSceneNode)
		{
			mSceneNode->getCreator()->destroySceneNode(mSceneNode);
			mSceneNode = nullptr;
		}
	}
}

void OgreClassic::NodeImpl::HandlePoseChanged(Pose pose)
{
	if (mSceneNode)
	{
		mSceneNode->setPosition(ToOgre(pose.Position));
		mSceneNode->setOrientation(ToOgre(pose.Orientation));
	}
}

void OgreClassic::NodeImpl::HandleIsVisibleChanged(bool isVisible)
{
	if (mIsVisibleSpecified != isVisible)
	{
		mIsVisibleSpecified = isVisible;

		if (mSceneNode and mSceneNode->isInSceneGraph())
		{
			const auto parentOgre = mSceneNode->getParentSceneNode();
			const auto parentImpl = parentOgre ? Ogre::any_cast<OgreClassic::NodeImpl*>(parentOgre->getUserObjectBindings().getUserAny()) : nullptr;
			const auto parentIsVisibleEffective = parentImpl ? parentImpl->mIsVisibleEffective : true;

			UpdateEffectiveVisibility(parentIsVisibleEffective);
		}
	}
}

void OgreClassic::NodeImpl::UpdateEffectiveVisibility(bool parentIsVisibleEffective)
{
	const auto isVisibleEffective = parentIsVisibleEffective and mIsVisibleSpecified;

	if (mIsVisibleEffective != isVisibleEffective)
	{
		mIsVisibleEffective = isVisibleEffective;
		mSceneNode->setVisible(mIsVisibleEffective);

		for (const auto& childOgre : mSceneNode->getChildren())
		{
			const auto child = Ogre::any_cast<OgreClassic::NodeImpl*>(childOgre->getUserObjectBindings().getUserAny());
			child->UpdateEffectiveVisibility(mIsVisibleEffective);
		}
	}
}
