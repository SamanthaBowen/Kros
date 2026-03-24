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

#include "XrUiSession.hpp"

#include <algorithm>

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/quat_access.hpp>

#include <OgreCamera.h>
#include <OgreConfigFile.h>
#include <OgreEntity.h>
#include <OgreTechnique.h>
#include <OgreGpuProgram.h>
#include <OgreGpuProgramParams.h>
#include <OgreGpuProgramManager.h>
#include <GLSL/OgreGLSLShaderCommon.h>
#include <OgreMaterialManager.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include "Root.hpp"
#include "Viewer.hpp"
#include "detail/BoostQvmToOgre.hpp"
#include "detail/ClipNode.hpp"
#include "detail/Sdl3/Sdl3EventHandler.hpp"
#include "detail/Sdl3/Sdl3Window.hpp"
#include "Geometry/Plane.hpp"
#include "Reference/HumanScale.hpp"
#include "Reference/MeasurementUnits.hpp"
#include "Scenes/Renderers/Renderer.hpp"
#include "Scenes/Renderers/OgreClassicRenderer.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace OIS;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

XrUiSession *XrUiSession::sInstance;

XrUiSession &XrUiSession::GetInstance()
{
	return *sInstance;
}

XrUiSession::XrUiSession() :
	mRunFuture(mRunPromise.get_future()),
	mShutdown(false)
{
	if (sInstance)
		throw logic_error("Only one XR UI session can be created.");
	else
		sInstance = this;

	//Start();
}

XrUiSession::~XrUiSession()
{
	Stop();

	/*
		Because XR UI stuff may depend on the ability to obtain the singleton instance,
		we need to delete the XR UI Root before we set the singleton instance pointer to null.
	*/
	mEarth = nullptr;
	mXrUiRoot = nullptr;

	sInstance = nullptr;
}

void XrUiSession::Start()
{
	mThreadUi = thread(&XrUiSession::RunUi, this);
}

void XrUiSession::StartAndWaitForStop()
{
	XrUiSession::RunUi();
	mRunFuture.get();
}

/*
bool XrUiSession::SetupOgreAndOis()
{
	mConfigGeneral = "config/ogre.cfg";
	mConfigResources = "data/resources.cfg";
	mConfigPlugins = "config/ogre-plugins.cfg";

	mOgreRoot = make_unique<Ogre::Root>(mConfigPlugins, mConfigGeneral, "ogre.log");

	Ogre::ConfigFile cf;
	cf.load(mConfigResources);

	for (auto &&section : cf.getSettingsBySection())
	{
		auto sectionName = section.first;
		const Ogre::ConfigFile::SettingsMultiMap &settings = section.second;

		for (auto &&setting : settings)
		{
			auto locType = setting.first;
			auto name = setting.second;

			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(name, locType, sectionName);
		}
	}

	if (!mOgreRoot->restoreConfig())
	{
		// TODO: Bring back Config Dialog.
		throw logic_error("Internal Kros Error: OGRE Config Dialog not supported.");
		
		//if (!mOgreRoot->showConfigDialog(nullptr))
		//	return false;
		
		//mOgreRoot->saveConfig();
	}

	map<string, string> windowMiscParams = { { "gamma", "true" } };

	//mOgreWindow = mOgreRoot->initialise(true, "Kros XR UI Server Simulator");
	mOgreRoot->initialise(false);
	mOgreWindow = mOgreRoot->createRenderWindow("Kros XR UI Server Simulator", 1280, 720, false, &windowMiscParams);

	OgreBites::WindowEventUtilities::_addRenderWindow(mOgreWindow);

	mSceneManager = mOgreRoot->createSceneManager();

	Ogre::TextureManager::getSingleton().setDefaultNumMipmaps(5);
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

	*//*
	auto &materialManager = Ogre::MaterialManager::getSingleton();
	const auto shadowCasterMaterial = materialManager.getByName("Ogre/shadow/depth/caster");
	
	if (!shadowCasterMaterial)
		throw logic_error("Internal Kros Error: Shadow Caster Material not Found");
	
	mSceneManager->setShadowTextureCasterMaterial(shadowCasterMaterial);
	mSceneManager->setShadowTechnique(Ogre::SHADOWTYPE_TEXTURE_ADDITIVE);
	*//*

	size_t windowHnd;
	mOgreWindow->getCustomAttribute("WINDOW", &windowHnd);
	mInputManager = OIS::InputManager::createInputSystem(windowHnd);

	mOgreRoot->addFrameListener(this);
	mSceneManager->addRenderObjectListener(this);

	Renderer::SetInstance(make_unique<OgreClassicRenderer>());

	return true;
}
*/

