#include "Compositor.hpp"

#include <Unicorn/Utils/Math/euler_angle.hpp>

#include <OgreSceneManager.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include "XrUiSession.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;

namespace
{
	shared_ptr<Ogre::Texture> GeneratePlaceholderTexture()
	{
		auto instance =
			Ogre::TextureManager::getSingleton()
				.createManual
				(
					"Texture_" + to_string(uintptr_t(&GeneratePlaceholderTexture)),
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
					Ogre::TEX_TYPE_2D,
					1, 1, 1, 0,
					Ogre::PixelFormat::PF_R8G8B8A8,
					Ogre::TextureUsage::TU_STATIC_WRITE_ONLY
				);

		Ogre::HardwarePixelBufferSharedPtr buffer = instance->getBuffer();

		buffer->lock(Ogre::HardwareBuffer::HBL_WRITE_ONLY);
		const auto &pixelBox = buffer->getCurrentLock();

		Ogre::PixelUtil::packColour(Ogre::ColourValue(0, 0, 0, 9), instance->getFormat(), pixelBox.data);

		buffer->unlock();

		return instance;
	}

	shared_ptr<Ogre::Texture> GetPlaceholderTexture()
	{
		static auto instance = GeneratePlaceholderTexture();

		return instance;
	}
}

struct Compositor::ViewCompositor
{
	struct CompositorLayer;

	const class View *View;
	Ogre::Camera *Camera;
	Ogre::RenderTarget *RenderTarget;
	Ogre::Viewport *Viewport;
	std::shared_ptr<Ogre::Material> Material;
	std::vector<std::unique_ptr<CompositorLayer>> Layers;

	ViewCompositor(const class View *view, Ogre::Camera *camera, Ogre::RenderTarget *renderTarget) :
		View(view),
		Camera(camera),
		Viewport(nullptr)
	{
		SetRenderTarget(renderTarget);

		auto &materialManager = Ogre::MaterialManager::getSingleton();

		Material = materialManager.create("Unicorn_Xr_Mat_" + to_string(uintptr_t(this)), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		Material->getTechnique(0)->removeAllPasses();
	}

	void SetRenderTarget(Ogre::RenderTarget *renderTarget);
	void Render(Ogre::Rectangle2D *rectangle, Ogre::Camera *camera, const std::vector<LayerFrame> &layerFrames);
};

struct Compositor::ViewCompositor::CompositorLayer
{
	const class View *View;
	Ogre::Pass *Pass;
	Ogre::TextureUnitState *TextureUnitState;

	CompositorLayer(const class View *view, Ogre::Technique *technique)
	{
		View = view;
		Pass = technique->createPass();
		Pass->setIlluminationStage(Ogre::IS_AMBIENT);
		Pass->setVertexProgram("Textured_v");
		Pass->setFragmentProgram("Textured_f");
		Pass->setDepthCheckEnabled(false);
		Pass->setDepthWriteEnabled(true);
		Pass->setSceneBlending(Ogre::SceneBlendType::SBT_TRANSPARENT_ALPHA);

		TextureUnitState = Pass->createTextureUnitState();
		TextureUnitState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

		// Have area outside of texture be totally transparent.
		TextureUnitState->setTextureAddressingMode(Ogre::TextureAddressingMode::TAM_BORDER);
		TextureUnitState->setTextureBorderColour(Ogre::ColourValue(0, 0, 0, 0));
	}

	~CompositorLayer()
	{
		Pass->getParent()->removePass(Pass->getIndex());
	}

