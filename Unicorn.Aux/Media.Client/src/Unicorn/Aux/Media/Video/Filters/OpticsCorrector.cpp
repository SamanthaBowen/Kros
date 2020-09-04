#include "OpticsCorrector.hpp"

#include <boost/qvm/mat_access.hpp>
#include <boost/qvm/mat_operations.hpp>

#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>

#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"
#include "Unicorn/Aux/Media/Video/PixelImageEncoding.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Geometry;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Optics;
using namespace Unicorn::Aux::Media::Video::Filters;

OpticsCorrector::OpticsCorrector(const Optics::FrameOpticalState &inputState, bool stereoRectifies) :
	mInputState(inputState),
	mStereoRectifies(stereoRectifies)
{
}

OpticsCorrector::OpticsCorrector(Optics::FrameOpticalState &&inputState, bool stereoRectifies) :
	mInputState(move(inputState)),
	mStereoRectifies(stereoRectifies)
{
}

const Optics::FrameOpticalState &OpticsCorrector::GetInputState() const
{
	return mInputState;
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

	struct OpencvIntrinsic
	{
		cv::Matx33d CameraMatrix;
		array<double, 14> DistortCoeffs;

		OpencvIntrinsic(const ViewOpticalState &intrinsic, const vec<size_t, 2> inResolution)
		{
			if (intrinsic.GetProjection() != Projection::Rectilinear)
				throw logic_error("Internal Unicorn Error: No input projection besides Rectilinear is supported.");

			const auto focalLengthInPixels = cwise_multiply(intrinsic.GetFocalLengthsBySensorSize(), inResolution);
			const auto principalOffsetInPixels = cwise_multiply(intrinsic.GetPrincipalOffsetBySensorSize(), inResolution);

			CameraMatrix = cv::Matx33d::zeros();

			// cv::Matx33d operator () has row then column.
			// Opencv considers imageSize/2 to be the center, not (0, 0).
			CameraMatrix(0, 0) = X(focalLengthInPixels);
			CameraMatrix(1, 1) = Y(focalLengthInPixels);
			CameraMatrix(0, 2) = X(principalOffsetInPixels) + X(inResolution)/2;
			CameraMatrix(1, 2) = -Y(principalOffsetInPixels) + Y(inResolution)/2;
			CameraMatrix(2, 2) = 1;

			if (const auto &lensDistortionOpt = intrinsic.GetLensDistortion())
			{
				const auto &lensDistortion = *lensDistortionOpt;

				// OpenCV Rectilinear Coefficient Order = k_1, k_2, p_1, p_2, k_3, k_4, k_5, k_6, s_1, s_2, s_3, s_4, τ_x, τ_y

				const auto &radial = lensDistortion.GetRadial();
				const auto &radialNumerator = radial.GetNumeratorCoefficients();

				get<0>(DistortCoeffs) = radial.GetNumeratorCoefficient(0);			// k_1, a radial numerator coefficient
				get<1>(DistortCoeffs) = radial.GetNumeratorCoefficient(1);			// k_2, a radial numerator coefficient

				// TODO: Does Y(tangential) need to be negated?
				get<2>(DistortCoeffs) = X(lensDistortion.GetTangential());			// p_1
				get<3>(DistortCoeffs) = Y(lensDistortion.GetTangential());			// p_2

				get<4>(DistortCoeffs) = radial.GetNumeratorCoefficient(2);			// k_3, a radial numerator coefficient

				const auto &radialDenominator = radial.GetDenominatorCoefficients();
				get<5>(DistortCoeffs) = radial.GetDenominatorCoefficient(0);		// k_4, a radial denominator coefficient
				get<6>(DistortCoeffs) = radial.GetDenominatorCoefficient(1);		// k_5, a radial denominator coefficient
				get<7>(DistortCoeffs) = radial.GetDenominatorCoefficient(2);		// k_6, a radial denominator coefficient

				const auto &thinPrism = lensDistortion.GetThinPrism();
				const auto thinPrism0 = thinPrism.GetCoefficient(0);
				const auto thinPrism1 = thinPrism.GetCoefficient(1);
				get<8>(DistortCoeffs) = X(thinPrism0);								// s_1
				get<9>(DistortCoeffs) = X(thinPrism1);								// s_2
				get<10>(DistortCoeffs) = Y(thinPrism0);								// s_3
				get<11>(DistortCoeffs) = Y(thinPrism1);								// s_4

				get<12>(DistortCoeffs) = X(lensDistortion.GetTilt()) / si::radians;	// τ_x
				get<13>(DistortCoeffs) = Y(lensDistortion.GetTilt()) / si::radians;	// τ_y
			}
			else
				DistortCoeffs.fill(0);
		}
	};

	cv::Vec3d ToOpencvVec(const vec<double, 3> &bq)
	{
		return cv::Vec3d(X(bq), Y(bq), Z(bq));
	}

	cv::Matx33d ToOpencvMat(const mat<double, 3, 3> &bq)
	{
		cv::Matx33d ocv;

		ocv(0, 0) = A<0, 0>(bq);
		ocv(0, 1) = A<0, 1>(bq);
		ocv(0, 2) = A<0, 2>(bq);
		ocv(1, 0) = A<1, 0>(bq);
		ocv(1, 1) = A<1, 1>(bq);
		ocv(1, 2) = A<1, 2>(bq);
		ocv(2, 0) = A<2, 0>(bq);
		ocv(2, 1) = A<2, 1>(bq);
		ocv(2, 2) = A<2, 2>(bq);

		return ocv;
	}
}

