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

#include "Compositor.hpp"

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/units/systems/angle/degrees.hpp>
#include <Kros/Utils/Math/euler_angle.hpp>

#include <OgreSceneManager.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTextureManager.h>
#include <OgreRenderTarget.h>
#include <OgreViewport.h>
#include <OgreHardwarePixelBuffer.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Images/Image2d.hpp"

#include "XrUiSession.hpp"
#include "detail/OgreConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Math;
using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Scenes;

namespace
{
	ImageHandle GeneratePlaceholderTexture()
	{
		Image2d image(ElementTraits<Colora>::GetFormat(), 1, 1);

		image.GetPixelBuffer().GetView<Colora>()[0] = Colora(0, 0, 0, 0);
		return Renderer::GetInstance()->MakeImage(move(image));
	}

	ImageHandle GetPlaceholderTexture()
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
	RenderTargetHandle RenderTarget;
	Ogre::Viewport *Viewport;
	std::shared_ptr<Ogre::Material> Material;
	std::vector<std::unique_ptr<CompositorLayer>> Layers;
	bool MirrorsY;

	ViewCompositor(const class View *view, Ogre::Camera *camera, RenderTargetHandle renderTarget, bool mirrorsY) :
		View(view),
		Camera(camera),
		Viewport(nullptr),
		MirrorsY(mirrorsY)
	{
		SetRenderTarget(move(renderTarget));

		auto &materialManager = Ogre::MaterialManager::getSingleton();

		Material = materialManager.create("Kros_XrUi_Mat_" + to_string(uintptr_t(this)), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		Material->getTechnique(0)->removeAllPasses();
	}

	void SetRenderTarget(RenderTargetHandle renderTarget);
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

void Compositor::ViewCompositor::SetRenderTarget(RenderTargetHandle renderTarget)
{
	// TODO: Better memory management of Viewports.
	//if (Viewport)
	//	delete Viewport;

	RenderTarget = move(renderTarget);
	Viewport = RenderTarget.GetOgre()->addViewport(Camera);
	Viewport->setClearEveryFrame(true);
	Viewport->setBackgroundColour(Ogre::ColourValue::Black);
	Viewport->setOverlaysEnabled(false);
	Viewport->setAutoUpdated(false);
}

void Compositor::ViewCompositor::Render(Ogre::Rectangle2D *rectangle, Ogre::Camera *camera, const vector<LayerFrame> &layerFrames)
{
	const auto mirrorY = MirrorsY ? -1.0 : 1.0;

	rectangle->setUVs(Ogre::Vector2(-0.5, mirrorY * 0.5), Ogre::Vector2(-0.5, mirrorY * -0.5), Ogre::Vector2(0.5, mirrorY * 0.5), Ogre::Vector2(0.5, mirrorY * -0.5));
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

	// TODO: Is this necessary?
	RenderTarget.GetOgre()->update();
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

	mat<double, 4, 4> GetHomographyMatrix(const Pose &imagePoseInView, quantity<si::length> imageApproximateDepth)
	{
		const auto viewPoseInImage = Pose().RelativeTo(imagePoseInView);

		const vec<double, 3> imagePlaneNormal = normalized(imagePoseInView.Orientation * vec<double, 3> { 0, 0, 1 });
		const quantity<si::length> imagePlaneDistance = imageApproximateDepth + dot(-imagePlaneNormal, imagePoseInView.Position);

		const auto &imageR = convert_to<mat<double, 3, 3>>(viewPoseInImage.Orientation);
		const vec<double, 3> imageT = viewPoseInImage.Position / si::meters;

		mat<double, 4, 4> result;

		/*
		del_row_col<3, 3>(result) =
			imageR * transposed(viewR) -
			mat<double, 3, 3>(col_mat(imageT - imageR * transposed(viewR) * viewT) * row_mat(imagePlaneNormal) / imagePlaneDistance.value());
		*/

		del_row_col<3, 3>(result) = imageR - mat<double, 3, 3>(col_mat(imageT) * row_mat(imagePlaneNormal)) / imagePlaneDistance.value();

		del_row_col<3, 3>(result) = diag_mat(vec<double, 3> { 1, 1, -1 }) * del_row_col<3, 3>(result) * diag_mat(vec<double, 3> { 1, 1, -1 });

		row<3>(result) = vec<double, 4> { 0, 0, 0, 1 };
		col<3>(result) = vec<double, 4> { 0, 0, 0, 1 };

		return result;
	}

	mat<double, 4, 4> GetHomographyMatrix(const Space &frameSpace, const View *view, const LayerViewImage &image)
	{
		return
			GetHomographyMatrix
			(
				frameSpace.OffsetBy(image.GetPose()).GetRelationPose(view->GetSpace()).value(),
				image.GetApproximateDepth()
			);
	}

	double InMeters(quantity<si::length> length)
	{
		return length.value();
	}

	double InDegrees(quantity<si::plane_angle> radians)
	{
		return quantity<degree::plane_angle>(radians).value();
	}

	mat<double, 4, 4> GetMatrix
	(
		const Pose &imagePose,
		const Fov &imageFov,
		quantity<si::length> imageApproximateDepth,
		const Pose &viewPose,
		const Fov &viewFov
	)
	{
		const auto imageIntrinsic = imageFov.GetIntrinsicCameraMatrix();
		const auto viewIntrinsic = viewFov.GetIntrinsicCameraMatrix();
		const auto homography = GetHomographyMatrix(imagePose.RelativeTo(viewPose), imageApproximateDepth);

		// Hopefully this usage of a Homography Matrix is correct and not completely wrong.
		const auto transform =
			imageIntrinsic *
			homography *
			inverse(viewIntrinsic);

		/*
		cout << "Camera with Input Image" << endl;
		cout << "    X =                        " << InMeters(X(imagePose.Position)) << "m" << endl;
		cout << "    Y =                        " << InMeters(Y(imagePose.Position)) << "m" << endl;
		cout << "    Z =                        " << InMeters(Z(imagePose.Position)) << "m" << endl;
		cout << "    Roll =                     " << InDegrees(euler_angle(imagePose.Orientation).Roll) << "°" << endl;
		cout << "    Pitch =                    " << InDegrees(euler_angle(imagePose.Orientation).Pitch) << "°" << endl;
		cout << "    Yaw =                      " << InDegrees(euler_angle(imagePose.Orientation).Yaw) << "°" << endl;
		cout << "    FOV Left =                 " << InDegrees(imageFov.Left) << "°" << endl;
		cout << "    FOV Right =                " << InDegrees(imageFov.Right) << "°" << endl;
		cout << "    FOV Bottom =               " << InDegrees(imageFov.Bottom) << "°" << endl;
		cout << "    FOV Top =                  " << InDegrees(imageFov.Top) << "°" << endl;
		cout << "    Approximate Object Depth = " << double(imageApproximateDepth / si::meters) << "m" << endl;
		cout << "Camera with Generated Image" << endl;
		cout << "    X =                        " << InMeters(X(viewPose.Position)) << "m" << endl;
		cout << "    Y =                        " << InMeters(Y(viewPose.Position)) << "m" << endl;
		cout << "    Z =                        " << InMeters(Z(viewPose.Position)) << "m" << endl;
		cout << "    Roll =                     " << InDegrees(euler_angle(viewPose.Orientation).Roll) << "°" << endl;
		cout << "    Pitch =                    " << InDegrees(euler_angle(viewPose.Orientation).Pitch) << "°" << endl;
		cout << "    Yaw =                      " << InDegrees(euler_angle(viewPose.Orientation).Yaw) << "°" << endl;
		cout << "    FOV Left =                 " << InDegrees(viewFov.Left) << "°" << endl;
		cout << "    FOV Right =                " << InDegrees(viewFov.Right) << "°" << endl;
		cout << "    FOV Bottom =               " << InDegrees(viewFov.Bottom) << "°" << endl;
		cout << "    FOV Top =                  " << InDegrees(viewFov.Top) << "°" << endl;
		*/
		/*
		cout << "Camera with Input Image Intrinic Matrix = " << endl
			<< "⎡ " << A00(imageIntrinsic) << " " << A01(imageIntrinsic) << " " << A02(imageIntrinsic) << " " << A03(imageIntrinsic) << " ⎤" << endl
			<< "⎢ " << A10(imageIntrinsic) << " " << A11(imageIntrinsic) << " " << A12(imageIntrinsic) << " " << A13(imageIntrinsic) << " ⎥" << endl
			<< "⎢ " << A20(imageIntrinsic) << " " << A21(imageIntrinsic) << " " << A22(imageIntrinsic) << " " << A23(imageIntrinsic) << " ⎥" << endl
			<< "⎣ " << A30(imageIntrinsic) << " " << A31(imageIntrinsic) << " " << A32(imageIntrinsic) << " " << A33(imageIntrinsic) << " ⎦" << endl;
		cout << "Camera with Generated Image Intrinic Matrix = " << endl
			<< "⎡ " << A00(viewIntrinsic) << " " << A01(viewIntrinsic) << " " << A02(viewIntrinsic) << " " << A03(viewIntrinsic) << " ⎤" << endl
			<< "⎢ " << A10(viewIntrinsic) << " " << A11(viewIntrinsic) << " " << A12(viewIntrinsic) << " " << A13(viewIntrinsic) << " ⎥" << endl
			<< "⎢ " << A20(viewIntrinsic) << " " << A21(viewIntrinsic) << " " << A22(viewIntrinsic) << " " << A23(viewIntrinsic) << " ⎥" << endl
			<< "⎣ " << A30(viewIntrinsic) << " " << A31(viewIntrinsic) << " " << A32(viewIntrinsic) << " " << A33(viewIntrinsic) << " ⎦" << endl;
		*/
		/*
		cout << "Homography Matrix = " << endl
			<< "⎡ " << A00(homography) << " " << A01(homography) << " " << A02(homography) << " " << A03(homography) << " ⎤" << endl
			<< "⎢ " << A10(homography) << " " << A11(homography) << " " << A12(homography) << " " << A13(homography) << " ⎥" << endl
			<< "⎢ " << A20(homography) << " " << A21(homography) << " " << A22(homography) << " " << A23(homography) << " ⎥" << endl
			<< "⎣ " << A30(homography) << " " << A31(homography) << " " << A32(homography) << " " << A33(homography) << " ⎦" << endl;
		cout << "Complete Matrix = " << endl
			<< "⎡ " << A00(transform) << " " << A01(transform) << " " << A02(transform) << " " << A03(transform) << " ⎤" << endl
			<< "⎢ " << A10(transform) << " " << A11(transform) << " " << A12(transform) << " " << A13(transform) << " ⎥" << endl
			<< "⎢ " << A20(transform) << " " << A21(transform) << " " << A22(transform) << " " << A23(transform) << " ⎥" << endl
			<< "⎣ " << A30(transform) << " " << A31(transform) << " " << A32(transform) << " " << A33(transform) << " ⎦" << endl;

		vec<double, 4> uvIn = { 0.25, 0.25, 1, 1 };
		vec<double, 4> uvOut = transform*uvIn;
		
		cout
			<< "  ⎡ " << X(uvIn) << " ⎤   ⎡ " << X(uvOut) << " ⎤" << endl
			<< "M ⎢ " << Y(uvIn) << " ⎥ = ⎢ " << Y(uvOut) << " ⎥" << endl
			<< "  ⎢ " << Z(uvIn) << " ⎥   ⎢ " << Z(uvOut) << " ⎥" << endl
			<< "  ⎣ " << W(uvIn) << " ⎦   ⎣ " << W(uvOut) << " ⎦" << endl;
		cout
			<< "            ⎡ " << X(uvOut)/Z(uvOut) << " ⎤" << endl
			<< "projected = ⎢ " << Y(uvOut)/Z(uvOut) << " ⎥" << endl
			<< "            ⎢ " << Z(uvOut)/Z(uvOut) << " ⎥" << endl
			<< "            ⎣ " << W(uvOut) << " ⎦" << endl;
		cout << endl;
		*/

		return transform;
	}

	mat<double, 4, 4> GetMatrix(const Space &frameSpace, const View *view, const LayerViewImage &image)
	{
		const auto imagePose = image.GetPose();
		const auto imageFov = image.GetFov();
		const auto imageApproximateDepth = image.GetApproximateDepth();
		const auto viewPose = view->GetSpace().GetRelationPose(frameSpace).value();
		const auto viewFov = view->GetFov();

		/*
		imageFov.Left = quantity<si::plane_angle>(-10 * degree::degrees);
		imageFov.Right = quantity<si::plane_angle>(20 * degree::degrees);
		imageFov.Bottom = quantity<si::plane_angle>(-45 * degree::degrees);
		imageFov.Top = quantity<si::plane_angle>(30 * degree::degrees);
		imageApproximateDepth = 3 * si::meters;
		X(viewPose.Position) = 1 * si::meters;
		Y(viewPose.Position) = -2 * si::meters;
		Z(viewPose.Position) = 0.5 * si::meters;

		euler_angle viewOrientation;
		viewOrientation.Roll = quantity<si::plane_angle>(10 * degree::degrees);
		viewOrientation.Pitch = quantity<si::plane_angle>(-20 * degree::degrees);
		viewOrientation.Yaw = quantity<si::plane_angle>(30 * degree::degrees);
		viewPose.Orientation = viewOrientation;

		viewFov.Left = quantity<si::plane_angle>(-30 * degree::degrees);
		viewFov.Right = quantity<si::plane_angle>(45 * degree::degrees);
		viewFov.Bottom = quantity<si::plane_angle>(-20 * degree::degrees);
		viewFov.Top = quantity<si::plane_angle>(10 * degree::degrees);
		*/

		return
			GetMatrix
			(
				imagePose,
				imageFov,
				imageApproximateDepth,
				viewPose,
				viewFov
			);
	}
}

void Compositor::ViewCompositor::CompositorLayer::Update(const Space &frameSpace, const LayerViewImage &image)
{
	auto texture = image.GetImage();
	const auto imageResolution = image.GetResolution();

	if (!texture)
	{
		if (X(imageResolution) != 0 or Y(imageResolution) != 0)
			throw invalid_argument("Non-zero image size with null texture.");

		texture = GetPlaceholderTexture();
	}

	TextureUnitState->setTexture(texture.GetOgre());

	const vec<size_t, 2> textureResolution = XY(texture.GetFormat().Shape.Resolution);
	
	/*
	const auto transform =
		Ogre::Affine3::getScale(1, -1, 1) *
		ToOgre
		(
			image.GetFov().GetIntrinsicCameraMatrix() *
			//GetHomographyMatrix(frameSpace, View, image) *
			inverse(View->GetFov().GetIntrinsicCameraMatrix())
		);
	*/

	const auto transform =
		Ogre::Affine3::getScale(1, -1, 1) *
		ToOgre(GetMatrix(frameSpace, View, image));

	const vec<double, 2> imageInTextureScale = { double(X(imageResolution))/X(textureResolution), double(Y(imageResolution))/Y(textureResolution) };
	Pass->getVertexProgramParameters()->setNamedConstant("imageInTextureScale", ToOgre(imageInTextureScale));

	TextureUnitState->setTextureTransform(transform);
}

Compositor::Compositor()
{
	mScene = XrUiSession::GetInstance().GetOgreRoot()->createSceneManager();
	mRectangle = make_unique<Ogre::Rectangle2D>(true);
	mRectangle->setCorners(-1, 1, 1, -1);
	mRectangle->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	mScene->getRootSceneNode()->attachObject(mRectangle.get());

	mCamera = mScene->createCamera("Kros_XrUi_" + to_string(uintptr_t(this)) + "_Camera");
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

void Compositor::SetViewRenderTarget(const View *view, RenderTargetHandle renderTarget, bool mirrorsY)
{
	if (mViewCompositors.count(view))
		mViewCompositors.at(view)->SetRenderTarget(move(renderTarget));
	else
		mViewCompositors.emplace(view, make_unique<ViewCompositor>(view, mCamera, move(renderTarget), mirrorsY));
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
