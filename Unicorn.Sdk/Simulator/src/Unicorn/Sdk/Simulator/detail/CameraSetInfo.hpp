#ifndef Unicorn_Sdk_Simulator_detail_CameraSetInfo_hpp
#define Unicorn_Sdk_Simulator_detail_CameraSetInfo_hpp

#include <filesystem>
#include <optional>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Utils/Geometry/Pose.hpp>

#include <opencv2/core.hpp>

#include "Unicorn/Sdk/Simulator/CameraInfo.hpp"

namespace Unicorn::Sdk::Simulator::detail
{
	class CameraPlacement
	{
		public:
			CameraPlacement(const CameraPlacement &obj);
			CameraPlacement(CameraPlacement &&obj);
			CameraPlacement(std::unique_ptr<CameraInfo> &&cameraInfo, const Utils::Geometry::Pose &pose);

			const CameraInfo &GetCameraInfo() const;
			const Utils::Geometry::Pose &GetPose() const;
		private:
			std::unique_ptr<CameraInfo> mCameraInfo;

			// TODO: Extrinsic Matrix?
			Utils::Geometry::Pose mPose;
	};

	inline const CameraInfo &CameraPlacement::GetCameraInfo() const
	{
		return *mCameraInfo;
	}

	inline const Utils::Geometry::Pose &CameraPlacement::GetPose() const
	{
		return mPose;
	}

	/* TODO:
	class CameraSetProfile
	{
		public:
			CameraSetProfile
			(
				std::unique_ptr<Utils::Geometry::Pose> &&monoPlacement,
				std::unique_ptr<Utils::Geometry::Pose> &&leftPlacement,
				std::unique_ptr<Utils::Geometry::Pose> &&rightPlacement
			);

			CameraSetProfile(const std::filesystem::path &file);

			const std::optional<Utils::Geometry::Pose> &GetMonoPlacement() const;
			const std::optional<Utils::Geometry::Pose> &GetLeftPlacement() const;
			const std::optional<Utils::Geometry::Pose> &GetRightPlacement() const;

			const cv::Vec3d &GetCvStereoTranslation() const;
			const cv::Matx33d &GetCvStereoRotation() const;
		private:
			std::optional<Utils::Geometry::Pose> mMono;
			std::optional<Utils::Geometry::Pose> mLeft;
			std::optional<Utils::Geometry::Pose> mRight;

			cv::Vec3d mStereoTranslation;
			cv::Matx33d mStereoRotation;
	};
	*/

	class CameraSetInfo
	{
		public:
			static CameraSetInfo CreateFromZedConfig(const std::filesystem::path &configPath, std::shared_ptr<Aux::Media::SourcePin> leftRawSource, std::shared_ptr<Aux::Media::SourcePin> rightRawSource);
			
			CameraSetInfo
			(
				std::unique_ptr<CameraPlacement> &&monoPlacement,
				std::unique_ptr<CameraPlacement> &&leftPlacement,
				std::unique_ptr<CameraPlacement> &&rightPlacement
			);

			CameraSetInfo
			(
				const std::filesystem::path &profilePath,
				std::unique_ptr<CameraInfo> &&monoInfo,
				std::unique_ptr<CameraInfo> &&leftInfo,
				std::unique_ptr<CameraInfo> &&rightInfo
			);

			const std::optional<CameraPlacement> &GetMonoPlacement() const;
			const std::optional<CameraPlacement> &GetLeftPlacement() const;
			const std::optional<CameraPlacement> &GetRightPlacement() const;

			const cv::Vec3d &GetCvStereoTranslation() const;
			const cv::Matx33d &GetCvStereoRotation() const;
		private:
			std::optional<CameraPlacement> mMono;
			std::optional<CameraPlacement> mLeft;
			std::optional<CameraPlacement> mRight;

			cv::Vec3d mStereoTranslation;
			cv::Matx33d mStereoRotation;

			CameraSetInfo
			(
				std::unique_ptr<CameraPlacement> &&monoPlacement,
				std::unique_ptr<CameraPlacement> &&leftPlacement,
				std::unique_ptr<CameraPlacement> &&rightPlacement,
				cv::Vec3d stereoTranslation,
				cv::Matx33d stereoRotation
			);
	};

	inline const std::optional<CameraPlacement> &CameraSetInfo::GetMonoPlacement() const
	{
		return mMono;
	}

	inline const std::optional<CameraPlacement> &CameraSetInfo::GetLeftPlacement() const
	{
		return mLeft;
	}

	inline const std::optional<CameraPlacement> &CameraSetInfo::GetRightPlacement() const
	{
		return mRight;
	}

	inline const cv::Vec3d &CameraSetInfo::GetCvStereoTranslation() const
	{
		return mStereoTranslation;
	}

	inline const cv::Matx33d &CameraSetInfo::GetCvStereoRotation() const
	{
		return mStereoRotation;
	}
}

#endif
