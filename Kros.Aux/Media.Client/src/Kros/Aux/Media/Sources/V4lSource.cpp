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

#include "V4lSource.hpp"

#include <fcntl.h>
#include <libv4l2.h>
#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include <boost/units/systems/si/prefixes.hpp>

#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>
#include <Kros/Utils/Plusplus.hpp>
#include <Kros/Utils/Posix/PosixError.hpp>
#include <Kros/Utils/Invertible/lambda.hpp>

#include "Kros/Aux/Media/BufferPool.hpp"
#include "Kros/Aux/Media/Control/EndOfStream.hpp"
#include "Kros/Aux/Media/Control/FormatChange.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Sources;

using boost::rational;

namespace
{
	template <typename... TArgs>
	inline int V4lIoctl(int fd, unsigned long request, TArgs... args)
	{
		return ioctl(fd, request, args...);
	}

	// TODO: This should have have to take a collection and could just accept a generic foreach function.
	template <typename V4lObj, typename IntR, typename UncObj>
	void Enumerate(int fd, IntR request, vector<UncObj>& objects, V4lObj input)
	{
		V4lObj obj = input;
		obj.index = 0;
		int errorCode;

		do
		{
			check(V4lIoctl(fd, request, &obj), errorCode);

			switch (errorCode)
			{
				case 0:
					objects.emplace_back(obj);
					break;
				case int(errc::invalid_argument):
					// We reached passed the bounds.
					break;
				case int(errc::inappropriate_io_control_operation):
					// The device (or the driver), does not support this kind of enumerable.
					break;
				default:
					throw system_error(make_error_code(errc(errorCode)));
			}

			++(obj.index);
		}
		while (errorCode == 0);
	}

	template <typename V4lObj, typename IntR, typename UncObj>
	void Enumerate(int fd, IntR request, vector<UncObj>& objects)
	{
		V4lObj input;
		memset(&input, 0, sizeof(input));
		return Enumerate(fd, request, objects, input);
	}

	uint32_t ToV4l(ImageEncoding encoding)
	{
		switch (encoding)
		{
			case ImageEncoding::B8G8R8:
				return V4L2_PIX_FMT_BGR24;
			case ImageEncoding::R8G8B8:
				return V4L2_PIX_FMT_RGB24;
			case ImageEncoding::B8G8R8A8:
				return V4L2_PIX_FMT_BGRA32;
			case ImageEncoding::R8G8B8A8:
				return V4L2_PIX_FMT_RGBA32;
			case ImageEncoding::A8R8G8B8:
				return V4L2_PIX_FMT_ARGB32;
			case ImageEncoding::UYVY:
				return V4L2_PIX_FMT_UYVY;
			case ImageEncoding::YUYV:
				return V4L2_PIX_FMT_YUYV;
			case ImageEncoding::Jpeg:
				return V4L2_PIX_FMT_JPEG;
			case ImageEncoding::Mjpeg:
				return V4L2_PIX_FMT_MJPEG;
		}

		throw logic_error("Not yet implemented.");
	}

	ImageEncoding FromV4lPixFmt(uint32_t pixFmt)
	{
		switch (pixFmt)
		{
			case V4L2_PIX_FMT_BGR24:
				return ImageEncoding::B8G8R8;
			case V4L2_PIX_FMT_RGB24:
				return ImageEncoding::R8G8B8;
			case V4L2_PIX_FMT_BGRA32:
				return ImageEncoding::B8G8R8A8;
			case V4L2_PIX_FMT_RGBA32:
				return ImageEncoding::R8G8B8A8;
			case V4L2_PIX_FMT_ARGB32:
				return ImageEncoding::A8R8G8B8;
			case V4L2_PIX_FMT_UYVY:
				return ImageEncoding::UYVY;
			case V4L2_PIX_FMT_YUYV:
				return ImageEncoding::YUYV;
			case V4L2_PIX_FMT_MJPEG:
				return ImageEncoding::Mjpeg;
		}

		throw logic_error("Given V4L2 pixel format not yet implemented."s);
	}

	v4l2_colorspace ToV4l(const shared_ptr<const IccProfile>& colorspace)
	{
		if (colorspace == IccProfile::GetSrgbProfile())
			return V4L2_COLORSPACE_SRGB;
		else
			throw logic_error("Not yet implemented.");
	}

	shared_ptr<const IccProfile> FromV4l(v4l2_colorspace colorspace)
	{
		switch (V4L2_COLORSPACE_SRGB)
		{
			case V4L2_COLORSPACE_SRGB:
				return IccProfile::GetSrgbProfile();
		}

		throw logic_error("Not yet implemented.");
	}

