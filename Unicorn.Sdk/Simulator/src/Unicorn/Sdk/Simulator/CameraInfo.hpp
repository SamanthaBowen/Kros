#ifndef Unicorn_Sdk_Simulator_CameraInfo_hpp
#define Unicorn_Sdk_Simulator_CameraInfo_hpp

#include <filesystem>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Media/SourcePin.hpp>

#include <opencv2/core.hpp>

#include "CameraProfile.hpp"

namespace Unicorn::Sdk::Simulator
{
	namespace Viewers
	{
		class ArCamera;
	}

	class CameraInfo
	{
		friend Viewers::ArCamera;

		public:
			CameraInfo
			(
				std::shared_ptr<Aux::Media::SourcePin> rawSource,
				CameraOrientation orientation,
				CameraProfile &&profile
			);

			CameraInfo
			(
				const Utils::Text::utf8 &devicePath,
				CameraOrientation orientation,
				CameraProfile &&profile
			);

			CameraInfo
			(
				const Utils::Text::utf8 &devicePath,
				CameraOrientation orientation,
				const std::filesystem::path &profilePath
			);

			const std::shared_ptr<Aux::Media::SourcePin> &GetRawSource() const;

			const CameraProfile &GetProfile() const;
			void SetProfile(CameraProfile &&profile);

			CameraOrientation GetOrientation() const;

			cv::Mat GenerateCvCameraMatrix(boost::qvm::vec<uint32_t, 2> sizeInPixels) const;
			cv::Mat GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence coefs) const;
		private:
			std::shared_ptr<Aux::Media::SourcePin> mRawSource;
			//Utils::Text::utf8 mDevicePath;
			CameraOrientation mOrientation;
			CameraProfile mProfile;
	};

	inline const std::shared_ptr<Aux::Media::SourcePin> &CameraInfo::GetRawSource() const
	{
		return mRawSource;
	}

	inline const CameraProfile &CameraInfo::GetProfile() const
	{
		return mProfile;
	}

	inline void CameraInfo::SetProfile(CameraProfile &&profile)
	{
		mProfile = std::move(profile);
	}

	inline CameraOrientation CameraInfo::GetOrientation() const
	{
		return mOrientation;
	}

	inline cv::Mat CameraInfo::GenerateCvCameraMatrix(boost::qvm::vec<uint32_t, 2> sizeInPixels) const
	{
		return mProfile.GenerateCvCameraMatrix(sizeInPixels, mOrientation);
	}

	inline cv::Mat CameraInfo::GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence coefs) const
	{
		return mProfile.GenerateCvDistortionCoefficents(coefs, mOrientation);
	}
}

#endif
