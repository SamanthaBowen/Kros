#include "Compositor.hpp"

#include <boost/qvm/map_mat_mat.hpp>
#include <Unicorn/Utils/Math/euler_angle.hpp>

#include <OgreSceneManager.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include "XrUiSession.hpp"
#include "detail/OgreConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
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
		Pass->setVertexProgram("CompositorLayer_v");
		Pass->setFragmentProgram("CompositorLayer_f");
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
		0.01 * tan(View->GetFov().Top),
		0.01 * tan(View->GetFov().Bottom)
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

namespace
{
	mat<double, 4, 4> GetCameraMatrix(const Space &frameSpace, const View *view)
	{
		const auto intrinsic = view->GetFov().GetIntrinsicCameraMatrix();
		const auto extrinsic = view->GetSpace().GetRelationPose(frameSpace).value().GetParentToSelfTransformationMatrix();

		return intrinsic * extrinsic;
	}

	mat<double, 4, 4> GetCameraMatrix(const LayerViewImage &image)
	{
		const auto intrinsic = image.GetFov().GetIntrinsicCameraMatrix();
		const auto extrinsic = image.GetPose().GetParentToSelfTransformationMatrix();

		return intrinsic * extrinsic;
	}

	mat<double, 4, 4> GetHomographyMatrix(const Space &frameSpace, const View *view, const LayerViewImage &image)
	{
		const auto imagePose = image.GetPose();
		const vec<double, 3> imagePlaneNormal = normalized(inverse(imagePose.Orientation) * vec<double, 3> { 0, 0, -1 });
		const quantity<si::length> imagePlaneDistance = image.GetApproximateDepth() + dot(imagePlaneNormal, imagePose.Position);

		const auto imageExtrinsic = imagePose.GetParentToSelfTransformationMatrix();
		const auto &imageR = del_row_col<2, 2>(imageExtrinsic);
		const auto &imageT = XYZ(row<2>(imageExtrinsic));

		const auto viewPose = view->GetSpace().GetRelationPose(frameSpace).value();
		const auto viewExtrinsic = viewPose.GetParentToSelfTransformationMatrix();
		const auto &viewR = del_row<2>(del_col<2>(viewExtrinsic));
		const auto &viewT = XYZ(row<2>(viewExtrinsic));

		mat<double, 4, 4> result;

		del_row_col<3, 3>(result) =
			imageR * transposed(viewR) -
			mat<double, 3, 3>(col_mat(imageT - imageR * transposed(viewR) * viewT) * row_mat(imagePlaneNormal) / imagePlaneDistance.value());

		row<3>(result) = vec<double, 4> { 0, 0, 0, 1 };
		col<3>(result) = vec<double, 4> { 0, 0, 0, 1 };

		return result;
	}
}

void Compositor::ViewCompositor::CompositorLayer::Update(const Space &frameSpace, const LayerViewImage &image)
{
	shared_ptr<Ogre::Texture> texture = image.GetTexture();
	const auto imageResolution = image.GetResolution();

	if (!texture)
	{
		if (X(imageResolution) != 0 or Y(imageResolution) != 0)
			throw invalid_argument("Non-zero image size with null texture.");

		texture = GetPlaceholderTexture();
	}

	TextureUnitState->setTexture(texture);

	const auto textureResolution = vec<size_t, 2> { texture->getWidth(), texture->getHeight() };

	// Hopefully this usages of a Homography Matrix is correct and not completely wrong.
	const auto transform =
		Ogre::Affine3::getScale(1, -1, 1) *
		ToOgre
		(
			image.GetFov().GetIntrinsicCameraMatrix() *
		//	GetHomographyMatrix(frameSpace, View, image) *
			inverse(View->GetFov().GetIntrinsicCameraMatrix())
		);

	const vec<double, 2> imageInTextureScale = { double(X(imageResolution))/X(textureResolution), double(Y(imageResolution))/Y(textureResolution) };
	Pass->getVertexProgramParameters()->setNamedConstant("imageInTextureScale", ToOgre(imageInTextureScale));

	TextureUnitState->setTextureTransform(transform);
}

Compositor::Compositor(bool mirrorsY)
{
	const auto mirrorY = mirrorsY ? -1.0 : 1.0;

	mScene = XrUiSession::GetInstance().GetOgreRoot()->createSceneManager();
	mRectangle = make_unique<Ogre::Rectangle2D>(true);
	mRectangle->setCorners(-1, 1, 1, -1);
	mRectangle->setUVs(Ogre::Vector2(-0.5, mirrorY * 0.5), Ogre::Vector2(-0.5, mirrorY * -0.5), Ogre::Vector2(0.5, mirrorY * 0.5), Ogre::Vector2(0.5, mirrorY * -0.5));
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

void Compositor::ClearViews()
{
	mViewCompositors.clear();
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