bool XrUiSession::SetupOgreAndSdl3()
{
	mConfigGeneral = "config/ogre.cfg";
	mConfigResources = "data/resources.cfg";
	mConfigPlugins = "config/ogre-plugins.cfg";

	mOgreRoot = make_unique<Ogre::Root>(mConfigPlugins, mConfigGeneral, "ogre.log");

	Ogre::ConfigFile cf;
	cf.load(mConfigResources);

	for (auto &&section : cf.getSettingsBySection())
	{
		auto sectionName = section.first;
		const Ogre::ConfigFile::SettingsMultiMap &settings = section.second;

		for (auto &&setting : settings)
		{
			auto locType = setting.first;
			auto name = setting.second;

			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(name, locType, sectionName);
		}
	}

	if (!mOgreRoot->restoreConfig())
	{
		// TODO: Bring back Config Dialog.
		throw logic_error("Internal Kros Error: OGRE Config Dialog not supported.");
		
		//if (!mOgreRoot->showConfigDialog(nullptr))
		//	return false;
		
		//mOgreRoot->saveConfig();
	}

	mSdl3Window = make_unique<Sdl3Window>("Kros XR UI Server Simulator", 1280, 720);

	mOgreRoot->initialise(false);
	mOgreWindow = mSdl3Window->CreateOgreWindow(mOgreRoot.get());
	mSceneManager = mOgreRoot->createSceneManager();

	Ogre::TextureManager::getSingleton().setDefaultNumMipmaps(5);
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

	/*
	auto &materialManager = Ogre::MaterialManager::getSingleton();
	const auto shadowCasterMaterial = materialManager.getByName("Ogre/shadow/depth/caster");
	
	if (!shadowCasterMaterial)
		throw logic_error("Internal Kros Error: Shadow Caster Material not Found");
	
	mSceneManager->setShadowTextureCasterMaterial(shadowCasterMaterial);
	mSceneManager->setShadowTechnique(Ogre::SHADOWTYPE_TEXTURE_ADDITIVE);
	*/

	mOgreRoot->addFrameListener(this);
	mSceneManager->addRenderObjectListener(this);

	Renderer::SetInstance(make_unique<OgreClassicRenderer>());
	mSdl3QuitConnection = Sdl3EventHandler::GetInstance()->ConnectQuitEventOccuredHandler(bind(&XrUiSession::InvokeStop, this));

	return true;
}

bool XrUiSession::SetupXrUi()
{
	mXrUiRoot = make_unique<XrUi::Root>();
	mEarth = unique_ptr<XrUi::Geolocation::Earth>(new XrUi::Geolocation::Earth());

	mSceneManager->setAmbientLight(Ogre::ColourValue(1.0, 1.0, 1.0));

	return true;
}

bool XrUiSession::RunUi()
{
	//try
	{
		if (!SetupOgreAndSdl3())
			throw runtime_error("Failed to setup Ogre or SDL3.");

		if (!SetupXrUi())
			throw runtime_error("Failed to setup XR UI.");

		while (!mShutdown)
		{
			{
				queue<move_only_function<void()>> uiInvokes;
				mUiInvokes.swap(uiInvokes);

				while (!uiInvokes.empty())
				{
					auto uiInvoke = move(uiInvokes.front());
					uiInvokes.pop();

					uiInvoke();
				}
			}

			Sdl3EventHandler::GetInstance()->Update();

			if (!mOgreRoot->_fireFrameStarted())
			{
				mRunPromise.set_value();
				return false;
			}

			if (!mOgreRoot->_fireFrameRenderingQueued())
			{
				mRunPromise.set_value();
				return false;
			}

			for (const auto &viewer : mViewers)
				viewer->Update();

			if (!mOgreRoot->_fireFrameEnded())
			{
				mRunPromise.set_value();
				return false;
			}
		}
	}
	//catch (...)
	//{
	//	mRunPromise.set_exception(current_exception());
	//	return false;
	//}

	mRunPromise.set_value();

	return true;
}