	void ToV4l(const VideoFormat& kros, v4l2_format& v4lF, v4l2_streamparm& v4lS)
	{
		memset(&v4lF, 0, sizeof(v4lF));
		memset(&v4lS, 0, sizeof(v4lS));

		v4lS.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

		if (const IntraframeFormat* intraframe = dynamic_cast<const IntraframeFormat*>(&kros))
		{
			const ImageFormat& imageFormat = intraframe->GetFrameFormat()->GetImageFormat();
			const auto& planes = imageFormat.GetPlanes();

			if (planes.size() == 1)
			{
				v4lF.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
				v4l2_pix_format& v4lPixFormat = v4lF.fmt.pix;

				v4lPixFormat.width = X(imageFormat.GetResolution());
				v4lPixFormat.height = Y(imageFormat.GetResolution());
				v4lPixFormat.pixelformat = ToV4l(imageFormat.GetEncoding());
				v4lPixFormat.field = V4L2_FIELD_NONE;
				v4lPixFormat.bytesperline = planes[0].RowDataSize.value_or(0);
				v4lPixFormat.colorspace = ToV4l(imageFormat.GetColorspace());
				v4lPixFormat.priv = 0;

				v4lPixFormat.flags = 0;

				if (imageFormat.GetAlphaBlending() == AlphaBlending::Premultiplied)
					v4lPixFormat.flags |= V4L2_PIX_FMT_FLAG_PREMUL_ALPHA;

				// TODO: V4L2_PIX_FMT_FLAG_SET_CSC
			}
			else
				throw logic_error("Not yet implemented.");

			const auto framerate = intraframe->GetNominalFramerate();

			if (framerate)
			{
				v4lS.parm.capture.capability |= V4L2_CAP_TIMEPERFRAME;

				// Time per Frame is the inverse of Framerate
				// Also, both our internal units and V4L's time per frame uses SI seconds.
				v4lS.parm.capture.timeperframe.numerator = framerate->value().denominator();
				v4lS.parm.capture.timeperframe.denominator = framerate->value().numerator();
			}
		}
		else
			throw logic_error("Not yet implemented.");
	}

	poly_flyweight<VideoFormat> FromV4l(const v4l2_pix_format& v4lF, const v4l2_captureparm& v4lS)
	{
		switch (v4lF.field)
		{
			case V4L2_FIELD_NONE:
			{
				if (v4lF.priv == V4L2_PIX_FMT_PRIV_MAGIC)
				{
					if (v4lF.flags != 0)
						throw logic_error("Extended Format Flags not yet supported.");

					// HACK: Ignore colorspace override.
					//if (v4lF.ycbcr_enc != V4L2_YCBCR_ENC_DEFAULT)
					//	throw logic_error("Colorspace override not yet supported.");

					if (v4lF.quantization != V4L2_QUANTIZATION_DEFAULT)
						throw logic_error("Alternative color quantization not yet supported.");

					// HACK: Ignore color transform function.
					//if (v4lF.xfer_func != V4L2_XFER_FUNC_DEFAULT)
					//	throw logic_error("Alternative color transform function not yet supported.");
				}

				const vec<uint32_t, 2> resolution { v4lF.width, v4lF.height };
				ImageEncoding encoding;
				AlphaBlending alphaBlending = AlphaBlending::Unspecified;
				encoding = FromV4lPixFmt(v4lF.pixelformat);

				if (v4lF.flags & V4L2_PIX_FMT_FLAG_PREMUL_ALPHA)
					alphaBlending = AlphaBlending::Premultiplied;

				// TODO: handle V4L2_PIX_FMT_FLAG_SET_CSC

				// TODO: Use C++20 designated initializers once they are available.
				ImageFormat::PlaneFormat plane;

				plane.RowDataSize = (v4lF.bytesperline != 0) ? optional<size_t>(v4lF.bytesperline) : optional<size_t>(nullopt);

				optional<IntraframeFormat::Frequency> framerate = nullopt;

				if (v4lS.capability & V4L2_CAP_TIMEPERFRAME)
				{
					// Framerate is the inverse of Time per Frame
					// Also, both our internal units and V4L's time per frame uses SI seconds.
					framerate =
						IntraframeFormat::Frequency::from_value
						(
							rational<int32_t>
							(
								v4lS.timeperframe.denominator,
								v4lS.timeperframe.numerator
							)
						);
				}

				return
					IntraframeFormat
					(
						FrameFormat
						(
							ImageFormat
							(
								resolution,
								encoding,
								FromV4l(v4l2_colorspace(v4lF.colorspace)),
								alphaBlending,
								vector<ImageFormat::PlaneFormat> { plane }
							)
						),
						framerate
					);
			}
				break;
		}

		throw logic_error("Not yet implemented.");
	}

