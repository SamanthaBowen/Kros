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

#include "Robot.hpp"

#include <OgreBone.h>
#include <OgreKeyFrame.h>
#include <OgreSceneManager.h>
#include <OgreSkeletonInstance.h>
#include <OgreSubEntity.h>
#include <OgreTechnique.h>

#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/XrUi/detail/OgreConvert.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Scenes/Materials/PhongMaterial.hpp>

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"
#include "World.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

Robot::Robot(World *world) :
	mWorld(world),
	mNode(mWorld->mScene->createSceneNode()),
	mSword(new RobotSword(world)),
	mState(State::Initial),
	mStateDuration(quantity<si::time>::from_value(0)),
	mStateDurationElapsed(quantity<si::time>::from_value(0)),
	mSubstatePlayerHasBowed(false),
	mSubstateHasAttackHit(false),
	mEntity(mWorld->mScene->createEntity("Robot.mesh")),
	mSkeleton(mEntity->getSkeleton()),
	mRightArmUpper(mSkeleton->getBone("Right Upper Arm")),
	mRightArmLower(mSkeleton->getBone("Right Lower Arm")),
	mRightArmHand(mSkeleton->getBone("Right Hand")),
	mAnimationStateTest(mEntity->getAnimationState("Test")),
	mAnimationStateIdle(mEntity->getAnimationState("Idle")),
	mAnimationStateBow(mEntity->getAnimationState("Bow")),
	mAnimationStateReady(mEntity->getAnimationState("Ready")),
	mAnimationStateAttackFromLeft(mEntity->getAnimationState("Attack from Left")),
	mAnimationStateAttackFromRight(mEntity->getAnimationState("Attack from Right")),
	mAnimationStateAttackFromBottom(mEntity->getAnimationState("Attack from Bottom")),
	mAnimationStateAttackFromTop(mEntity->getAnimationState("Attack from Top"))
{
	mNode->attachObject(mEntity);

	const auto robotMetalMaterial =
		PhongMaterial
		(
			Color(0, 0, 0),				// Emmisive
			Color(0.25, 0.25, 0.25),	// Ambient
			Color(0.5, 0.5, 0.5),		// Diffuse
			Color(1, 1, 1),				// Specular Color
			64							// Shininess
		);

	const auto armorMaterial =
		PhongMaterial
		(
			Color(0, 0, 0),			// Emmisive
			Color(0.5, 0.5, 0.5),	// Ambient
			Color(1, 1, 1),			// Diffuse
			Color(1, 1, 1),			// Specular Color
			64						// Shininess
		);

	mEntity->getSubEntity("Robot_Metal")->setMaterial(MaterialConverter::GetMaterial(robotMetalMaterial));
	mEntity->getSubEntity("Armor")->setMaterial(MaterialConverter::GetMaterial(armorMaterial));

	SetScreenFace(ScreenFace::EyesOpen, Color(1, 1, 1), Color(0, 0, 0));

	world->mScene->getRootSceneNode()->addChild(mSword->mNode);
}

Robot::~Robot()
{
	mNode->detachObject(mEntity);
	mWorld->mScene->destroyEntity(mEntity);
	mWorld->mScene->destroySceneNode(mNode);
}

Pose Robot::GetPose() const
{
	return ToXrPose(mNode->getPosition(), mNode->getOrientation());
}

void Robot::SetPose(const Pose &pose)
{
	mNode->setPosition(ToOgre(pose.Position));
	mNode->setOrientation(ToOgre(pose.Orientation));

	const auto rightHand = mSkeleton->getBone("Right Hand");
	const auto handPose = ToXrPose(rightHand->_getDerivedPosition(), rightHand->_getDerivedOrientation());
	mSword->SetPose(GetPose().OffsetBy(handPose).OffsetBy(Pose(0*cm, 4*cm, 0*cm, rotz_quat(-quarter_tau)*roty_quat(quarter_tau))));
}