// TODO: RunOgre functions are not used because multithreading is broken. Make multithreading work.

void XrUiSession::RunOgre(std::promise<bool> &&promise)
{
	std::promise<bool> p = move(promise);

	try
	{
		p.set_value(RunOgre());
	}
	catch (...)
	{
		p.set_exception(current_exception());
	}
}

bool XrUiSession::RunOgre()
{
	while (!mShutdown)
	{
		scoped_lock lock { mOgreMutex };

		if (!mOgreRoot->_fireFrameStarted())
			return false;

		if (!mOgreRoot->_fireFrameRenderingQueued())
			return false;

		for (auto viewer : mViewers)
			viewer->Update();

		if (!mOgreRoot->_fireFrameEnded())
			return false;
	}

	return true;
}

void XrUiSession::WaitForStop()
{
	mRunFuture.get();

	if (mThreadUi.joinable())
		mThreadUi.join();
}

void XrUiSession::Stop()
{
	InvokeStop();
	WaitForStop();
}

void XrUiSession::InvokeStop()
{
	mShutdown = true;
}

void XrUiSession::InvokeOnUiThreadImpl(move_only_function<void()> func)
{
	if (this_thread::get_id() == mThreadUi.get_id())
		func();
	else
		mUiInvokes.push(move(func));
}

locked_ptr<Ogre::SceneManager> XrUiSession::GetOgreSceneManager()
{
	return locked_ptr(mSceneManager, mOgreMutex);
}

bool XrUiSession::frameStarted(const Ogre::FrameEvent& evt)
{
	return true;
}

bool XrUiSession::frameRenderingQueued(const Ogre::FrameEvent& evt)
{
	return !mShutdown;
}

namespace
{
	bool GetAreNormalsOpposite(const vec<double, 3> &v0, const vec<double, 3> &v1)
	{
		return
			((Z(v0) <= 0) and (Z(v1) > 0)) or
			((Z(v0) > 0) and (Z(v1) <= 0));
	}

	void AddClipPlane(vector<float> &clipPlanesData, const Plane &plane)
	{
		const auto &planeEquation = plane.GetEquation();

		clipPlanesData.insert
		(
			clipPlanesData.end(),
			{
				float(X(planeEquation)),
				float(Y(planeEquation)),
				float(-Z(planeEquation)), // Becuase NDC has Z backwards.
				float(W(planeEquation))
			}
		);
	}

	void ProcessEdge(vector<float> &clipPlanesData,  const array<vec<double, 3>, 6> &faceNormals, size_t face0, size_t face1, const vec<double, 3> &corner)
	{
		const auto n0 = faceNormals[face0];
		const auto n1 = faceNormals[face1];

		if (GetAreNormalsOpposite(n0, n1))
		{
			const auto planeNormal = normalized(XY0(n0 + n1));

			AddClipPlane(clipPlanesData, Plane(planeNormal, dot(corner * si::meters, planeNormal)));
		}
	}

	void ProcessFace(vector<float> &clipPlanesData, const vec<double, 3> &faceNormal, const vec<double, 3> &corner)
	{
		if (Z(faceNormal) > 0)
			AddClipPlane(clipPlanesData, Plane(faceNormal, dot(corner * si::meters, faceNormal)));
	}

	vec<double, 3> CalculateFaceNormal(const array<vec<double, 3>, 8> &corners, size_t corner0, size_t cornerI, size_t cornerJ)
	{
		vec<double, 3> result =
			cross(corners[cornerI] - corners[corner0], corners[cornerJ] - corners[corner0]);

		if (mag(result) != 0)
			return normalized(result);
		else
			return result;
	}