	poly_flyweight<VideoFormat> FromV4l(const v4l2_format& v4lF, const v4l2_streamparm& v4lS)
	{
		if (v4lF.type != v4lS.type)
			throw logic_error("IO direction of V4L Format and Stream Parameter are not the same.");

		switch (v4lF.type)
		{
			case V4L2_BUF_TYPE_VIDEO_CAPTURE:
				return FromV4l(v4lF.fmt.pix, v4lS.parm.capture);
		}

		throw logic_error("Not yet implemented.");
	}
}

V4lSource::VideoInput::VideoInput(const v4l2_input& input)
{
	Index = input.index;
	Name = as_nt_string_view(input.name);
}

V4lSource::VideoOutput::VideoOutput(const v4l2_output& output)
{
	Index = output.index;
	Name = as_nt_string_view(output.name);
}

V4lSource::AudioInput::AudioInput(const v4l2_audio& audio)
{
	Index = audio.index;
	Name = as_nt_string_view(audio.name);
}

V4lSource::AudioOutput::AudioOutput(const v4l2_audioout& audioout)
{
	Index = audioout.index;
	Name = as_nt_string_view(audioout.name);
}

V4lSource::ControlImpl::ControlImpl(uint32_t id, const char (&name)[32], ControlFlags flags) :
	Id(id), Flags(flags)
{
	copy_n(&name[0], 32, Name.begin());
}

V4lSource::IntegerControlImpl::IntegerControlImpl
(
	uint32_t id, const char (&name)[32], ControlFlags flags,
	uint32_t defaultValue, uint32_t minimum, uint32_t maximum, uint32_t step
) :
	ControlImpl(id, name, flags),
	DefaultValue(defaultValue), Minimum(minimum), Maximum(maximum), Step(step)
{
}

uint32_t V4lSource::IntegerControlImpl::GetValue(V4lSource* source) const
{
	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;

	check(V4lIoctl(source->mFd, VIDIOC_G_EXT_CTRLS, &controls));

	return control.value;
}

void V4lSource::IntegerControlImpl::SetValue(V4lSource* source, uint32_t value)
{
	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;
	control.value = value;

	check(V4lIoctl(source->mFd, VIDIOC_S_EXT_CTRLS, &controls));
}

V4lSource::BooleanControlImpl::BooleanControlImpl
(
	uint32_t id, const char (&name)[32], ControlFlags flags,
	bool defaultValue
) :
	ControlImpl(id, name, flags),
	DefaultValue(defaultValue)
{
}

bool V4lSource::BooleanControlImpl::GetValue(V4lSource* source) const
{
	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;

	check(V4lIoctl(source->mFd, VIDIOC_G_EXT_CTRLS, &controls));

	return control.value;
}

void V4lSource::BooleanControlImpl::SetValue(V4lSource* source, bool value)
{
	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;
	control.value = value;

	check(V4lIoctl(source->mFd, VIDIOC_S_EXT_CTRLS, &controls));
}

V4lSource::BitmaskControlImpl::BitmaskControlImpl
(
	uint32_t id, const char (&name)[32], ControlFlags flags,
	bitset<32> defaultValue, bitset<32> usedBits
) :
	ControlImpl(id, name, flags),
	DefaultValue(defaultValue), UsedBits(usedBits)
{
}

V4lSource::StringControlImpl::StringControlImpl
(
	uint32_t id, const char (&name)[32], ControlFlags flags,
	uint32_t minLength, uint32_t maxLength, uint32_t lengthStep
) :
	ControlImpl(id, name, flags),
	MinimumLength(minLength), MaximumLength(maxLength), LengthStep(lengthStep)
{
}

V4lSource::EnumMenuControlImpl::EnumMenuControlImpl
(
	uint32_t id, const char (&name)[32], ControlFlags flags,
	runtime_enum_value<uint32_t> defaultValue, std::unique_ptr<runtime_enum<uint32_t>>&& enum_
) :
	ControlImpl(id, name, flags),
	DefaultValue(defaultValue), Enum(move(enum_))
{
}

runtime_enum_value<uint32_t> V4lSource::EnumMenuControlImpl::GetValue(V4lSource* source) const
{
	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;

	check(V4lIoctl(source->mFd, VIDIOC_G_EXT_CTRLS, &controls));

	return (*Enum)(control.value);
}

void V4lSource::EnumMenuControlImpl::SetValue(V4lSource* source, runtime_enum_value<uint32_t> value)
{
	if (&(value.get_enum()) != Enum.get())
		throw invalid_argument("Enum value from wrong enum.");

	v4l2_ext_controls controls;
	memset(&controls, 0, sizeof(controls));

	v4l2_ext_control control;
	memset(&control, 0, sizeof(control));

	controls.ctrl_class = 0;
	controls.which = V4L2_CTRL_WHICH_CUR_VAL;
	controls.count = 1;
	controls.controls = &control;

	control.id = Id;
	control.size = 0;
	control.value = uint32_t(value);

	check(V4lIoctl(source->mFd, VIDIOC_S_EXT_CTRLS, &controls));
}

