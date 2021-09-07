#include "PictureView.hpp"

#include <algorithm>
#include <boost/qvm/swizzle.hpp>

#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Graphics/detail/FreeImagePicture.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"
#include "Kros/XrUi/Scenes/detail/OgreMaterial.hpp"

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Text;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Graphics;
using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets::Features;

namespace
{
	using PicturePtr = shared_ptr<const Picture>;
}

PictureView::PictureView(const PicturePtr &value) :
	PictureView("Unnamed Picture View", value)
{
}

PictureView::PictureView(const shared_ptr<Source<PicturePtr>> &source) :
	PictureView("Unnamed Picture View", source)
{
}

PictureView::PictureView(path picturePath) :
	PictureView
	(
		make_shared<StorageSource<PicturePtr>>
		(
			make_shared<FreeImagePicture>(make_unique<ifstream>(move(picturePath)))
		)
	)
{
}

PictureView::PictureView(const utf8 &name) :
	PictureView(name, PicturePtr(nullptr))
{
}

PictureView::PictureView(const utf8 &name, const PicturePtr &value) :
	PictureView(name, static_pointer_cast<Source<PicturePtr>>(make_shared<StorageSource<PicturePtr>>(value)))
{
}

PictureView::PictureView(const utf8 &name, const shared_ptr<Source<PicturePtr>> &source) :
	Feature(name, source),
	mRasterized(nullptr),
	mOgreTexture(nullptr),
	mOgreMaterial(nullptr),
	mOgreTus(nullptr),
	mAlignmentSource
	(
		Layout::Alignment
		(
			Layout::AlignmentMode::AutoLogical,
			{{
				Layout::LinearAlignment::Center,
				Layout::LinearAlignment::Center,
				Layout::LinearAlignment::Center
			}}
		)
	),
	mDownscaleModeSource(ScaleMode::Fit),
	mUpscaleModeSource(ScaleMode::Fit),
	//mPixelDensitySource(Density(2160.0 / quantity<length>(3*cm))) // TODO: This may be ridiculously too high.
	mPixelDensitySource(Density(38.0/cm))
{
	UpdatePicture();

	mAlignmentSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateAlignmentAndScaleMode();
		}
	);

	mDownscaleModeSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateAlignmentAndScaleMode();
		}
	);

	mUpscaleModeSource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateAlignmentAndScaleMode();
		}
	);

	mPixelDensitySource.AddValueChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateRasterization();
		}
	);
}

PictureView::~PictureView()
{
	mCanvas = nullptr;
	ClearOgre();
}

Layout::Alignment PictureView::GetAlignment() const
{
	return mAlignmentSource.GetValue();
}

void PictureView::SetAlignment(const Layout::Alignment &alignment)
{
	mAlignmentSource.SetValue(alignment);
}

PictureView::ScaleMode PictureView::GetDownscaleMode() const
{
	return mDownscaleModeSource.GetValue();
}

void PictureView::SetDownscaleMode(PictureView::ScaleMode downscaleMode)
{
	mDownscaleModeSource.SetValue(downscaleMode);
}

PictureView::ScaleMode PictureView::GetUpscaleMode() const
{
	return mUpscaleModeSource.GetValue();
}

void PictureView::SetUpscaleMode(PictureView::ScaleMode upscaleMode)
{
	mUpscaleModeSource.SetValue(upscaleMode);
}

PictureView::Density PictureView::GetPixelDensity() const
{
	return mPixelDensitySource.GetValue();
}

void PictureView::SetPixelDensity(Density pixelDensity)
{
	mPixelDensitySource.SetValue(pixelDensity);
}

void PictureView::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateAlignmentAndScaleMode();
}

void PictureView::HandleThemeChanged()
{
	auto mesh = GetTheme()->GetPlaneCanvasMesh();

	if (mesh)
	{
		mCanvas = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		UpdateRasterization();
		UpdateAlignmentAndScaleMode();
	}
}

void PictureView::HandleValueChanged(const optional<PicturePtr> &oldValue, const optional<PicturePtr> &newValue)
{
	UpdatePicture();
}

void PictureView::ClearOgre()
{
	if (mOgreTexture)
	{
		Ogre::TextureManager::getSingleton().remove(mOgreTexture);
		mOgreTexture = nullptr;
	}

	if (mOgreMaterial)
	{
		Ogre::MaterialManager::getSingleton().remove(mOgreMaterial);
		mOgreMaterial = nullptr;
		mOgreTus = nullptr;
	}
}

void PictureView::UpdatePicture()
{
	constexpr double inf = numeric_limits<double>::infinity();
	vec<Length, 2> pictureSize;

	if (auto value = GetValue())
		pictureSize = *value->GetPhysicalSize();
	else
		pictureSize = { 2*cm, 2*cm }; // TODO: Use theme.

	SetMinimumSize(0.0*m, 0.0*m, 0.0*m);
	SetPreferredSize(X(pictureSize), Y(pictureSize), GetTheme()->GetCaretDepth());
	SetMaximumSize(inf*m, inf*m, inf*m);

	UpdateRasterization();
	UpdateAlignmentAndScaleMode();
}