void Robot::SetScreenFace(ScreenFace face, Color foregroundColor, Color backgroundColor)
{
	const auto materialForeground = MaterialConverter::GetMaterial(SolidColorMaterial(foregroundColor));
	const auto materialBackground = MaterialConverter::GetMaterial(SolidColorMaterial(backgroundColor));

	mEntity->getSubEntity("Screen_0")->setMaterial(materialBackground);

	switch (face)
	{
		case ScreenFace::_0:
		case ScreenFace::_1:
		case ScreenFace::_2:
		case ScreenFace::_3:
		case ScreenFace::_4:
		case ScreenFace::_5:
		case ScreenFace::_6:
		case ScreenFace::_7:
		case ScreenFace::_8:
		case ScreenFace::_9:
		{
			bool sixSegmentTop			= false;
			bool sixSegmentLeftTop		= false;
			bool sixSegmentRightTop		= false;
			bool sixSegmentMiddle		= false;
			bool sixSegmentLeftBottom	= false;
			bool sixSegmentRightBottom	= false;
			bool sixSegmentBottom		= false;

			switch (face)
			{
				case ScreenFace::_0:
					sixSegmentTop			= true;
					sixSegmentLeftTop		= true;
					sixSegmentRightTop		= true;
					sixSegmentLeftBottom	= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_1:
					sixSegmentRightTop		= true;
					sixSegmentRightBottom	= true;
					break;
				case ScreenFace::_2:
					sixSegmentTop			= true;
					sixSegmentRightTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentLeftBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_3:
					sixSegmentTop			= true;
					sixSegmentRightTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_4:
					sixSegmentLeftTop		= true;
					sixSegmentRightTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentRightBottom	= true;
					break;
				case ScreenFace::_5:
					sixSegmentTop			= true;
					sixSegmentLeftTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_6:
					sixSegmentTop			= true;
					sixSegmentLeftTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentLeftBottom	= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_7:
					sixSegmentTop			= true;
					sixSegmentRightTop		= true;
					sixSegmentRightBottom	= true;
					break;
				case ScreenFace::_8:
					sixSegmentTop			= true;
					sixSegmentLeftTop		= true;
					sixSegmentRightTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentLeftBottom	= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				case ScreenFace::_9:
					sixSegmentTop			= true;
					sixSegmentLeftTop		= true;
					sixSegmentRightTop		= true;
					sixSegmentMiddle		= true;
					sixSegmentRightBottom	= true;
					sixSegmentBottom		= true;
					break;
				default:
					throw logic_error("Internal Kros Error");
					break;
			}

			mEntity->getSubEntity("Screen_01")->setMaterial((sixSegmentTop or sixSegmentLeftTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_02")->setMaterial((sixSegmentTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_03")->setMaterial((sixSegmentTop or sixSegmentRightTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_04")->setMaterial((sixSegmentLeftTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_05")->setMaterial((sixSegmentLeftTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_06")->setMaterial((sixSegmentRightTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_07")->setMaterial((sixSegmentRightTop) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_08")->setMaterial((sixSegmentLeftTop or sixSegmentMiddle or sixSegmentLeftBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_09")->setMaterial((sixSegmentMiddle) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0A")->setMaterial((sixSegmentMiddle) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0B")->setMaterial((sixSegmentRightTop or sixSegmentMiddle or sixSegmentRightBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0C")->setMaterial((sixSegmentLeftBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0D")->setMaterial((sixSegmentLeftBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0E")->setMaterial((sixSegmentRightBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_0F")->setMaterial((sixSegmentRightBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_10")->setMaterial((sixSegmentBottom or sixSegmentLeftBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_11")->setMaterial((sixSegmentBottom) ? materialForeground : materialBackground);
			mEntity->getSubEntity("Screen_12")->setMaterial((sixSegmentBottom or sixSegmentRightBottom) ? materialForeground : materialBackground);

			mEntity->getSubEntity("Screen_13")->setMaterial(materialBackground);
		}
			break;
		case ScreenFace::EyesOpen:
			mEntity->getSubEntity("Screen_01")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_02")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_03")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_04")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_05")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_06")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_07")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_08")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_09")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0A")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0B")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_0C")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_0D")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0E")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_0F")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_10")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_11")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_12")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_13")->setMaterial(materialBackground);
			break;
		case ScreenFace::EyesBlink:
			mEntity->getSubEntity("Screen_01")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_02")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_03")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_04")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_05")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_06")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_07")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_08")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_09")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_0A")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0B")->setMaterial(materialForeground);
			mEntity->getSubEntity("Screen_0C")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0D")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0E")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_0F")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_10")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_11")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_12")->setMaterial(materialBackground);
			mEntity->getSubEntity("Screen_13")->setMaterial(materialForeground);
			break;
	}
}