V4lSource::ControlBase::ControlBase(V4lSource* source, uint32_t controlId)
{
	// If the source is not managed by a shared pointer, create a shared pointer with a no-op deleter.
	if (auto sharedPtr = dynamic_pointer_cast<V4lSource>(source->weak_from_this().lock()))
		mSource = move(sharedPtr);
	else
		mSource = shared_ptr<V4lSource>(source, [](void* ptr) { });

	mControlId = controlId;
}

V4lSource::V4lSource(const path& path) :
	//mFd(check(v4l2_open(path.native().c_str(), O_RDWR | O_NONBLOCK))),
	mFd(check(v4l2_open(path.native().c_str(), O_RDWR))),
	mV4lBuffersCount(4),
	mContinueStreaming(false)
{
	v4l2_capability caps;

	check(V4lIoctl(mFd, VIDIOC_QUERYCAP, &caps));

	mDriverName = as_nt_string_view(caps.driver);
	mName = as_nt_string_view(caps.card);
	mBusInfo = as_nt_string_view(caps.bus_info);
	mPhysicalCapabilities = Capabilities(caps.capabilities);
	mLogicalCapabilities = Capabilities(caps.device_caps);

	SetPriority(Priority::Record);

	Enumerate<v4l2_input>(mFd, VIDIOC_ENUMINPUT, mVideoInputs);
	Enumerate<v4l2_output>(mFd, VIDIOC_ENUMOUTPUT, mVideoOutputs);
	Enumerate<v4l2_audio>(mFd, VIDIOC_ENUMAUDIO, mAudioInputs);
	Enumerate<v4l2_audioout>(mFd, VIDIOC_ENUMAUDOUT, mAudioOutputs);

	InitializeControls();

	// TODO: ...
}

void V4lSource::InitializeControls()
{
	v4l2_query_ext_ctrl control;
	memset(&control, 0, sizeof(control));
	control.id = 0 | V4L2_CTRL_FLAG_NEXT_CTRL;
	
	int errorCode;
	
	do
	{
		check(V4lIoctl(mFd, VIDIOC_QUERY_EXT_CTRL, &control), errorCode);

		switch (errorCode)
		{
			case 0:
				AddControl(control);
				break;
			case int(errc::invalid_argument):
				// We reached passed the bounds.
				break;
			case int(errc::inappropriate_io_control_operation):
				// The device (or the driver), does not support this kind of enumerable.
				break;
			default:
				throw system_error(make_error_code(errc(errorCode)));
		}
		
		control.id |= V4L2_CTRL_FLAG_NEXT_CTRL;
	}
	while (errorCode == 0);
}

void V4lSource::AddControl(v4l2_query_ext_ctrl control)
{
	const auto id = control.id;
	const char (&name)[32] = control.name;
	const auto flags = control.flags;
	// TODO: Recognize Control Class (e.g. User, Camera, MPEG, etc...)

	if (control.elems != 1)
		throw logic_error("Only non-array controls currently supported.");
	if (control.nr_of_dims != 0)
		throw logic_error("Only non-array controls currently supported.");

	switch (control.type)
	{
		case V4L2_CTRL_TYPE_INTEGER:
			mControls.emplace
			(
				piecewise_construct,
				forward_as_tuple(control.id),
				forward_as_tuple
				(
					in_place_type<IntegerControlImpl>,
					id, (const char (&)[32])name, ControlFlags(flags),
					control.default_value,
					control.minimum,
					control.maximum,
					control.step
				)
			);
			break;
		case V4L2_CTRL_TYPE_BOOLEAN:
			mControls.emplace
			(
				piecewise_construct,
				forward_as_tuple(control.id),
				forward_as_tuple
				(
					in_place_type<BooleanControlImpl>,
					id, (const char (&)[32])name, ControlFlags(flags),
					control.default_value
				)
			);
			break;
		case V4L2_CTRL_TYPE_MENU:
			{
				auto enum_ = CreateEnumMenuEnum(id);
				const auto defaultValue = (*enum_)(control.default_value);

				mControls.emplace
				(
					piecewise_construct,
					forward_as_tuple(control.id),
					forward_as_tuple
					(
						in_place_type<EnumMenuControlImpl>,
						id, (const char (&)[32])name, ControlFlags(flags),
						defaultValue,
						move(enum_)
					)
				);
			}
			break;
		case V4L2_CTRL_TYPE_INTEGER_MENU:
			throw logic_error("V4L Integer Menu Control type not yet supported.");
		case V4L2_CTRL_TYPE_BITMASK:
			mControls.emplace
			(
				piecewise_construct,
				forward_as_tuple(control.id),
				forward_as_tuple
				(
					in_place_type<BitmaskControlImpl>,
					id, (const char (&)[32])name, ControlFlags(flags),
					control.default_value,
					control.maximum
				)
			);
			break;
		case V4L2_CTRL_TYPE_BUTTON:
			throw logic_error("V4L Button Control type not yet supported.");
		case V4L2_CTRL_TYPE_INTEGER64:
			throw logic_error("V4L Integer 64 Control type not yet supported.");
		case V4L2_CTRL_TYPE_STRING:
			mControls.emplace
			(
				piecewise_construct,
				forward_as_tuple(control.id),
				forward_as_tuple
				(
					in_place_type<StringControlImpl>,
					id, (const char (&)[32])name, ControlFlags(flags),
					control.minimum,
					control.maximum,
					control.step
				)
			);
			break;
		case V4L2_CTRL_TYPE_CTRL_CLASS:
			// Not a real control, so ignore.
			break;
		default:
			throw logic_error("Unknown V4L Control type.");
	}
}

