#include "HumanDummy.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include <OgreEntity.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "HumanScale.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;

HumanDummy::HumanDummy() :
	MovableEntity("Human Dummy")
{
	InitializeOgre();
}

void HumanDummy::InitializeOgre()
{
	const auto sceneNode = GetSceneNode();

	/*constexpr double height = Human::Height::cMean;

	constexpr double headWidth = Human::Head::Breadth::cRoughAvg;
	constexpr double headHeight = Human::Head::Length::cRoughAvg;
	constexpr double headDepth = Human::Head::Length::cRoughAvg;

	constexpr double topTrunkWidth = Human::ShoulderToShoulderBreadth::cRoughAvg;
	constexpr double topTrunkHeight = Human::BackWaistLength::cRoughAvg;
	constexpr double topTrunkDepth = Human::BustDepth::cRoughAvg;

	auto &&main = sceneNode->createChildSceneNode();
	main->setPosition(0, 0, 0);
	main->setScale(topTrunkWidth, height, 0.01);
	main->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestCubeMesh()));*/

	auto &&mkh = sceneNode->createChildSceneNode();
	mkh->yaw(Ogre::Degree(180));
	mkh->attachObject(sceneNode->getCreator()->createEntity("HumanRef.mesh"));

	/*
	auto &&head = sceneNode->createChildSceneNode();
	head->setPosition(0, height/2 - headHeight/2, 0);
	head->setScale(headWidth, headHeight, headDepth);
	head->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestCubeMesh()));

	auto &&topTrunk = sceneNode->createChildSceneNode();
	topTrunk->setPosition(0, height/2 - headHeight - topTrunkHeight/2, 0);
	topTrunk->setScale(topTrunkWidth, topTrunkHeight, topTrunkDepth);
	topTrunk->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestCubeMesh()));*/
}