void Robot::SetScreenFace(ScreenFace face, Color foregroundColor)
{
	SetScreenFace(face, foregroundColor, Color(0, 0, 0));
}

void Robot::SetScreenFace(ScreenFace face)
{
	SetScreenFace(face, Color(1, 1, 1));
}

void Robot::SetState(State state, quantity<si::time> duration)
{
	mState = state;
	mStateDuration = duration;
	mStateDurationElapsed = quantity<si::time>::from_value(0);
	mSubstatePlayerHasBowed = false;
	mSubstateHasAttackHit = false;
}

void Robot::SetRandomAttackState(quantity<si::time> duration)
{
	constexpr uint8_t minAttackStateValue =
		min
		(
			{
				uint8_t(State::AttackFromLeft),
				uint8_t(State::AttackFromRight),
				uint8_t(State::AttackFromBottom),
				uint8_t(State::AttackFromTop)
			}
		);
	constexpr uint8_t maxAttackStateValue =
		max
		(
			{
				uint8_t(State::AttackFromLeft),
				uint8_t(State::AttackFromRight),
				uint8_t(State::AttackFromBottom),
				uint8_t(State::AttackFromTop)
			}
		);

	SetState
	(
		State(uniform_int_distribution(minAttackStateValue, maxAttackStateValue)(mPrng)),
		duration
	);
}

void Robot::AcceptPlayerBow()
{
	mSubstatePlayerHasBowed = true;
}

namespace
{
	class CollisionCallback :
		public btCollisionWorld::ContactResultCallback
	{
		private:
			bool *mCollided;
		public:
			CollisionCallback(bool *collided) :
				mCollided(collided)
			{
			}

			virtual btScalar addSingleResult
			(
				btManifoldPoint &,
				const btCollisionObjectWrapper *colObj0Wrap, int partId0, int index0,
				const btCollisionObjectWrapper *colObj1Wrap, int partId1, int index1
			) override
			{
				*mCollided = true;
				return 0;
			}
	};
}

