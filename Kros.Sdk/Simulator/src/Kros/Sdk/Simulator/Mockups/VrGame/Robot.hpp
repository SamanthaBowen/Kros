#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_Robot_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_Robot_hpp

#include <random>
#include <boost/units/systems/si/time.hpp>

#include <Unicorn/Utils/Geometry/Pose.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreSceneNode.h>

#include "RobotSword.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class World;

	//! \brief Represents the robot that duels the player.
	class Robot
	{
		friend World;

		public:
			enum class State :
				uint8_t
			{
				Initial					= 0x0,
				Test					= 0x1,
				WaitingForBow			= 0x2,
				BowBeforeFight			= 0x3,
				BowAfterFight			= 0x4,
				CountdownToFight		= 0x5,
				AttackInitial			= 0x6,
				AttackFromLeft			= 0x7,
				AttackFromRight			= 0x8,
				AttackFromBottom		= 0x9,
				AttackFromTop			= 0xA,
				AttackBlockedFromLeft	= 0xB,
				AttackBlockedFromRight	= 0xC,
				AttackBlockedFromBottom	= 0xD,
				AttackBlockedFromTop	= 0xE,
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