unique_ptr<runtime_enum<uint32_t>> V4lSource::CreateEnumMenuEnum(uint32_t controlId)
{
	vector<pair<string, uint32_t>> items;

	v4l2_querymenu menuItem;
	memset(&menuItem, 0, sizeof(menuItem));
	menuItem.id = controlId;
	menuItem.index = 0;

	int errorCode;
	do
	{
		check(V4lIoctl(mFd, VIDIOC_QUERYMENU, &menuItem), errorCode);

		switch (errorCode)
		{
			case 0:
				items.emplace_back(string((char*)(&menuItem.name[0])), menuItem.index);
				break;
			case int(errc::invalid_argument):
				// We reached passed the bounds.
				break;
			case int(errc::inappropriate_io_control_operation):
				// The device (or the driver), does not support this kind of enumerable.
				break;
			default:
				throw system_error(make_error_code(errc(errorCode)));
		}

		++(menuItem.index);
	}
	while (errorCode == 0);

	return make_unique<runtime_enum<uint32_t>>(items);
}

V4lSource::~V4lSource()
{
	mContinueStreaming = false;

	if (mStreamThread.joinable())
		mStreamThread.join();

	v4l2_close(mFd);
}

optional<V4lSource::Control<double>> V4lSource::GetGammaControl()
{
	if (auto impl = GetIntegerControlImpl(V4L2_CID_GAMMA))
	{
		return
			Control<double>
			(
				this, impl,
				(1.0/100.0) * _x
			);
	}
	else
		return nullopt;
}

optional<V4lSource::Control<bool>> V4lSource::GetAutoExposureControl()
{
	if (auto impl = GetEnumMenuControlImpl(V4L2_CID_EXPOSURE_AUTO))
	{
		const auto& enum_ = *(impl->Enum);

		return
			Control<bool>
			(
				this, impl,
				mapping
				(
					pair(enum_(V4L2_EXPOSURE_AUTO), true),
					pair(enum_(V4L2_EXPOSURE_MANUAL), false)
				)
			);
	}
	else
		return nullopt;
}

optional<V4lSource::Control<int32_t>> V4lSource::GetGainControl()
{
	if (auto impl = GetIntegerControlImpl(V4L2_CID_GAIN))
	{
		return
			Control<int32_t>
			(
				this, impl
			);
	}
	else
		return nullopt;
}

optional<V4lSource::Control<V4lSource::Duration>> V4lSource::GetExposureControl()
{
	if (auto impl = GetIntegerControlImpl(V4L2_CID_EXPOSURE_ABSOLUTE))
	{
		auto lambda = (_x * 1.0);

		return
			Control<Duration>
			(
				this, impl,
				lambda * Duration(100 * si::micro * si::seconds)
			);
	}
	else
		return nullopt;
}

void V4lSource::HandleOpenRead(unique_ptr<OutStream> stream)
{
	if (mContinueStreaming.exchange(true))
		throw logic_error("This video source only supports one stream.");

	if (mStreamThread.joinable())
		mStreamThread.join();

	promise<void> openedPromise;
	auto openedFuture = openedPromise.get_future();

	mStreamThread = thread(&V4lSource::HandleStreamThread, this, move(stream), move(openedPromise));

	openedFuture.get();
}

V4lSource::Priority V4lSource::GetPriority()
{
	Priority priority;

	check(V4lIoctl(mFd, VIDIOC_G_PRIORITY, &priority));
	return priority;
}


void V4lSource::SetPriority(V4lSource::Priority priority)
{
	check(V4lIoctl(mFd, VIDIOC_S_PRIORITY, &priority));
}