void Robot::Update(quantity<si::time> timeDelta)
{
	mStateDurationElapsed += timeDelta;

	switch (mState)
	{
		case State::Initial:
			SetState(State::WaitingForBow, quantity<si::time>::from_value(numeric_limits<double>::infinity()));
			break;
		case State::Test:
		{
			mAnimationStateIdle->setEnabled(false);
			mAnimationStateBow->setEnabled(false);
			mAnimationStateReady->setEnabled(false);

			mAnimationStateTest->setLoop(true);
			mAnimationStateTest->setEnabled(true);
			mAnimationStateTest->setTimePosition(mStateDurationElapsed / si::seconds);
		}
			break;
		case State::WaitingForBow:
		{
			constexpr auto blinkPeriod		= 4 * si::seconds;
			constexpr auto blinkDuration	= 0.125 * si::seconds;

			mWorld->SetBackgroundIsVisible(true);
			mWorld->SetMessageIsVisible(true);

			if (fmod(mStateDurationElapsed.value(), blinkPeriod.value()) < (blinkPeriod - blinkDuration).value())
				SetScreenFace(ScreenFace::EyesOpen);
			else
				SetScreenFace(ScreenFace::EyesBlink);

			mAnimationStateTest->setEnabled(false);
			mAnimationStateBow->setEnabled(false);
			mAnimationStateReady->setEnabled(false);

			mAnimationStateIdle->setLoop(true);
			mAnimationStateIdle->setEnabled(true);
			mAnimationStateIdle->setTimePosition(mStateDurationElapsed / si::seconds);

			if ((mStateDuration <= mStateDurationElapsed) or mSubstatePlayerHasBowed)
				SetState(State::BowBeforeFight, mAnimationStateBow->getLength() * si::seconds);
		}
			break;
		case State::BowBeforeFight:
		{
			mWorld->SetMessageIsVisible(false);

			mAnimationStateTest->setEnabled(false);
			mAnimationStateIdle->setEnabled(false);
			mAnimationStateReady->setEnabled(false);

			mAnimationStateBow->setLoop(false);
			mAnimationStateBow->setEnabled(true);
			mAnimationStateBow->setTimePosition(mStateDurationElapsed / si::seconds);

			if (mAnimationStateBow->hasEnded())
				SetState(State::CountdownToFight, 5 * si::seconds);
		}
			break;
		case State::BowAfterFight:
		{
			const auto blendDuration = 0.5*mStateDuration;
			SetScreenFace(ScreenFace::EyesBlink);

			mAnimationStateBow->setLoop(false);
			mAnimationStateBow->setEnabled(true);
			mAnimationStateBow->setTimePosition(mStateDurationElapsed / si::seconds);

			if (mStateDurationElapsed < blendDuration)
			{
				const auto weight = min<double>(mStateDurationElapsed/blendDuration, 1.0);

				mAnimationStateAttackFromLeft->setWeight(1.0 - weight);
				mAnimationStateAttackFromRight->setWeight(1.0 - weight);
				mAnimationStateAttackFromBottom->setWeight(1.0 - weight);
				mAnimationStateAttackFromTop->setWeight(1.0 - weight);
				mAnimationStateBow->setWeight(weight);
			}
			else
			{
				mAnimationStateAttackFromLeft->setWeight(1);
				mAnimationStateAttackFromRight->setWeight(1);
				mAnimationStateAttackFromBottom->setWeight(1);
				mAnimationStateAttackFromTop->setWeight(1);
				mAnimationStateAttackFromLeft->setEnabled(false);
				mAnimationStateAttackFromRight->setEnabled(false);
				mAnimationStateAttackFromBottom->setEnabled(false);
				mAnimationStateAttackFromTop->setEnabled(false);
				mAnimationStateBow->setWeight(1);

				if (mStateDuration <= mStateDurationElapsed)
					SetState(State::WaitingForBow, quantity<si::time>::from_value(numeric_limits<double>::infinity()));
			}
		}
			break;
		case State::CountdownToFight:
		{
			mAnimationStateTest->setEnabled(false);
			mAnimationStateIdle->setEnabled(false);
			mAnimationStateBow->setEnabled(false);

			mAnimationStateReady->setLoop(false);
			mAnimationStateReady->setEnabled(true);
			mAnimationStateReady->setTimePosition(mStateDurationElapsed / si::seconds);

			if (isinf(mStateDuration.value()))
			{
				int digit = int(mStateDurationElapsed / si::seconds) % 10;

				SetScreenFace(ScreenFace(digit));
			}
			else
			{
				if (mStateDuration <= mStateDurationElapsed)
					SetState(State::AttackInitial, quantity<si::time>::from_value(numeric_limits<double>::infinity()));
				else
				{
					int digit = int(ceil(double((mStateDuration - mStateDurationElapsed) / si::seconds))) % 10;

					SetScreenFace(ScreenFace(digit));
				}
			}
		}
			break;
		case State::AttackInitial:
		{
			mAnimationStateIdle->setEnabled(false);
			mAnimationStateBow->setEnabled(false);
			mAnimationStateReady->setEnabled(false);

			SetState(State::AttackFromRight, 2 * si::seconds);
		}
			break;
		case State::AttackFromLeft:
		case State::AttackFromRight:
		case State::AttackFromBottom:
		case State::AttackFromTop:
		{
			Ogre::AnimationState *animationState;

			switch (mState)
			{
				case State::AttackFromLeft:
					animationState = mAnimationStateAttackFromLeft;
					break;
				case State::AttackFromRight:
					animationState = mAnimationStateAttackFromRight;
					break;
				case State::AttackFromBottom:
					animationState = mAnimationStateAttackFromBottom;
					break;
				case State::AttackFromTop:
					animationState = mAnimationStateAttackFromTop;
					break;
				default:
					throw logic_error("Internal Kros Error");
			}

			animationState->setLoop(false);

			mAnimationStateAttackFromLeft->setEnabled(animationState == mAnimationStateAttackFromLeft);
			mAnimationStateAttackFromRight->setEnabled(animationState == mAnimationStateAttackFromRight);
			mAnimationStateAttackFromBottom->setEnabled(animationState == mAnimationStateAttackFromBottom);
			mAnimationStateAttackFromTop->setEnabled(animationState == mAnimationStateAttackFromTop);
			
			constexpr auto minimumSwingDuration = 0.25 * si::seconds;
			constexpr auto maximumWindupDuration = 1 * si::second;

			const auto windupDuration = min<quantity<si::time>>(mStateDuration - minimumSwingDuration, maximumWindupDuration);
			const auto swingDuration = mStateDuration - windupDuration;

			if (mStateDurationElapsed < windupDuration)
			{
				SetScreenFace(ScreenFace::EyesOpen, Color(1, 0, 0));
				animationState->setTimePosition(0.5 * (mStateDurationElapsed / windupDuration));
			}
			else if (mStateDurationElapsed < mStateDuration)
			{
				SetScreenFace(ScreenFace::EyesBlink, Color(1, 0, 0));
				animationState->setTimePosition(0.5 + 0.5 * ((mStateDurationElapsed - windupDuration) / swingDuration));

				auto robotSwordPhysicsObject = mSword->GetPhysicsObject();

				auto collisionWorld = mWorld->mPhysicsWorld.get();

				bool swordHits = false;
				bool swordBlocked = false;

				{
					CollisionCallback callback(&swordHits);
					collisionWorld->contactPairTest(robotSwordPhysicsObject, mWorld->GetPlayer()->GetPhysicsObject(), callback);
				}

				{
					CollisionCallback callback(&swordBlocked);
					collisionWorld->contactPairTest(robotSwordPhysicsObject, mWorld->GetPlayer()->GetSword()->GetPhysicsObject(), callback);
				}

				mSubstateHasAttackHit = mSubstateHasAttackHit or swordHits;

				if (mSubstateHasAttackHit)
				{
					switch (mState)
					{
						case State::AttackFromLeft:
							SetState(State::AttackHitFromLeft, 1.125 * si::seconds);
							break;
						case State::AttackFromRight:
							SetState(State::AttackHitFromRight, 1.125 * si::seconds);
							break;
						case State::AttackFromBottom:
							SetState(State::AttackHitFromBottom, 1.125 * si::seconds);
							break;
						case State::AttackFromTop:
							SetState(State::AttackHitFromTop, 1.125 * si::seconds);
							break;
						default:
							throw logic_error("Internal Kros Error");
					}
				}
				else if (swordBlocked)
				{
					switch (mState)
					{
						case State::AttackFromLeft:
							SetState(State::AttackBlockedFromLeft, mStateDuration);
							break;
						case State::AttackFromRight:
							SetState(State::AttackBlockedFromRight, mStateDuration);
							break;
						case State::AttackFromBottom:
							SetState(State::AttackBlockedFromBottom, mStateDuration);
							break;
						case State::AttackFromTop:
							SetState(State::AttackBlockedFromTop, mStateDuration);
							break;
						default:
							throw logic_error("Internal Kros Error");
					}
				}
			}
			else
			{
				if (mSubstateHasAttackHit)
					SetState(State::BowAfterFight, mAnimationStateBow->getLength() * si::seconds);
				else
					SetRandomAttackState(max<quantity<si::time>>(0.5 * si::seconds, mStateDuration - ((1.0 / 8.0) * si::seconds)));
			}
		}
			break;
		case State::AttackBlockedFromLeft:
		case State::AttackBlockedFromRight:
		case State::AttackBlockedFromBottom:
		case State::AttackBlockedFromTop:
		{
			Ogre::AnimationState *animationState;

			switch (mState)
			{
				case State::AttackBlockedFromLeft:
					animationState = mAnimationStateAttackFromLeft;
					break;
				case State::AttackBlockedFromRight:
					animationState = mAnimationStateAttackFromRight;
					break;
				case State::AttackBlockedFromBottom:
					animationState = mAnimationStateAttackFromBottom;
					break;
				case State::AttackBlockedFromTop:
					animationState = mAnimationStateAttackFromTop;
					break;
				default:
					throw logic_error("Internal Kros Error");
			}

			const auto stateDurationRemaining = mStateDuration - mStateDurationElapsed;
			const auto animationTimePositionOld = animationState->getTimePosition();

			animationState->setTimePosition(animationTimePositionOld * (1.0 - timeDelta/(stateDurationRemaining + timeDelta)));

			if (mStateDuration <= mStateDurationElapsed)
				SetRandomAttackState(max<quantity<si::time>>(0.5 * si::seconds, mStateDuration - ((1.0 / 8.0) * si::seconds)));
		}
			break;
		case State::AttackHitFromLeft:
		case State::AttackHitFromRight:
		case State::AttackHitFromBottom:
		case State::AttackHitFromTop:
		{
			const auto hittingDuration = 2 * si::seconds;

			Ogre::AnimationState *animationState;

			switch (mState)
			{
				case State::AttackHitFromLeft:
					animationState = mAnimationStateAttackFromLeft;
					break;
				case State::AttackHitFromRight:
					animationState = mAnimationStateAttackFromRight;
					break;
				case State::AttackHitFromBottom:
					animationState = mAnimationStateAttackFromBottom;
					break;
				case State::AttackHitFromTop:
					animationState = mAnimationStateAttackFromTop;
					break;
				default:
					throw logic_error("Internal Kros Error");
			}

			const auto stateDurationRemaining = mStateDuration - mStateDurationElapsed;
			const auto animationTimePositionOld = animationState->getTimePosition();

			if (mStateDuration <= mStateDurationElapsed)
			{
				mWorld->SetBackgroundIsVisible(true);
				SetState(State::BowAfterFight, mAnimationStateBow->getLength() * si::seconds);
			}
			else
			{
				if (mStateDurationElapsed < hittingDuration)
				{
					mWorld->SetBackgroundIsVisible(false);
					animationState->setTimePosition(animationTimePositionOld + 0.125 * (1.0 - animationTimePositionOld) * (timeDelta/(stateDurationRemaining + timeDelta)));
				}
				else
				{
					mWorld->SetBackgroundIsVisible(true);
					animationState->setTimePosition(animationTimePositionOld + (1.0 - animationTimePositionOld) * (timeDelta/(stateDurationRemaining + timeDelta)));
				}
			}
		}
			break;
		default:
			SetState(State::WaitingForBow, quantity<si::time>::from_value(numeric_limits<double>::infinity()));
			break;
	}

	mSubstatePlayerHasBowed = false;

	// TODO: Use attachObjectToBone instead?
	const auto handPose = ToXrPose(mRightArmHand->_getDerivedPosition(), mRightArmHand->_getDerivedOrientation());
	mSword->SetPose(GetPose().OffsetBy(handPose).OffsetBy(Pose(0*cm, 4*cm, 0*cm, rotz_quat(-quarter_tau)*roty_quat(quarter_tau))));
}
