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

#ifndef Kros_Aux_Media_Video_IntraframeFormat_hpp
#define Kros_Aux_Media_Video_IntraframeFormat_hpp

#include <memory>
#include <optional>

#include <boost/rational.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>

#include "FrameFormat.hpp"
#include "VideoFormat.hpp"
#include "IntraframeEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief VideoFormat where all information about each frame is carried in a single Frame message.
	class IntraframeFormat :
		public VideoFormat
	{
		public:
			using Frequency = boost::units::quantity<boost::units::si::frequency, boost::rational<int32_t>>;

			IntraframeFormat(const Utils::poly_flyweight<FrameFormat>& frameFormat, std::optional<Frequency> nominalFramerate = std::nullopt);
			virtual ~IntraframeFormat() = default;

			virtual bool equals(const StreamFormat &other) const override;
			virtual size_t hash_code() const override;
			virtual StreamFormat *clone() const& override;

			const Utils::poly_flyweight<FrameFormat>& GetFrameFormat() const;
			std::optional<Frequency> GetNominalFramerate() const;
		private:
			Utils::poly_flyweight<FrameFormat> mFrameFormat;
			std::optional<Frequency> mFramerateNominal;

			virtual Utils::poly_flyweight<VideoEncoding> GetEncodingVideoImpl() const override;
	};

	inline bool IntraframeFormat::equals(const StreamFormat &other) const
	{
		if (const auto otherF = dynamic_cast<const IntraframeFormat *>(&other))
		{
			return
				(mFrameFormat == otherF->mFrameFormat) and
				(mFramerateNominal == otherF->mFramerateNominal);
		}
		else
			return false;
	}

	inline size_t IntraframeFormat::hash_code() const
	{
		if (mFramerateNominal)
		{
			return
				Utils::combined_hash
				(
					std::type_index(typeid(IntraframeFormat)),
					mFrameFormat,
					mFramerateNominal->value().numerator(),
					mFramerateNominal->value().denominator()
				);
		}
		else
		{
			return
				Utils::combined_hash
				(
					std::type_index(typeid(IntraframeFormat)),
					mFrameFormat,
					std::numeric_limits<int32_t>::lowest(),
					int32_t(0)
				);
		}
	}

	inline StreamFormat *IntraframeFormat::clone() const&
	{
		return new IntraframeFormat(*this);
	}

	inline Utils::poly_flyweight<VideoEncoding> IntraframeFormat::GetEncodingVideoImpl() const
	{
		return IntraframeEncoding(mFrameFormat->GetImageFormat().get().GetEncoding());
	}

	inline const Utils::poly_flyweight<FrameFormat>& IntraframeFormat::GetFrameFormat() const
	{
		return mFrameFormat;
	}

	inline std::optional<IntraframeFormat::Frequency> IntraframeFormat::GetNominalFramerate() const
	{
		return mFramerateNominal;
	}
}

#endif