poly_flyweight<Video::VideoFormat> V4lSource::GetFormat()
{
	// TODO: Only query if mFormat is null?

	v4l2_format v4lF;
	memset(&v4lF, 0, sizeof(v4lF));
	v4lF.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

	v4l2_streamparm v4lS;
	memset(&v4lS, 0, sizeof(v4lS));
	v4lS.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

	check(V4lIoctl(mFd, VIDIOC_G_FMT, &v4lF));
	check(V4lIoctl(mFd, VIDIOC_G_PARM, &v4lS));
	return FromV4l(v4lF, v4lS);
}

bool V4lSource::GetSupportsFormat(const Video::VideoFormat& format)
{
	v4l2_format v4lF;
	memset(&v4lF, 0, sizeof(v4lF));

	v4l2_streamparm v4lS;
	memset(&v4lS, 0, sizeof(v4lS));

	ToV4l(format, v4lF, v4lS);

	int errorCodeF;
	check(V4lIoctl(mFd, VIDIOC_TRY_FMT, &v4lF), errorCodeF);

	switch (errorCodeF)
	{
		case 0:
			break;
		case int(errc::invalid_argument):
			return false;
		default:
			throw system_error(make_error_code(errc(errorCodeF)));
	}

	if (const auto* formatIf = dynamic_cast<const Video::IntraframeFormat*>(&format))
	{
		const auto framerateOpt = formatIf->GetNominalFramerate();

		if (framerateOpt)
		{
			const auto framerate = *framerateOpt;

			v4l2_frmivalenum frameintervalIn;
			memset(&frameintervalIn, 0, sizeof(frameintervalIn));

			switch (v4lF.type)
			{
				case V4L2_BUF_TYPE_VIDEO_CAPTURE:
				{
					frameintervalIn.pixel_format = v4lF.fmt.pix.pixelformat;
					frameintervalIn.width = v4lF.fmt.pix.width;
					frameintervalIn.height = v4lF.fmt.pix.height;
				}
					break;
				default:
					throw logic_error("Not yet supported.");
			}

			vector<v4l2_frmivalenum> frameintervals;
			Enumerate(mFd, VIDIOC_ENUM_FRAMEINTERVALS, frameintervals, frameintervalIn);

			for (const auto& fi : frameintervals)
			{
				switch (v4l2_frmivaltypes(fi.type))
				{
					case V4L2_FRMIVAL_TYPE_DISCRETE:
					{
						// Framerate = Interval^-1
						const auto supportedFramerate =
							Video::IntraframeFormat::Frequency::from_value
							(
								rational<int32_t>
								(
									fi.discrete.denominator,
									fi.discrete.numerator
								)
							);

						if (framerate == supportedFramerate)
							return true;
					}
						break;
					case V4L2_FRMIVAL_TYPE_CONTINUOUS:
					case V4L2_FRMIVAL_TYPE_STEPWISE:
						// TODO: Support these kinds of frame intervals.
						break;
				}
			}

			// Could not find a matching framerate.
			return false;
		}
		else
			return true;
	}
	else
		throw logic_error("Only intraframe formats are currently supported.");
}

bool V4lSource::TrySetFormat(const VideoFormat& format)
{
	v4l2_format v4lF;
	memset(&v4lF, 0, sizeof(v4lF));

	v4l2_streamparm v4lS;
	memset(&v4lS, 0, sizeof(v4lS));

	ToV4l(format, v4lF, v4lS);

	// HACK: This might be wasteful, but it avoids side effects in case we don't support it.
	if (!GetSupportsFormat(format))
		return false;

	int errorCodeF, errorCodeS;
	check(V4lIoctl(mFd, VIDIOC_S_FMT, &v4lF), errorCodeF);
	check(V4lIoctl(mFd, VIDIOC_S_PARM, &v4lS), errorCodeS);

	switch (errorCodeF)
	{
		case 0:
			break;
		case int(errc::invalid_argument):
			return false;
		default:
			throw system_error(make_error_code(errc(errorCodeF)));
	}

	switch (errorCodeS)
	{
		case 0:
			break;
		case int(errc::invalid_argument):
			return false;
		default:
			throw system_error(make_error_code(errc(errorCodeS)));
	}

	mFormat = make_unique<v4l2_format>(v4lF);
	return true;
}

V4lSource::IntegerControlImpl* V4lSource::GetIntegerControlImpl(uint32_t controlId)
{
	if (mControls.count(controlId))
		return get_if<IntegerControlImpl>(&mControls.at(controlId));
	else
		return nullptr;
}

V4lSource::BooleanControlImpl* V4lSource::GetBooleanControlImpl(uint32_t controlId)
{
	if (mControls.count(controlId))
		return get_if<BooleanControlImpl>(&mControls.at(controlId));
	else
		return nullptr;
}

V4lSource::EnumMenuControlImpl* V4lSource::GetEnumMenuControlImpl(uint32_t controlId)
{
	if (mControls.count(controlId))
		return get_if<EnumMenuControlImpl>(&mControls.at(controlId));
	else
		return nullptr;
}