	void Update(const Space &frameSpace, const LayerViewImage &image);
};

void Compositor::ViewCompositor::SetRenderTarget(Ogre::RenderTarget *renderTarget)
{
	if (Viewport)
		delete Viewport;

	RenderTarget = renderTarget;
	Viewport = RenderTarget->addViewport(Camera);
	Viewport->setClearEveryFrame(true);
	Viewport->setBackgroundColour(Ogre::ColourValue::Black);
	Viewport->setOverlaysEnabled(false);
	Viewport->setAutoUpdated(false);
}

void Compositor::ViewCompositor::Render(Ogre::Rectangle2D *rectangle, Ogre::Camera *camera, const vector<LayerFrame> &layerFrames)
{
	rectangle->setMaterial(Material);

	camera->setFrustumExtents
	(
		0.01 * tan(View->GetFov().Left),
		0.01 * tan(View->GetFov().Right),
		0.01 * tan(View->GetFov().Up),
		0.01 * tan(View->GetFov().Down)
	);

	camera->setAspectRatio(View->GetAspectRatio());

	// Resizing the Composition Layer list.
	if (Layers.size() < layerFrames.size())
	{
		while (Layers.size() < layerFrames.size())
			Layers.push_back(make_unique<CompositorLayer>(View, Material->getTechnique(0)));
	}
	else if (Layers.size() > layerFrames.size())
		Layers.resize(layerFrames.size());

	for (size_t i = 0; i < layerFrames.size(); ++i)
	{
		auto &layer = Layers.at(i);
		auto &layerFrame = layerFrames.at(i);
		auto &image = layerFrame.GetViewImage(View);

		layer->Update(layerFrame.GetSpace(), image);
	}

	Viewport->update();
}

void Compositor::ViewCompositor::CompositorLayer::Update(const Space &frameSpace, const LayerViewImage &image)
{
	const euler_angle orientation = frameSpace.GetRelationOrientation(View->GetSpace()).value() * image.GetPose().Orientation;

	shared_ptr<Ogre::Texture> texture = image.GetTexture();
	const auto imageResolution = image.GetResolution();

	if (!texture)
	{
		if (X(imageResolution) != 0 or Y(imageResolution) != 0)
			throw invalid_argument("Non-zero image size with null texture.");

		texture = GetPlaceholderTexture();
	}

	const auto textureResolution = vec<size_t, 2> { texture->getWidth(), texture->getHeight() };
	const auto viewResolution = View->GetRecommendedImageResolution();

	TextureUnitState->setTexture(texture);

	const vec<double, 2> imageInTextureScale = { double(X(imageResolution))/X(textureResolution), double(Y(imageResolution))/Y(textureResolution) };

	// TODO: This may be broken if either FOV is inverted (e.g. Left angle is positive and right angle is negative).
	const auto imageFov = image.GetFov();
	const auto viewFov = View->GetFov();

	const auto imageFovWidth = tan(imageFov.Right) - tan(imageFov.Left);
	const auto imageFovHeight = tan(imageFov.Up) - tan(imageFov.Down);

	vec<double, 2> imageFovOffset;
	X(imageFovOffset) = (tan(imageFov.Right) + tan(imageFov.Left))/2;
	Y(imageFovOffset) = (tan(imageFov.Up) + tan(imageFov.Down))/2;

	vec<double, 2> viewFovOffset;
	X(viewFovOffset) = (tan(viewFov.Right) + tan(viewFov.Left))/2;
	Y(viewFovOffset) = (tan(viewFov.Up) + tan(viewFov.Down))/2;

	const auto viewFovWidth = tan(viewFov.Right) - tan(viewFov.Left);
	const auto viewFovHeight = tan(viewFov.Up) - tan(viewFov.Down);
	
	// It's easier to figure out the inverse transformation (imagining transforming the image itself) rather than the coordinate transform.
	const auto inverseTransform =
		Ogre::Affine3::getTrans(0.5, 0.5, 0) *
		Ogre::Affine3::getScale(1.0/viewFovWidth, 1.0/viewFovHeight, 1) *
		Ogre::Affine3::getTrans(-X(viewFovOffset), Y(viewFovOffset), 1) *
		Ogre::Affine3::getTrans(-tan(orientation.Yaw), -tan(orientation.Pitch), 0) *
		Ogre::Affine3(Ogre::Vector3::ZERO, Ogre::Quaternion(Ogre::Radian(orientation.Roll / si::radians), Ogre::Vector3::UNIT_Z)) *
		Ogre::Affine3::getTrans(X(imageFovOffset), -Y(imageFovOffset), 0) *
		Ogre::Affine3::getScale(imageFovWidth, imageFovHeight, 1) *
		Ogre::Affine3::getTrans(-0.5, -0.5, 0) *
		Ogre::Affine3::getScale(1.0/X(imageInTextureScale), 1.0/Y(imageInTextureScale), 1);

	TextureUnitState->setTextureTransform(inverseTransform.inverse());
}

Compositor::Compositor()
{
	mScene = XrUiSession::GetInstance().GetOgreRoot()->createSceneManager();
	mRectangle = make_unique<Ogre::Rectangle2D>(true);
	mRectangle->setCorners(-1, 1, 1, -1);
	mRectangle->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	mScene->getRootSceneNode()->attachObject(mRectangle.get());

	mCamera = mScene->createCamera("Unicorn_Xr_" + to_string(uintptr_t(this)) + "_Camera");
	mCamera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	mCamera->setNearClipDistance(0.01);
	mScene->getRootSceneNode()->attachObject(mCamera);
}

Compositor::~Compositor()
{
	mRectangle.reset();
	XrUiSession::GetInstance().GetOgreRoot()->destroySceneManager(mScene);
}

void Compositor::SetViewRenderTarget(const View *view, Ogre::RenderTarget *renderTarget)
{
	if (mViewCompositors.count(view))
		mViewCompositors.at(view)->SetRenderTarget(renderTarget);
	else
		mViewCompositors.emplace(view, make_unique<ViewCompositor>(view, mCamera, renderTarget));
}

void Compositor::Render(const vector<LayerFrame> &layerFrames)
{
	for (const auto &viewCompositorPair : mViewCompositors)
		viewCompositorPair.second->Render(mRectangle.get(), mCamera, layerFrames);
}

void Compositor::Render(vector<LayerFrame> &&layerFrames)
{
	// TODO: Optimize by moving images. For now, we just pass frames as ref-to-const.

	for (const auto &viewCompositorPair : mViewCompositors)
		viewCompositorPair.second->Render(mRectangle.get(), mCamera, (const vector<LayerFrame> &)layerFrames);
}