	template <typename V>
	inline auto XYZdivW(const V &vec)
	{
		return XYZ(vec)/W(vec);
	}

	template <typename V>
	inline auto XYZdivabsW(const V &v)
	{
		return XYZ(v)/abs(W(v));
	}

	constexpr string_view ClipPlanesMaxCountSetStr = "KROS_CLIPPLANES_MAX_COUNT=";

	bool TryGetClipPlaneMaxCount(const shared_ptr<Ogre::HighLevelGpuProgram> &program, uint32_t &out)
	{
		string defines = program->getPreprocessorDefines();
		size_t valueOffset = defines.find(ClipPlanesMaxCountSetStr);

		if (valueOffset != string::npos)
		{
			valueOffset += ClipPlanesMaxCountSetStr.length();
			string valueStr = defines.substr(valueOffset);

			stringstream ss(valueStr);
			ss.imbue(locale::classic());

			ss >> out;
			return true;
		}
		else
		{
			out = 0;
			return false;
		}
	}

	vector<string_view> Split(const string &str)
	{
		vector<string_view> views;
		string_view remaining = str;

		while (remaining.length() > 0)
		{
			const auto viewEnd = remaining.find(" ");

			if (viewEnd == string_view::npos)
			{
				views.push_back(remaining);
				remaining.remove_prefix(remaining.length());
			}
			else
			{
				views.push_back(remaining.substr(0, viewEnd));

				// Remove added view and space.
				remaining.remove_prefix(viewEnd + 1);
			}
		}

		return views;
	}

	void SetPreprocessorDefines
	(
		const shared_ptr<Ogre::GpuProgram> &program,
		const string &preprocessorDefines
	)
	{
		auto glslDelegate = static_cast<Ogre::GLSLShaderCommon*>(program->_getBindingDelegate());

		glslDelegate->setPreprocessorDefines(preprocessorDefines);

		for (const auto &attachedShaderName : Split(glslDelegate->getAttachedShaderNames()))
		{
			auto attachedShader =
				static_pointer_cast<Ogre::GLSLShaderCommon>
				(
					Ogre::GpuProgramManager::getSingleton().getByName(string(attachedShaderName))
				);

			attachedShader->setPreprocessorDefines(preprocessorDefines);
			attachedShader->reload();

			cout << "Attached Source ----" << endl;
			cout << attachedShader->getSource() << endl;
			cout << "----" << endl;
		}

		glslDelegate->reload();
		program->reload();
	}
}

