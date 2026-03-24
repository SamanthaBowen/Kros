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

#ifndef Kros_Aux_Media_Sources_V4lSource_hpp
#define Kros_Aux_Media_Sources_V4lSource_hpp

#include <atomic>
#include <bitset>
#include <filesystem>
#include <future>
#include <memory>
#include <thread>
#include <unordered_map>
#include <vector>

#include <boost/units/quantity.hpp>
#include <boost/units/make_scaled_unit.hpp>
#include <boost/units/systems/si/time.hpp>

#include <Kros/Utils/runtime_enum.hpp>
#include <Kros/Utils/Invertible/invertible_operation.hpp>
#include <Kros/Utils/Poly/poly_variant.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/Media/Source.hpp"
#include "Kros/Aux/Media/Video/VideoFormat.hpp"

extern "C"
{
	struct v4l2_input;
	struct v4l2_output;
	struct v4l2_audio;
	struct v4l2_audioout;
	struct v4l2_format;
	struct v4l2_buffer;
	struct v4l2_query_ext_ctrl;
}

namespace Kros::Aux::Media::Sources
{
	//! \brief A Source implemented using V4L2 (Video for Linux 2).
	class V4lSource :
		public Source
	{
		public:
			using MicrosecondUnit =
				boost::units::make_scaled_unit
				<
					boost::units::si::time,
					boost::units::scale<10, boost::units::static_rational<-6>>
				>::type;

			using Duration =
				boost::units::quantity<boost::units::si::time>;

			// values copied from V4L documentation
			enum class PowerLineFrequencyFiltering
			{
				Disabled	= 0,
				_50Hz		= 1,
				_60Hz		= 2,
				Auto		= 3,
			};

			template <typename T, typename Enabled = void>
			class Control;

			V4lSource(const std::filesystem::path &path);
			virtual ~V4lSource();

			Utils::poly_flyweight<Video::VideoFormat> GetFormat();
			bool GetSupportsFormat(const Video::VideoFormat &format);
			bool TrySetFormat(const Video::VideoFormat &format);

			std::optional<Control<double>> GetGammaControl();
			std::optional<Control<bool>> GetAutoExposureControl();
			std::optional<Control<int32_t>> GetGainControl();
			std::optional<Control<Duration>> GetExposureControl();
		private:
			// These values come from V4L API documentation.
			enum class Priority
			{
				Unset		= 0,
				Background	= 1,
				Interactive	= 2,
				Default		= 2,
				Record		= 3,
			};

			// These values come from V4L API documentation.
			enum class Capabilities :
				uint32_t
			{
				VideoCapture			= 0x0000'0001,
				VideoCaptureMultiplane	= 0x0000'1000,
				VideoOutput				= 0x0000'0002,
				VideoOutputMultiplane	= 0x0000'2000,
				VideoMemToMem			= 0x0000'4000,
				VideoMemToMemMultiplane	= 0x0000'8000,
				VideoOverlay			= 0x0000'0004,
				VbiRawCapture			= 0x0000'0010,
				VbiRawOutput			= 0x0000'0020,
				VbiSlicedCapture		= 0x0000'0040,
				VbiSlicedOutput			= 0x0000'0080,
				RdsCapture				= 0x0000'0100,
				VideoOutputOverlay		= 0x0000'0200,
				HardwareFrequencySeek	= 0x0000'0400,
				RdsOutput				= 0x0000'0800,
				Tuner					= 0x0001'0000,
				Audio					= 0x0002'0000,
				Radio					= 0x0004'0000,
				Modulator				= 0x0008'0000,
				SdrCapture				= 0x0010'0000,
				ExtenedPixelFormat		= 0x0020'0000,
				SdrOutput				= 0x0040'0000,
				MetadataCapture			= 0x0080'0000,
				ReadWriteIo				= 0x0100'0000,
				AsyncIo					= 0x0200'0000,
				StreamingIo				= 0x0400'0000,
				MetadataOutput			= 0x0800'0000,
				Touch					= 0x1000'0000,
				LogicalCapabilities		= 0x8000'0000,
			};

			struct VideoInput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Type
				// TODO: ? SelectableAudioInputs
				// TODO: ? Tuner?
				// TODO: ? AnalogVideoStandards
				// TODO: ? Status
				// TODO: ? Capabilities

				VideoInput(const v4l2_input &input);
			};

			struct VideoOutput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Type
				// TODO: ? SelectableAudioInputs
				// TODO: ? Modulator
				// TODO: ? AnalogVideoStandards
				// TODO: ? Capabilities

