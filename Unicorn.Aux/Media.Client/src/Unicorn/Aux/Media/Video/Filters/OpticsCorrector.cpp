#include "OpticsCorrector.hpp"

#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>

#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"
#include "Unicorn/Aux/Media/Video/PixelImageEncoding.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Optics;
using namespace Unicorn::Aux::Media::Video::Filters;

OpticsCorrector::OpticsCorrector(const Optics::FrameOpticsState &inputState) :
	mInputState(inputState)
{
}

OpticsCorrector::OpticsCorrector(Optics::FrameOpticsState &&inputState) :
	mInputState(move(inputState))
{
}

poly_flyweight<StreamFormat> OpticsCorrector::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this converter.");
}

poly_flyweight<Frame::Format> OpticsCorrector::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const auto &inputFrameFormat = inputFormat.get();
	const auto &inputImageFormat = inputFrameFormat.GetImageFormat();

	// TODO: How to decide new resolution.

	return inputFormat;
}

namespace
{
	template <typename L, typename R, auto Size>
	vec<decltype(declval<L>() * declval<R>()), Size> cwise_multiply(const vec<L, Size> &lhs, const vec<R, Size> &rhs)
	{
		return diag(diag_mat(lhs) * diag_mat(rhs));
	}
}

void OpticsCorrector::HandleFormatChange(const Control::FormatChange &formatChange)
{
	const auto requiredChannels = mInputState.GetChannels();

	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(formatChange.GetStreamFormat().get().GetElementFormat(Element::Video).get())))
	{
		const auto frameFormat = inputFormatIf->GetFrameFormat();

		if (frameFormat.GetStereoChannels() != requiredChannels)
			throw invalid_argument("Input frame format does not have the same channels as this converter.");

		mUndistortRectifyMaps.resize(requiredChannels.size());

		size_t channelIndex = 0;
		for (const auto channel : mInputState.GetChannels())
		{
			const auto &viewState = mInputState.GetView(channel).State;

			if (viewState.GetProjection() != Projection::Rectilinear)
				throw logic_error("Internal Unicorn Error: No input projection besides Rectilinear is supported.");

			const auto inResolution = frameFormat.GetStereoFormat().GetResolution(channel);
			const auto focalLengthInPixels = cwise_multiply(viewState.GetFocalLengthsBySensorSize(), inResolution);
			const auto principalOffsetInPixels = cwise_multiply(viewState.GetPrincipalOffsetBySensorSize(), inResolution);

			cv::Matx33d cameraMatrix = cv::Matx33d::zeros();
			cameraMatrix(0, 0) = X(focalLengthInPixels);
			cameraMatrix(1, 1) = Y(focalLengthInPixels);
			cameraMatrix(2, 0) = X(principalOffsetInPixels);
			cameraMatrix(2, 1) = Y(principalOffsetInPixels);
			cameraMatrix(2, 2) = 1;

			array<double, 14> distortCoeffs;

			if (const auto &lensDistortionOpt = viewState.GetLensDistortion())
			{
				const auto &lensDistortion = *lensDistortionOpt;

				// OpenCV Rectilinear Coefficient Order = k_1, k_2, p_1, p_2, k_3, k_4, k_5, k_6, s_1, s_2, s_3, s_4, τ_x, τ_y

				const auto &radial = lensDistortion.GetRadial();
				const auto &radialNumerator = radial.GetNumeratorCoefficients();

				get<0>(distortCoeffs) = radialNumerator[0];							// k_1, a radial numerator coefficient
				get<1>(distortCoeffs) = radialNumerator[1];							// k_2, a radial numerator coefficient
				get<2>(distortCoeffs) = X(lensDistortion.GetTangential());			// p_1
				get<3>(distortCoeffs) = Y(lensDistortion.GetTangential());			// p_2
				get<4>(distortCoeffs) = radialNumerator[2];							// k_3, a radial numerator coefficient

				const auto &radialDenominator = radial.GetDenominatorCoefficients();
				get<5>(distortCoeffs) = radialDenominator[0];						// k_4, a radial denominator coefficient
				get<6>(distortCoeffs) = radialDenominator[1];						// k_5, a radial denominator coefficient
				get<7>(distortCoeffs) = radialDenominator[2];						// k_6, a radial denominator coefficient

				const auto &thinPrism = lensDistortion.GetThinPrism();
				get<8>(distortCoeffs) = X(thinPrism[0]);							// s_1
				get<9>(distortCoeffs) = X(thinPrism[1]);							// s_2
				get<10>(distortCoeffs) = Y(thinPrism[0]);							// s_3
				get<11>(distortCoeffs) = Y(thinPrism[1]);							// s_4

				get<12>(distortCoeffs) = X(lensDistortion.GetTilt()) / si::radians;	// τ_x
				get<13>(distortCoeffs) = Y(lensDistortion.GetTilt()) / si::radians;	// τ_y
			}
			else
				distortCoeffs.fill(0);

			// TODO: Enable Stereo Rectify
			cv::Matx33d rectifyMatrix = cv::Matx33d::eye();
			
			// TODO: How to decide new resolution.
			const auto outResolution = inResolution;

			cv::Matx33d newCameraMatrix;
			cv::getOptimalNewCameraMatrix
			(
				cameraMatrix, distortCoeffs,
				cv::Size(X(inResolution), Y(inResolution)),
				1.0,
				cv::Size(X(outResolution), Y(outResolution))
			);

			cv::initUndistortRectifyMap
			(
				cameraMatrix,
				distortCoeffs,
				rectifyMatrix,
				newCameraMatrix,
				cv::Size(X(outResolution), Y(outResolution)),
				CV_32FC2,
				mUndistortRectifyMaps.at(channelIndex),
				cv::noArray()
			);
		}
	}
}

