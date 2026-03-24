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

#ifndef Kros_Sdk_Simulator_Mockups_VrGame_Robot_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_Robot_hpp

#include <random>
#include <boost/units/systems/si/time.hpp>

#include <Kros/Utils/Geometry/Pose.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreSceneNode.h>

#include "RobotSword.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	class World;

	//! \brief Represents the robot that duels the player.
	class Robot
	{
		friend World;

		public:
			enum class State :
				uint16_t
			{
				Initial					= 0x00,
				Test					= 0x01,
				WaitingForBow			= 0x02,
				BowBeforeFight			= 0x03,
				BowAfterFight			= 0x04,
				CountdownToFight		= 0x05,
				AttackInitial			= 0x06,
				AttackFromLeft			= 0x07,
				AttackFromRight			= 0x08,
				AttackFromBottom		= 0x09,
				AttackFromTop			= 0x0A,
				AttackBlockedFromLeft	= 0x0B,
				AttackBlockedFromRight	= 0x0C,
				AttackBlockedFromBottom	= 0x0D,
				AttackBlockedFromTop	= 0x0E,
				AttackHitFromLeft		= 0x0F,
				AttackHitFromRight		= 0x10,
				AttackHitFromBottom		= 0x11,
				AttackHitFromTop		= 0x12,
			};

			enum class ScreenFace
			{
				_0			= 0x00,
				_1			= 0x01,
				_2			= 0x02,
				_3			= 0x03,
				_4			= 0x04,
				_5			= 0x05,
				_6			= 0x06,
				_7			= 0x07,
				_8			= 0x08,
				_9			= 0x09,
				EyesOpen	= 0x10,
				EyesBlink	= 0x11,
			};

			~Robot();

			Utils::Geometry::Pose GetPose() const;
			void SetPose(const Utils::Geometry::Pose &pose);

			void SetScreenFace(ScreenFace face, Aux::Graphics::Colors::Color foregroundColor, Aux::Graphics::Colors::Color backgroundColor);
			void SetScreenFace(ScreenFace face, Aux::Graphics::Colors::Color foregroundColor);
			void SetScreenFace(ScreenFace face);

			void AcceptPlayerBow();
		protected:
			World *mWorld;
			Ogre::SceneNode *mNode;
			std::unique_ptr<RobotSword> mSword;

			Robot(World *world);

			void SetState(State state, boost::units::quantity<boost::units::si::time> duration);
			void SetRandomAttackState(boost::units::quantity<boost::units::si::time> duration);
			void Update(boost::units::quantity<boost::units::si::time> timeDelta);
		private:
			State mState;
			boost::units::quantity<boost::units::si::time> mStateDuration;
			boost::units::quantity<boost::units::si::time> mStateDurationElapsed;
			bool mSubstatePlayerHasBowed;
			bool mSubstateHasAttackHit;

			Ogre::Entity *mEntity;
			// TODO: Subentities
			Ogre::SkeletonInstance *mSkeleton;
			Ogre::Bone *mRightArmUpper;
			Ogre::Bone *mRightArmLower;
			Ogre::Bone *mRightArmHand;

			std::unique_ptr<Ogre::AnimationStateSet> mAnimationStateSet;
			Ogre::AnimationState *mAnimationStateTest;
			Ogre::AnimationState *mAnimationStateIdle;
			Ogre::AnimationState *mAnimationStateBow;
			Ogre::AnimationState *mAnimationStateReady;
			Ogre::AnimationState *mAnimationStateAttackFromLeft;
			Ogre::AnimationState *mAnimationStateAttackFromRight;
			Ogre::AnimationState *mAnimationStateAttackFromBottom;
			Ogre::AnimationState *mAnimationStateAttackFromTop;

			std::mt19937 mPrng;
	};
}

#endif
