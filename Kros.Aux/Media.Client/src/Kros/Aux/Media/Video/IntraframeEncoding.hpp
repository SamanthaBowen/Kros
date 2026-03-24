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

#ifndef Kros_Aux_Media_Video_IntraframeEncoding_hpp
#define Kros_Aux_Media_Video_IntraframeEncoding_hpp

#include <memory>

#include "VideoEncoding.hpp"
#include "ImageEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief VideoEncoding where all information about each frame is carried in a single Frame message.
	class IntraframeEncoding :
		public VideoEncoding
	{
		public:
			IntraframeEncoding(ImageEncoding frameFormat);
			virtual ~IntraframeEncoding() = default;

			virtual bool equals(const StreamEncoding &other) const override;
			virtual size_t hash_code() const override;
			virtual StreamEncoding *clone() const& override;

			ImageEncoding GetFrameEncoding() const;
		private:
			ImageEncoding mFrameEncoding;
	};

	inline IntraframeEncoding::IntraframeEncoding(ImageEncoding frameEncoding) :
		mFrameEncoding(frameEncoding)
	{
	}

	inline bool IntraframeEncoding::equals(const StreamEncoding &other) const
	{
		if (const auto otherF = dynamic_cast<const IntraframeEncoding *>(&other))
			return mFrameEncoding == otherF->mFrameEncoding;
		else
			return false;
	}

	inline size_t IntraframeEncoding::hash_code() const
	{
		return
			Utils::combined_hash
			(
				std::type_index(typeid(IntraframeEncoding)),
				mFrameEncoding
			);
	}

	inline StreamEncoding *IntraframeEncoding::clone() const&
	{
		return new IntraframeEncoding(*this);
	}

	inline ImageEncoding IntraframeEncoding::GetFrameEncoding() const
	{
		return mFrameEncoding;
	}
}

#endif