namespace
{
	cv::Mat MakeCvInputMat(Subimage subimage, size_t planeIndex)
	{
		const auto &image = subimage.GetWholeImage();
		const auto &plane = image.GetPlane(planeIndex);
		const auto pixelDataSize = image.GetFormat().GetPlane(planeIndex).PixelDataSize.value();
		const auto dataSlice = subimage.GetPixelsSlice() * pixelDataSize;
		auto bufferSliced = dataSlice(plane.Buffer.ToArrayProxy());
		const auto &imageFormat = image.GetFormat();
		const auto imageResolution = imageFormat.GetResolution();
		const auto imageEncoding = PixelImageEncodingInfo::TryGet(imageFormat.GetEncoding()).value();

		const auto step = dataSlice.is_contiguous() ? cv::Mat::AUTO_STEP : dataSlice.segment() + dataSlice.stride();

		return cv::Mat(Y(imageResolution), X(imageResolution), imageEncoding.GetOpencvMatType(), const_cast<std::byte *>((const std::byte *)(bufferSliced.begin())), step);
	}

	cv::Mat MakeCvOutputMat(Subimage subimage, size_t planeIndex)
	{
		auto &image = subimage.GetWholeImage();
		auto &plane = image.GetPlane(planeIndex);
		const auto pixelDataSize = image.GetFormat().GetPlane(planeIndex).PixelDataSize.value();
		const auto dataSlice = subimage.GetPixelsSlice() * pixelDataSize;
		auto bufferSliced = dataSlice(plane.Buffer.ToArrayProxy());
		const auto &imageFormat = image.GetFormat();
		const auto imageResolution = imageFormat.GetResolution();
		const auto imageEncoding = PixelImageEncodingInfo::TryGet(imageFormat.GetEncoding()).value();

		const auto step = dataSlice.is_contiguous() ? cv::Mat::AUTO_STEP : dataSlice.segment() + dataSlice.stride();

		return cv::Mat(Y(imageResolution), X(imageResolution), imageEncoding.GetOpencvMatType(), (std::byte *)(bufferSliced.begin()), step);
	}
}

void OpticsCorrector::ConvertImpl(Frame &&in, Frame &out)
{
	const auto &outputFormat = out.GetFormat().get();
	const auto &outImageFormat = outputFormat.GetImageFormat();

	for (auto &image : out.GetImages())
	{
		for (size_t p = 0; p < outImageFormat.GetPlanesCount(); ++p)
		{
			auto &plane = image.GetPlane(p);
			plane.Buffer = mBufferPool.Allocate(outImageFormat.GetPlane(p).DataSize.value());
		}
	}

	size_t channelIndex = 0;
	for (const auto channel : mInputState.GetChannels())
	{
		const auto &inSubimage = in.GetSubimage(channel);
		const auto &outSubimage = out.GetSubimage(channel);
		
		auto inMat = MakeCvInputMat(inSubimage, 0);
		auto outMat = MakeCvOutputMat(outSubimage, 0);

		// TODO: Selectable interpolation mode.
		cv::remap(inMat, outMat, mUndistortRectifyMaps.at(channelIndex), cv::noArray(), cv::InterpolationFlags::INTER_LINEAR);

		++channelIndex;
	}
}