				VideoOutput(const v4l2_output &output);
			};

			struct AudioInput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Capabilities
				// TODO: ? Mode

				AudioInput(const v4l2_audio &audio);
			};

			struct AudioOutput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Capabilities
				// TODO: ? Mode

				AudioOutput(const v4l2_audioout &audioout);
			};

			// These values are taken from V4L's documentation.
			enum class ControlFlags
			{
				Disabled		= 0x0001,
				Grabbed			= 0x0002,
				ReadOnly		= 0x0004,
				UpdatesOthers	= 0x0008,
				Inactive		= 0x0010,
				Slider			= 0x0020,
				WriteOnly		= 0x0040,
				Volatile		= 0x0080,
				HasPayload		= 0x0100,
				ExecuteOnWrite	= 0x0200,
				ModifyLayout	= 0x0400,
			};

			class ControlBase
			{
				protected:
					ControlBase(V4lSource* source, uint32_t controlId);
				protected:
					std::shared_ptr<V4lSource> mSource;
					uint32_t mControlId;
			};

			struct ControlImpl
			{
				uint32_t Id;
				std::array<char, 32> Name;
				V4lSource::ControlFlags Flags;

				ControlImpl(uint32_t id, const char (&name)[32], ControlFlags flags);
				virtual ~ControlImpl() = default;
			};

			struct IntegerControlImpl :
				public ControlImpl
			{
				uint32_t DefaultValue;
				uint32_t Minimum;
				uint32_t Maximum;
				uint32_t Step;

				IntegerControlImpl
				(
					uint32_t id, const char (&name)[32], ControlFlags flags,
					uint32_t defaultValue, uint32_t minimum, uint32_t maximum, uint32_t step
				);

				uint32_t GetValue(V4lSource* source) const;
				void SetValue(V4lSource* source, uint32_t value);
			};

			struct BooleanControlImpl :
				public ControlImpl
			{
				bool DefaultValue;

				BooleanControlImpl
				(
					uint32_t id, const char (&name)[32], ControlFlags flags,
					bool defaultValue
				);

				bool GetValue(V4lSource* source) const;
				void SetValue(V4lSource* source, bool value);
			};

			struct BitmaskControlImpl :
				public ControlImpl
			{
				std::bitset<32> DefaultValue;
				std::bitset<32> UsedBits;

				BitmaskControlImpl
				(
					uint32_t id, const char (&name)[32], ControlFlags flags,
					std::bitset<32> defaultValue, std::bitset<32> usedBits
				);

				std::bitset<32> GetValue(V4lSource* source) const;
				void SetValue(V4lSource* source, std::bitset<32> value);
			};

			struct StringControlImpl :
				public ControlImpl
			{
				uint32_t MinimumLength;
				uint32_t MaximumLength;
				uint32_t LengthStep;

				StringControlImpl
				(
					uint32_t id, const char (&name)[32], ControlFlags flags,
					uint32_t minLength, uint32_t maxLength, uint32_t lengthStep
				);

				std::string GetValue(V4lSource* source) const;
				void SetValue(V4lSource* source, std::string_view value);
			};

			struct EnumMenuControlImpl :
				public ControlImpl
			{
				Utils::runtime_enum_value<uint32_t> DefaultValue;
				std::unique_ptr<Utils::runtime_enum<uint32_t>> Enum;

				EnumMenuControlImpl
				(
					uint32_t id, const char (&name)[32], ControlFlags flags,
					Utils::runtime_enum_value<uint32_t> defaultValue, std::unique_ptr<Utils::runtime_enum<uint32_t>> &&enum_
				);

				Utils::runtime_enum_value<uint32_t> GetValue(V4lSource* source) const;
				void SetValue(V4lSource* source, Utils::runtime_enum_value<uint32_t> value);
			};

			using ControlImplVariant =
				Utils::poly_variant
				<
					ControlImpl,
					IntegerControlImpl,
					BooleanControlImpl,
					BitmaskControlImpl,
					StringControlImpl,
					EnumMenuControlImpl
				>;

			int mFd;

			size_t mV4lBuffersCount;

			// Capabilities
			Utils::Text::utf8 mDriverName;
			// TODO: ? mDriverVersion;
			Utils::Text::utf8 mName;
			Utils::Text::utf8 mBusInfo;
			Capabilities mPhysicalCapabilities;
			Capabilities mLogicalCapabilities;

			std::vector<VideoInput> mVideoInputs;
			std::vector<VideoOutput> mVideoOutputs;
			std::vector<AudioInput> mAudioInputs;
			std::vector<AudioOutput> mAudioOutputs;

			std::unordered_map<uint32_t, ControlImplVariant> mControls;

			std::unique_ptr<v4l2_format> mFormat;

			std::atomic_bool mContinueStreaming;
			std::thread mStreamThread;

			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override;

			Priority GetPriority();
			void SetPriority(Priority priority);

			IntegerControlImpl* GetIntegerControlImpl(uint32_t controlId);
			BooleanControlImpl* GetBooleanControlImpl(uint32_t controlId);
			EnumMenuControlImpl* GetEnumMenuControlImpl(uint32_t controlId);

			void InitializeControls();
			void AddControl(v4l2_query_ext_ctrl control);
			std::unique_ptr<Utils::runtime_enum<uint32_t>> CreateEnumMenuEnum(uint32_t controlId);

			void Queue(v4l2_buffer& buffer);
			bool Dequeue(v4l2_buffer& buffer);

			void InitializeStream();
			void HandleStreamThread(std::unique_ptr<OutStream> stream, std::promise<void> openedPromise);
	};

	template <typename T, typename Enabled>
	class V4lSource::Control :
		private ControlBase
	{
	};

	// INTEGER (unitless arithmetic)
	template <typename T>
	class V4lSource::Control<T, std::enable_if_t<std::is_arithmetic_v<T>>> :
		private ControlBase
	{
		friend V4lSource;

		public:
			T GetMinimum() const;
			T GetMaximum() const;
			T GetStep() const;
			T GetDefaultValue() const;

			T GetValue() const;
			void SetValue(T value);
		private:
			IntegerControlImpl* mImpl;
			Utils::invertible_operation<T(int32_t)> mConversion;

			Control(V4lSource* source, IntegerControlImpl* impl);

			template <typename Op>
			Control(V4lSource* source, IntegerControlImpl* impl, Op&& conversion);
	};

	// INTEGER (boost quantities)
	template <typename X, typename Y>
	class V4lSource::Control<boost::units::quantity<X, Y>, void> :
		private ControlBase
	{
		friend V4lSource;

		public:
			using value_type = boost::units::quantity<X, Y>;

			value_type GetMinimum() const;
			value_type GetMaximum() const;
			value_type GetStep() const;
			value_type GetDefaultValue() const;

			value_type GetValue() const;
			void SetValue(value_type value);
		private:
			IntegerControlImpl* mImpl;
			Utils::invertible_operation<value_type(int32_t)> mConversion;

			template <typename Op>
			Control(V4lSource* source, IntegerControlImpl* impl, Op&& conversion);
	};

	// BOOLEAN
	template <>
	class V4lSource::Control<bool, void> :
		private ControlBase
	{
		friend V4lSource;

		public:
			bool GetDefaultValue() const;

			bool GetValue() const;
			void SetValue(bool value);
		private:
			ControlImpl* mImpl;
			std::function<bool (const Control<bool>*)> mGetDefaultValue;
			std::function<bool (const Control<bool>*)> mGetValue;
			std::function<void (Control<bool>*, bool)> mSetValue;

			Control(V4lSource* source, BooleanControlImpl* impl);

			template <typename Op>
			Control(V4lSource* source, EnumMenuControlImpl* impl, Op&& conversion);
	};

	// BITMASK
	template <size_t N>
	class V4lSource::Control<std::bitset<N>, void> :
		private ControlBase
	{
		friend V4lSource;

		public:
			std::bitset<N> GetUsedBits() const;
			std::bitset<N> GetDefaultValue() const;

			std::bitset<N> GetValue() const;
			void SetValue(std::bitset<N> value);
		private:
			BitmaskControlImpl* mImpl;

			Control(V4lSource* source, BitmaskControlImpl* impl);
	};

	// STRING
	template <>
	class V4lSource::Control<std::string, void> :
		private ControlBase
	{
		friend V4lSource;

		public:
			uint32_t GetMinimumLength() const;
			uint32_t GetMaximumLength() const;
			uint32_t GetLengthStep() const;

			std::string GetValue() const;
			void SetValue(std::string value);
		private:
			StringControlImpl* mImpl;

			Control(V4lSource* source, StringControlImpl* impl);
	};

	// MENU
	template <typename T>
	class V4lSource::Control<T, std::enable_if_t<std::is_enum_v<T>>> :
		private ControlBase
	{
		friend V4lSource;

		public:
			T GetDefaultValue() const;

			T GetValue() const;
			void SetValue(T value);
		private:
			EnumMenuControlImpl* mImpl;

			Control(V4lSource* source, EnumMenuControlImpl* impl);
	};

	// TODO: INTEGER64, U8, U16, and U32
}

#include "detail/V4lSourceControl.hpp"

#endif