void PictureView::UpdateRasterization()
{
	ClearOgre();

	if (!mCanvas)
		return;

	if (auto value = GetValue())
	{
		auto &ogreTextureMan = Ogre::TextureManager::getSingleton();
		auto &ogreMaterialMan = Ogre::MaterialManager::getSingleton();

		mRasterized = value->Rasterize(GetPixelDensity());
		auto pixelSize = mRasterized->GetResolution();
		auto pixelCount = mRasterized->GetPixelCount();

		// TODO: Use display ICC Profile?

		mOgreTexture =
			ogreTextureMan.createManual
			(
				"Kros_XrUi_Tex_" + std::to_string(uint64_t(&mOgreTexture)),
				//Theme::ResourceGroupName,
				Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				Ogre::TEX_TYPE_2D,
				X(pixelSize), Y(pixelSize),
				0, // TODO: Ogre::MIP_DEFAULT,
				Ogre::PF_FLOAT32_RGBA,
				Ogre::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE // TODO: Maybe these aren't the best settings.
			);

		static_assert(sizeof(Colora) == sizeof(Rgba<float>));
		auto pixelBuffer = mOgreTexture->getBuffer();
		pixelBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);
		const auto &pixelBox = pixelBuffer->getCurrentLock();
		if (!pixelBox.isConsecutive())
			throw logic_error("Pixel box not consecutive.");
		mRasterized->FillBuffer(*(Colora(*)[])(pixelBox.data));
		for (size_t i = 0; i < pixelCount; ++i)
		{
			Colora &pixel = ((Colora*)(pixelBox.data))[i];
			pixel.Red = clamp(pixel.Red, 0.0f, 1.0f);
			pixel.Green = clamp(pixel.Green, 0.0f, 1.0f);
			pixel.Blue = clamp(pixel.Blue, 0.0f, 1.0f);
			pixel.Alpha = clamp(pixel.Alpha, 0.0f, 1.0f);
		}
		pixelBuffer->unlock();

		if (!mOgreMaterial)
		{
			mOgreMaterial =
				ogreMaterialMan.create
				(
					"Kros_XrUi_Mat_" + std::to_string(uint64_t(&mOgreMaterial)),
					//Theme::ResourceGroupName,
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
				);
			auto p0 = mOgreMaterial->getTechnique(0)->getPass(0);
			mOgreTus = p0->createTextureUnitState();
			mOgreTus->setTextureFiltering(Ogre::TFO_NONE);
			p0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			p0->setDepthWriteEnabled(false);
			p0->setVertexProgram("Textured_v");
			p0->setFragmentProgram("Textured_f");
		}

		mOgreTus->setTexture(mOgreTexture);

		mCanvas->SetMaterial(OgreMaterial(mOgreMaterial));
		mCanvas->SetSpecifiedIsPresented(true);
	}
	else
		mCanvas->SetSpecifiedIsPresented(false);
}

namespace
{
	vec<Length, 2> GetTargetSize
	(
		const vec<Length, 2> &featureSize, const vec<Length, 2> &pictureSize,
		PictureView::ScaleMode scaleMode
	)
	{
		double aspectRatio = X(pictureSize)/Y(pictureSize);

		switch (scaleMode)
		{
			case PictureView::ScaleMode::None:
				return pictureSize;
			case PictureView::ScaleMode::Fit:
				return
					{
						min(X(featureSize), Y(featureSize)*aspectRatio),
						min(Y(featureSize), X(featureSize)/aspectRatio),
					};
			case PictureView::ScaleMode::Stretch:
				return featureSize;
			case PictureView::ScaleMode::Fill:
				return
					{
						max(X(featureSize), Y(featureSize)*aspectRatio),
						max(Y(featureSize), X(featureSize)/aspectRatio),
					};
		}
	}

	vec<Length, 2> GetTargetSize
	(
		const vec<Length, 2> &featureSize, const vec<Length, 2> &pictureSize,
		PictureView::ScaleMode downscaleMode, PictureView::ScaleMode upscaleMode
	)
	{
		auto targetSize = GetTargetSize(featureSize, pictureSize, downscaleMode);
		auto upscaleSize = GetTargetSize(featureSize, pictureSize, upscaleMode);

		if (X(targetSize) > X(pictureSize))
			X(targetSize) = max(X(pictureSize), X(upscaleSize));

		if (Y(targetSize) > Y(pictureSize))
			Y(targetSize) = max(Y(pictureSize), Y(upscaleSize));

		return targetSize;
	}
}

void PictureView::UpdateAlignmentAndScaleMode()
{
	if (!mCanvas)
		return;

	if (mRasterized)
	{
		auto featureSize = GetSize();
		auto pictureSize = *mRasterized->GetPhysicalSize();
		auto targetSize = GetTargetSize(XY(featureSize), pictureSize, GetDownscaleMode(), GetUpscaleMode());

		mCanvas->SetScale
		(
			min(X(targetSize), X(featureSize)),
			min(Y(targetSize), Y(featureSize)),
			1 * si::meters
		);

		vec<Length, 2> canvasSize = XY(mCanvas->GetScale());
		auto alignmentHalf = GetAlignment().GetXYZ(GetEffectiveFlow())/2;

		// Crop
		if (mOgreTus)
		{
			auto cropX = X(targetSize)/X(canvasSize);
			auto cropY = Y(targetSize)/Y(canvasSize);

			mOgreTus->setTextureScroll(X(alignmentHalf)*(1 - 1/cropX), Y(alignmentHalf)*(1 - 1/cropY));
			mOgreTus->setTextureScale(cropX, cropY);
		}

		const auto offX = X(alignmentHalf)*(X(featureSize) - X(canvasSize));
		const auto offY = Y(alignmentHalf)*(Y(featureSize) - Y(canvasSize));
		const auto offZ = Z(alignmentHalf)*Z(featureSize);
		mCanvas->SetPosition(offX, offY, offZ);
	}
}
