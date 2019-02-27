#ifndef Unicorn_Aux_Media_MediaTimestampInfo_hpp
#define Unicorn_Aux_Media_MediaTimestampInfo_hpp

namespace Unicorn::Aux::Media
{
	/*!
		\brief Represents message timestamp information relative to the start of the observable portion of the media.
	*/
	class MediaTimestampInfo
	{
		public:
			MediaTimestampInfo() = default;
			MediaTimestampInfo(bool isAbsolute, std::chrono::steady_clock::duration timestamp);

			// TODO: MediaClock?

			/*!
				\brief Gets whether the timestamp value of 0 represents the absolute begining of the media.

				This is usually only false for long-running perpetual multimedia for which the beginning can not be dated (e.g. a TV station broadcast).
				If false, then a zero timestamp only represents the point where observation of the media began.

				\return Whether the timestamp value of 0 repesents the absolute begining of the media.
			*/
			bool GetIsAbsolute() const;

			/*!
				\brief Gets the timestamp relative to the start of the observable portion of the media.

				\return The timestamp relative to the start of the observable portion of the media.
			*/
			std::chrono::steady_clock::duration GetTimestamp() const;
		private:
			bool mIsAbsolute;
			std::chrono::steady_clock::duration mTimestamp;
	};

	inline MediaTimestampInfo::MediaTimestampInfo(bool isAbsolute, std::chrono::steady_clock::duration timestamp) :
		mIsAbsolute(isAbsolute),
		mTimestamp(timestamp)
	{
	}

	inline bool MediaTimestampInfo::GetIsAbsolute() const
	{
		return mIsAbsolute;
	}

	inline std::chrono::steady_clock::duration MediaTimestampInfo::GetTimestamp() const
	{
		return mTimestamp;
	}
}

#endif
