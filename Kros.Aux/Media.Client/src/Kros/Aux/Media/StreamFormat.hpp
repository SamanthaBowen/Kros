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

#ifndef Kros_Aux_Media_StreamFormat_hpp
#define Kros_Aux_Media_StreamFormat_hpp

#include <unordered_set>

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>
#include <Kros/Utils/Poly/poly_flyweight.hpp>

#include "Element.hpp"
#include "MessageFormat.hpp"
#include "StreamEncoding.hpp"

namespace Kros::Aux::Media
{
	//! \brief Provides a limited set of MessageFormats to expect in a media stream.
	class StreamFormat :
		public Utils::cloneable<StreamFormat>,
		public Utils::equatable<StreamFormat>
	{
		public:
			virtual ~StreamFormat() = default;

			Utils::poly_flyweight<StreamEncoding> GetEncoding() const;
			const std::unordered_set<Utils::poly_flyweight<MessageFormat>> &GetMessageFormats() const;
			virtual Utils::poly_flyweight<StreamFormat> GetElementFormat(Element element) const = 0;
		protected:
			StreamFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats);
		private:
			std::unordered_set<Utils::poly_flyweight<MessageFormat>> mMessageFormats;

			virtual Utils::poly_flyweight<StreamEncoding> GetEncodingStreamImpl() const = 0;
	};

	inline StreamFormat::StreamFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats) :
		mMessageFormats(std::move(messageFormats))
	{
	}

	inline Utils::poly_flyweight<StreamEncoding> StreamFormat::GetEncoding() const
	{
		return GetEncodingStreamImpl();
	}

	inline const std::unordered_set<Utils::poly_flyweight<MessageFormat>> &StreamFormat::GetMessageFormats() const
	{
		return mMessageFormats;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::StreamFormat>
	{
		std::size_t operator()(const Kros::Aux::Media::StreamFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