void XrUiSession::notifyRenderSingleObject
(
	Ogre::Renderable *renderable,
	const Ogre::Pass *pass,
	const Ogre::AutoParamDataSource *source,
	const Ogre::LightList *lightList,
	bool suppressRenderStateChanges
)
{
	auto passMutable = pass->getParent()->getPass(pass->getIndex());

	const auto vertProgHl = pass->getVertexProgram();
	const auto fragProgHl = pass->getFragmentProgram();

	if (!vertProgHl or !fragProgHl)
	{
		// HACK: Not supported, so just skip clipping.
		return;
	}

	bool isClipPlanesMaxCountFresh = true;

	// TODO: Should start with 1, since array types with length 0 seem to be illegal in GLSL.
	uint32_t clipPlanesMaxCount = 9;

	/*
	{
		uint32_t vertClipPlanesMaxCount;
		uint32_t fragClipPlanesMaxCount;

		// We don't want to short circuit, so we use & instead of and/&&.
		isClipPlanesMaxCountFresh =
			TryGetClipPlaneMaxCount(vertProgHl, vertClipPlanesMaxCount) &
			TryGetClipPlaneMaxCount(fragProgHl, fragClipPlanesMaxCount);

		isClipPlanesMaxCountFresh &= (vertClipPlanesMaxCount == fragClipPlanesMaxCount);

		clipPlanesMaxCount = max(vertClipPlanesMaxCount, fragClipPlanesMaxCount);
	}
	*/

	auto clipNodeAny = renderable->getUserObjectBindings().getUserAny("Kros_ClipNode");
	bool hasClipNode = clipNodeAny.has_value();
	vector<float> clipPlanesData;
	clipPlanesData.reserve(4 * clipPlanesMaxCount);

	if (hasClipNode)
	{
		const auto vp = ToBoostQvm(source->getViewProjectionMatrix());

		const ClipNode *clipNode = Ogre::any_cast<const ClipNode *>(clipNodeAny);

		for (auto cn = clipNode; cn != nullptr; cn = cn->GetParent())
		{
			const auto &box = cn->GetBox();
			const auto cornersQ = box.GetCorners();
			array<vec<double, 3>, 8> corners;

			for (size_t i = 0; i < cornersQ.size(); ++i)
				corners[i] = cornersQ[i] / si::meters;

			for (auto &corner : corners)
			{
				auto xyzw = (vp * XYZ1(corner));

				double w = W(xyzw);

				// TODO:
				//if (w < 0)
				//	w = 0;

				corner = XYZ(xyzw/w);

				// Becuase NDC has Z backwards.
				Z(corner) *= -1;
			}

			// HACK: This check let's us stick our head inside the box and not clip everything.
			//if (!box.Contains(vec<double, 3>(XYZ(ToBoostQvm(source->getCameraPosition())))))
			{
				array<vec<double, 3>, 6> faceNormals;
				faceNormals[0] = CalculateFaceNormal(corners, 0, 1, 2);		// Face X-
				faceNormals[1] = CalculateFaceNormal(corners, 4, 4+2, 4+1);	// Face X+
				faceNormals[2] = CalculateFaceNormal(corners, 0, 4, 1);		// Face Y-
				faceNormals[3] = CalculateFaceNormal(corners, 2, 2+1, 2+4);	// Face Y+
				faceNormals[4] = CalculateFaceNormal(corners, 0, 2, 4);		// Face Z-
				faceNormals[5] = CalculateFaceNormal(corners, 1, 1+4, 1+2);	// Face Z+

				ProcessFace(clipPlanesData, faceNormals[0], corners[0]);	// Face X-
				ProcessFace(clipPlanesData, faceNormals[1], corners[4]);	// Face X+
				ProcessFace(clipPlanesData, faceNormals[2], corners[0]);	// Face Y-
				ProcessFace(clipPlanesData, faceNormals[3], corners[2]);	// Face Y+
				ProcessFace(clipPlanesData, faceNormals[4], corners[0]);	// Face Z-
				ProcessFace(clipPlanesData, faceNormals[5], corners[1]);	// Face Z+

				ProcessEdge(clipPlanesData, faceNormals, 0, 2, corners[0]); // Edge X- Y-
				ProcessEdge(clipPlanesData, faceNormals, 0, 3, corners[2]); // Edge X- Y+
				ProcessEdge(clipPlanesData, faceNormals, 0, 4, corners[0]); // Edge X- Z-
				ProcessEdge(clipPlanesData, faceNormals, 0, 5, corners[1]); // Edge X- Z+
				ProcessEdge(clipPlanesData, faceNormals, 1, 2, corners[4]); // Edge X+ Y-
				ProcessEdge(clipPlanesData, faceNormals, 1, 3, corners[2+4]); // Edge X+ Y+
				ProcessEdge(clipPlanesData, faceNormals, 1, 4, corners[4]); // Edge X+ Z-
				ProcessEdge(clipPlanesData, faceNormals, 1, 5, corners[1+4]); // Edge X+ Z+
				ProcessEdge(clipPlanesData, faceNormals, 2, 4, corners[0]); // Edge Y- Z-
				ProcessEdge(clipPlanesData, faceNormals, 2, 5, corners[1]); // Edge Y- Z+
				ProcessEdge(clipPlanesData, faceNormals, 3, 4, corners[2]); // Edge Y+ Z-
				ProcessEdge(clipPlanesData, faceNormals, 3, 5, corners[1+2]); // Edge Y+ Z+
			}
		}

		passMutable->getUserObjectBindings().setUserAny("Kros_Altered", Ogre::Any(true));
	}

	const auto passAlteredOpt = Ogre::any_cast<bool>(&passMutable->getUserObjectBindings().getUserAny("Kros_Altered"));
	const bool altered =
		passAlteredOpt ? *passAlteredOpt : false;

	if (altered)
	{
		uint32_t clipPlanesCount = (clipPlanesData.size() / 4);

		if (isClipPlanesMaxCountFresh and (clipPlanesCount <= clipPlanesMaxCount))
			clipPlanesData.resize(4 * clipPlanesMaxCount);
		else
		{
			if (clipPlanesMaxCount < 9)
			{
				//cout << "\"" << vertProgHl->getPreprocessorDefines() << "\" -> ";

				clipPlanesMaxCount = min<decltype(clipPlanesMaxCount)>(clipPlanesCount, 9);//max(clipPlanesMaxCount, clipPlanesCount);

				string preprocessorDefines(ClipPlanesMaxCountSetStr);

				{
					stringstream ss;
					ss.imbue(locale::classic());
					ss << clipPlanesMaxCount;

					preprocessorDefines += ss.str();
				}

				auto passMutable = pass->getParent()->getPass(pass->getIndex());

				// We do not want to let OGRE handle recreating params since we don't know if it assumes that named constants are compatible.
				passMutable->setVertexProgram("");
				passMutable->setFragmentProgram("");

				SetPreprocessorDefines(vertProgHl, preprocessorDefines);
				SetPreprocessorDefines(fragProgHl, preprocessorDefines);

				// Let's hope that set-by-name works, since direct set seems to be unavailable.
				passMutable->setVertexProgram(vertProgHl->getName());
				passMutable->setFragmentProgram(fragProgHl->getName());

				//mSceneManager->_setPass(passMutable);
			}

			if (clipPlanesMaxCount < clipPlanesCount)
			{
				clipPlanesCount = clipPlanesMaxCount;
				clipPlanesData.resize(4 * clipPlanesMaxCount);
			}
		}

		auto vertexProgramArgs = pass->getVertexProgramParameters();

		if (!vertexProgramArgs->_findNamedConstantDefinition("clipPlanes", false))
			return;

		vertexProgramArgs->setNamedConstant("clipPlanesCount", clipPlanesCount);

		/*
			Each of the follow is possibly from https://forums.ogre3d.org/viewtopic.php?f=2&t=82892
			 * To use
				GpuProgramParameters::_findNamedConstantDefinition together
				GpuProgramParameters::_writeRawConstants to set the data for an array shader uniform variable.
			 * Using Ogre::SceneManager::_markGpuParamsDirty to make sure the params were updated.

			My judgment as a non-lawyer is that the following usage of the two does not violate any copyright
			that may apply to the forum posts at the given web address.
		*/
		auto clipPlanesDefinition = vertexProgramArgs->_findNamedConstantDefinition("clipPlanes", true);
		const auto clipPlanesDefSize = clipPlanesDefinition->elementSize * clipPlanesDefinition->arraySize;

		if (clipPlanesDefSize != clipPlanesData.size())
			throw
				logic_error
				(
					"Internal Kros Error: Def Size Woops with " +
					std::to_string(clipPlanesDefSize) + " != " + std::to_string(clipPlanesData.size()) + "."
				);

		vertexProgramArgs->_writeRawConstants
		(
			clipPlanesDefinition->physicalIndex, clipPlanesData.data(), clipPlanesData.size()
		);

		pass->getFragmentProgramParameters()->setNamedConstant("clipPlanesCount", clipPlanesCount);

		mSceneManager->_setPass(pass, true);
		mSceneManager->_markGpuParamsDirty(Ogre::GpuParamVariability::GPV_ALL);

		if (!hasClipNode)
			passMutable->getUserObjectBindings().setUserAny("Kros_Altered", Ogre::Any(false));
	}
}