void OpticsCorrector::HandleFormatChange(const Control::FormatChange &formatChange)
{
	const auto channels = mInputState.GetChannels();

	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(formatChange.GetStreamFormat().get().GetElementFormat(Element::Video).get())))
	{
		const auto frameFormat = inputFormatIf->GetFrameFormat();
		const auto stereoFormat = frameFormat.GetStereoFormat();

		if (frameFormat.GetStereoChannels() != channels)
			throw invalid_argument("Input frame format does not have the same channels as this converter.");

		mUndistortRectifyMaps.resize(channels.size());

		unordered_map<StereoChannel, OpencvIntrinsic> opencvIntrinsics;

		for (const auto channel : mInputState.GetChannels())
		{
			const auto inResolution = stereoFormat.GetResolution(channel);

			opencvIntrinsics.emplace(piecewise_construct, forward_as_tuple(channel), forward_as_tuple(mInputState.GetView(channel).GetIntrinsic(), inResolution));
		}

		bool stereoRectifies = false;
		cv::Matx33d leftRectify;
		cv::Matx33d rightRectify;

		// If Stereo, calculate stereo offset.
		if (mStereoRectifies and channels.superset_of(StereoChannelSet::Stereo))
		{
			// TODO: Stereo rectify seems to make things much worse. Fix this.

			const auto &leftView = mInputState.GetView(StereoChannel::Left);
			const auto &rightView = mInputState.GetView(StereoChannel::Right);

			const auto leftCenter = leftView.GetCenter();
			const auto rightCenter = rightView.GetCenter();

			// If Virtual Image Origin is not available, the camera Center might be close enough.
			if (leftCenter and rightCenter)
			{
				const auto stereoOffset = rightCenter->RelativeTo(*leftCenter);
				const auto &leftIntrinsic = opencvIntrinsics.at(StereoChannel::Left);
				const auto &rightIntrinsic = opencvIntrinsics.at(StereoChannel::Right);

				const auto inResolution = stereoFormat.GetResolution(StereoChannel::Right);

				if (stereoFormat.GetResolution(StereoChannel::Left) != inResolution)
					throw std::logic_error("Different resoltuions for left and right stereo channels not supported.");

				cv::Matx34d projectionLeft;
				cv::Matx34d projectionRight;
				cv::Matx44d disparityToDepth;

				// TODO: Extrinic Matrix is inverse of Camera Pose! Fix this both here and loading optic view poses from config files.

				cv::stereoRectify
				(
					leftIntrinsic.CameraMatrix,
					leftIntrinsic.DistortCoeffs,
					rightIntrinsic.CameraMatrix,
					rightIntrinsic.DistortCoeffs,
					cv::Size2i(X(inResolution), Y(inResolution)),
					ToOpencvMat(convert_to<mat<double, 3, 3>>(stereoOffset.Orientation)),
					ToOpencvVec(stereoOffset.Position / si::meters), // TODO: Does this need to be negated and rotated by inverse of orientation?
					leftRectify,
					rightRectify,
					projectionLeft,
					projectionRight,
					disparityToDepth,
					cv::CALIB_ZERO_DISPARITY, // TODO: Should this flag be used?
					0
				);

				stereoRectifies = true;
			}
		}

		size_t channelIndex = 0;
		for (const auto channel : channels)
		{
			const auto &opencvInstrinic = opencvIntrinsics.at(channel);

			cv::Matx33d rectifyMatrix;
			
			if (stereoRectifies and (channel == StereoChannel::Left))
				rectifyMatrix = leftRectify;
			else if (stereoRectifies and (channel == StereoChannel::Right))
				rectifyMatrix = rightRectify;
			else
				rectifyMatrix = cv::Matx33d::eye();
			
			const auto inResolution = stereoFormat.GetResolution(channel);
			// TODO: How to decide new resolution.
			const auto outResolution = inResolution;

			cv::Matx33d newCameraMatrix =
				cv::getOptimalNewCameraMatrix
				(
					opencvInstrinic.CameraMatrix, opencvInstrinic.DistortCoeffs,
					cv::Size(X(inResolution), Y(inResolution)),
					0,
					cv::Size(X(outResolution), Y(outResolution))
				);

			cv::initUndistortRectifyMap
			(
				opencvInstrinic.CameraMatrix, opencvInstrinic.DistortCoeffs,
				rectifyMatrix,
				newCameraMatrix,
				cv::Size(X(outResolution), Y(outResolution)),
				CV_32FC2,
				mUndistortRectifyMaps.at(channelIndex),
				cv::noArray()
			);

			++channelIndex;
		}
	}
	else
		throw logic_error("Format not support.");
}

namespace
{
	cv::Mat MakeCvInputMat(ConstSubimage subimage, size_t planeIndex)
	{
		const auto &image = subimage.GetWholeImage();
		const auto &plane = image.GetPlane(planeIndex);
		const auto dataSlice = subimage.GetPlaneDataSlice(planeIndex);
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
		const auto dataSlice = subimage.GetPlaneDataSlice(planeIndex);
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
