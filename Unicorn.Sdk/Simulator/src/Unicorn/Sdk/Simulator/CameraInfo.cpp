#include "CameraInfo.hpp"

#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>

#include <Unicorn/Aux/Media/Video/IntraframeFormat.hpp>
#include <Unicorn/Aux/Media/Sources/V4lSource.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux;
using namespace Unicorn::Aux::Media::Sources;
using namespace Unicorn::Aux::Media::Video;

using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Sdk::Simulator;

namespace
{
	bool TrySetFormats(V4lSource &source)
	{
		return false;
	}

	template <typename T0, typename... TR>
	bool TrySetFormats(V4lSource &source, const T0& format0, const TR&... formatsR)
	{
		if (source.TrySetFormat(format0))
			return true;
		else
			return TrySetFormats(source, formatsR...);
	}

	IntraframeFormat GetVideoFormat(ImageEncoding encoding, uint32_t width, uint32_t height)
	{
		return
			IntraframeFormat
			(
				FrameFormat::GetFormat(encoding, { width, height }, IccProfile::GetSrgbProfile())
			);
	}

	IntraframeFormat GetVideoFormat(ImageEncoding encoding, uint32_t width, uint32_t height, int32_t fps)
	{
		return
			IntraframeFormat
			(
				FrameFormat::GetFormat(encoding, { width, height }, IccProfile::GetSrgbProfile()),
				IntraframeFormat::Frequency::from_value(fps)
			);
	}
	
	shared_ptr<V4lSource> CreateV4lSource(const path &devicePath)
	{
		const auto videoSourceV4l = make_shared<V4lSource>(path(string(devicePath)));
		
		if
		(
			!TrySetFormats
			(
				*videoSourceV4l,
				GetVideoFormat(ImageEncoding::Mjpeg, 1920, 1080, 60),
				GetVideoFormat(ImageEncoding::UYVY, 1920, 1080, 60),
				GetVideoFormat(ImageEncoding::YUYV, 1920, 1080, 60),
				GetVideoFormat(ImageEncoding::Mjpeg, 1280, 720, 60),
				//GetVideoFormat(ImageEncoding::Mjpeg, 1920, 1080, 30),
				GetVideoFormat(ImageEncoding::Mjpeg, 1280, 720, 30)
				//GetVideoFormat(ImageEncoding::Mjpeg, 1920, 1080),
				//GetVideoFormat(ImageEncoding::Mjpeg, 1280, 720),
				//GetVideoFormat(ImageEncoding::Mjpeg, 612, 460)
			)
		)
			throw runtime_error("Could not use any supported video format.");

		// TODO: Set control after media stream started.

		auto autoExposureControl = videoSourceV4l->GetAutoExposureControl();
		auto exposureControl = videoSourceV4l->GetExposureControl();
		auto gainControl = videoSourceV4l->GetGainControl();

		if (autoExposureControl and exposureControl and gainControl)
		{
			autoExposureControl->SetValue(false);
			exposureControl->SetValue((1/60.0) * si::seconds);
			gainControl->SetValue(1);
		}

		return videoSourceV4l;
	}
}

CameraInfo::CameraInfo
(
	std::shared_ptr<Media::SourcePin> rawSource,
	CameraOrientation orientation,
	CameraProfile &&profile
) :
	mRawSource(move(rawSource)),
	mOrientation(orientation),
	mProfile(move(profile))
{
}

CameraInfo::CameraInfo
(
	const utf8 &devicePath,
	CameraOrientation orientation,
	CameraProfile &&profile
) :
	CameraInfo
	(
		CreateV4lSource(path(string(devicePath)))->GetPin(),
		orientation,
		move(profile)
	)
{
}

CameraInfo::CameraInfo
(
	const utf8 &devicePath,
	CameraOrientation orientation,
	const path &profilePath
) :
	CameraInfo
	(
		devicePath,
		orientation,
		CameraProfile(profilePath)
	)
{
}