void V4lSource::Queue(v4l2_buffer& buffer)
{
	check(V4lIoctl(mFd, VIDIOC_QBUF, &buffer));
}

bool V4lSource::Dequeue(v4l2_buffer& buffer)
{
	int errorCode;

	check(V4lIoctl(mFd, VIDIOC_DQBUF, &buffer), errorCode);

	switch (errorCode)
	{
		case 0:
			return true;
		case int(errc::operation_would_block):
			return false;
		default:
			throw system_error(make_error_code(errc(errorCode)));
	}
}

namespace
{
	class MmappedMemory
	{
		public:
			byte* Data;
			size_t Size;

			MmappedMemory(void* data, size_t size) :
				Data((byte*)(data)),
				Size(size)
			{
			}

			MmappedMemory(int fd, size_t offset, size_t size) :
				MmappedMemory
				(
					mmap
					(
						nullptr, size,
						PROT_READ | PROT_WRITE,
						MAP_SHARED,
						fd,
						offset
					),
					size
				)
			{
				if (Data == MAP_FAILED)
					throw runtime_error("Memory Mapping failed.");
			}

			~MmappedMemory()
			{
				munmap((void*)(Data), Size);
			}
	};
}

void V4lSource::HandleStreamThread(unique_ptr<OutStream> stream, promise<void> openedPromise)
{
	// TODO: Switch to V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE and implement Multiplanar formats.
	constexpr auto v4lBufferType = V4L2_BUF_TYPE_VIDEO_CAPTURE;

	// The argument taken by VIDIOC_STREAMON and VIDIOC_STREAMOFF is undocumented, but examples seem to use a V4L buffer type.
	const int streamArg = v4lBufferType;

	const auto streamFormat = poly_flyweight(static_cast<const IntraframeFormat&>(GetFormat().get()));
	const poly_flyweight<FrameFormat> frameFormat = streamFormat.get().GetFrameFormat();

	unique_ptr<v4l2_buffer[]> v4lBuffers;
	BufferPool planeBufferPool;
	//vector<MmappedMemory> memories;
	vector<Buffer> buffersEnqueued;
	v4l2_buffer v4lDequedBuffer;

	steady_clock::time_point outputStart;
	steady_clock::duration monotonicStart;

	try
	{
		const size_t v4lBuffersCount = mV4lBuffersCount;
		v4lBuffers = make_unique<v4l2_buffer[]>(v4lBuffersCount);

		// TODO: This count would be v4lBuffersCount * planeCount when multiplanar support is implemented.
		//memories.reserve(v4lBuffersCount);
		buffersEnqueued.reserve(v4lBuffersCount);

		v4l2_requestbuffers request;

		memset(&request, 0, sizeof(request));
		request.count = v4lBuffersCount;	// TODO: V4L may return fewer or more buffers, handle this!
		request.type = v4lBufferType;
		//request.memory = V4L2_MEMORY_MMAP;
		request.memory = V4L2_MEMORY_USERPTR;

		check(V4lIoctl(mFd, VIDIOC_REQBUFS, &request));

		memset(&v4lDequedBuffer, 0, sizeof(v4lDequedBuffer));
		v4lDequedBuffer.type = v4lBufferType;
		//v4lDequedBuffer.memory = V4L2_MEMORY_MMAP;
		v4lDequedBuffer.memory = V4L2_MEMORY_USERPTR;

		for (size_t bufferIndex = 0; bufferIndex < v4lBuffersCount; ++bufferIndex)
		{
			auto& bufferV4l = v4lBuffers[bufferIndex];

			memset(&bufferV4l, 0, sizeof(bufferV4l));
			bufferV4l = v4lDequedBuffer;
			bufferV4l.index = bufferIndex;
			bufferV4l.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
			//bufferV4l.memory = V4L2_MEMORY_MMAP;
			bufferV4l.memory = V4L2_MEMORY_USERPTR;

			check(V4lIoctl(mFd, VIDIOC_QUERYBUF, &bufferV4l));

			//memories.emplace_back(mFd, bufferV4l.m.offset, bufferV4l.length);

			{
				Buffer buffer = planeBufferPool.Allocate(bufferV4l.length);
				bufferV4l.m.userptr = uintptr_t(buffer.data());

				// This should have the same index as bufferIndex.
				buffersEnqueued.push_back(move(buffer));
			}

			Queue(v4lBuffers[bufferIndex]);
		}

		check(V4lIoctl(mFd, VIDIOC_STREAMON, &streamArg));
		outputStart = steady_clock::now();
		//steady_clock::duration monotonicStart;

		{
			timespec streamStartTimespec;
			clock_gettime(CLOCK_MONOTONIC, &streamStartTimespec);
			monotonicStart = seconds(streamStartTimespec.tv_sec) + nanoseconds(streamStartTimespec.tv_nsec);
		}
	}
	catch (...)
	{
		openedPromise.set_exception_at_thread_exit(current_exception());
		throw;
	}

	openedPromise.set_value();

	{
		FormatChange formatChange;
		formatChange.SetMediaTimestampInfo(MediaTimestampInfo(false, steady_clock::duration::zero()));
		formatChange.SetTargetOutputTimestamp(steady_clock::now());
		formatChange.SetStreamFormat(streamFormat);

		stream->Write(move(formatChange));
	}

	while (mContinueStreaming)
	{
		// dequeue buffers for writer to produce
		while (mContinueStreaming and Dequeue(v4lDequedBuffer))
		{
			const size_t bufferIndex = v4lDequedBuffer.index;
			auto& bufferV4l = v4lBuffers[bufferIndex];
			//auto& memory = memories[bufferIndex];
			auto buffer = move(buffersEnqueued.at(bufferIndex));
			bufferV4l = v4lDequedBuffer;

			// if field is V4L2_FIELD_ANY (which is an invalid driver result) and the buffer is empty, then we don't have a real frame
			if ((bufferV4l.field == V4L2_FIELD_ANY) and (bufferV4l.bytesused == 0))
			{
				// requeue buffer
				buffersEnqueued.at(bufferIndex) = move(buffer);
				Queue(v4lBuffers[bufferIndex]);

				continue;
			}

			Frame frame(frameFormat);

			auto& planeBuffer = frame.GetImage(0).GetPlane(0).Buffer;
			//planeBuffer = planeBufferPool.Allocate(bufferV4l.bytesused);
			//copy(memory.Data, memory.Data + bufferV4l.bytesused, planeBuffer.data());
			planeBuffer = move(buffer);

			switch (bufferV4l.field)
			{
				case V4L2_FIELD_NONE:
					break;
				default:
					throw logic_error("Interlaced Formats not yet supported.");
			}

			if (bufferV4l.flags & V4L2_BUF_FLAG_TIMESTAMP_MONOTONIC)
			{
				switch (bufferV4l.flags & V4L2_BUF_FLAG_TSTAMP_SRC_MASK)
				{
					case V4L2_BUF_FLAG_TSTAMP_SRC_EOF:
					{
						// TODO: Is V4L's timestamp already 0 at start?
						const auto timestampTimespec = bufferV4l.timestamp;
						steady_clock::duration timestamp = seconds(timestampTimespec.tv_sec) + microseconds(timestampTimespec.tv_usec);
						const auto monotonicDelta = timestamp - monotonicStart;

						frame.SetMediaTimestampInfo(false, monotonicDelta);
						frame.SetTargetOutputTimestamp(outputStart + monotonicDelta);
					}
						break;
					case V4L2_BUF_FLAG_TSTAMP_SRC_SOE:
					{
						// HACK: This is wrong because Stream Timestamps are supposed to be for completed messages, not the start of exposure.
						// TODO: Generate a correct timestamp.

						const auto timestampTimespec = bufferV4l.timestamp;
						steady_clock::duration timestamp = seconds(timestampTimespec.tv_sec) + microseconds(timestampTimespec.tv_usec);
						const auto monotonicDelta = timestamp - monotonicStart;

						frame.SetMediaTimestampInfo(false, monotonicDelta);
						frame.SetTargetOutputTimestamp(outputStart + monotonicDelta);
					}
						break;
					default:
						throw logic_error("Timestamp source not yet supported.");
						break;
				}
			}
			else
				throw logic_error("Requires frame timestamp.");

			stream->Write(move(frame));

			// requeue buffer

			{
				Buffer buffer = planeBufferPool.Allocate(v4lBuffers[bufferIndex].length);
				v4lBuffers[bufferIndex].m.userptr = uintptr_t(buffer.data());

				// This should have the same index as bufferIndex.
				buffersEnqueued.at(bufferIndex) = move(buffer);
			}

			Queue(v4lBuffers[bufferIndex]);
		}
	}

	steady_clock::duration endMonotonicDelta;

	{
		timespec streamEndTimespec;
		clock_gettime(CLOCK_MONOTONIC, &streamEndTimespec);
		endMonotonicDelta =
			(seconds(streamEndTimespec.tv_sec) + nanoseconds(streamEndTimespec.tv_nsec)) -
			monotonicStart;
	}

	{
		EndOfStream eos;
		eos.SetMediaTimestampInfo(false, endMonotonicDelta);
		eos.SetTargetOutputTimestamp(outputStart + endMonotonicDelta);

		stream->Write(move(eos));
	}

	check(V4lIoctl(mFd, VIDIOC_STREAMOFF, &streamArg));
}
