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

#ifndef Kros_Aux_Media_Control_FormatChange_hpp
#define Kros_Aux_Media_Control_FormatChange_hpp

#include <typeindex>
#include <typeinfo>
#include <Kros/Utils/Poly/poly_flyweight.hpp>

#include "Kros/Aux/Media/Message.hpp"
#include "Kros/Aux/Media/StreamFormat.hpp"

namespace Kros::Aux::Media::Control
{
	//! \brief Message that indicates that Messages in the media after the given timestamp adhere to a new StreamFormat.
	class FormatChange :
		public Message
	{
		public:
			class Format :
				public detail::MessageFormat_<FormatChange>
			{
				public:
					Format();

					virtual bool equals(const MessageFormat &other) const override;
					virtual size_t hash_code() const override;
					virtual MessageFormat *clone() const& override;
			};

			static constexpr const Element Element = Element::Control;

			FormatChange();
			FormatChange(const FormatChange &other) = default;
			FormatChange(FormatChange &&other) = default;
			FormatChange(const Utils::poly_flyweight<Format> &format);

			FormatChange &operator =(const FormatChange &rhs) = default;
			FormatChange &operator =(FormatChange &&rhs) = default;

			virtual Message *clone() const& override;
			virtual Message *clone() && override;

			//Utils::poly_flyweight<Format> GetFormat() const;

			Utils::poly_flyweight<StreamFormat> GetStreamFormat() const;
			void SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat);
		private:
			Utils::poly_flyweight<StreamFormat> mStreamFormat;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
	};

	inline FormatChange::Format::Format()
	{
	}

	inline bool FormatChange::Format::equals(const MessageFormat &other) const
	{
		return dynamic_cast<const FormatChange::Format *>(&other);
	}

	inline size_t FormatChange::Format::hash_code() const
	{
		return std::type_index(typeid(FormatChange)).hash_code();
	}

	inline MessageFormat *FormatChange::Format::clone() const&
	{
		return new FormatChange::Format();
	}

	/*
	inline FormatChange &FormatChange::operator =(const FormatChange &rhs)
	{
		mStreamFormat = rhs.mStreamFormat;
		Message::operator =((Message &)rhs);
		return *this;
	}

	inline FormatChange &FormatChange::operator =(FormatChange &&rhs)
	{
		mStreamFormat = std::move(rhs.mStreamFormat);
		Message::operator =((Message &)rhs);
		return *this;
	}
	*/

	inline Message *FormatChange::clone() const&
	{
		return new FormatChange(*this);
	}

	inline Message *FormatChange::clone() &&
	{
		return new FormatChange(std::move(*this));
	}

	/*
	inline Utils::poly_flyweight<FormatChange::Format> FormatChange::GetFormat() const
	{
		return FormatChange::Format();
	}
	*/

	inline Utils::poly_flyweight<MessageFormat> FormatChange::GetFormatImpl() const
	{
		return FormatChange::Format();
	}

	inline Utils::poly_flyweight<StreamFormat> FormatChange::GetStreamFormat() const
	{
		return mStreamFormat;
	}

	inline void FormatChange::SetStreamFormat(const Utils::poly_flyweight<StreamFormat> &streamFormat)
	{
		mStreamFormat = streamFormat;
	}
}

#endif
