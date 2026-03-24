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

#ifndef Kros_Aux_Media_InitialStreamFormat_hpp
#define Kros_Aux_Media_InitialStreamFormat_hpp

#include "StreamFormat.hpp"

namespace Kros::Aux::Media
{
	// TODO: Rename to BlankStream, UninitializedStream, EmptyStream, or something else?
	//! \brief StreamFormat for streams with no content except for basic Control messages.
	class InitialStreamFormat final :
		public StreamFormat
	{
		public:
			class Encoding final :
				public StreamEncoding
			{
				public:
					virtual bool equals(const StreamEncoding &other) const override;
					virtual size_t hash_code() const override;
					virtual StreamEncoding *clone() const& override;
			};

			InitialStreamFormat();
			virtual ~InitialStreamFormat() = default;

			virtual bool equals(const StreamFormat &other) const override;
			virtual size_t hash_code() const override;
			virtual StreamFormat *clone() const& override;

			virtual Utils::poly_flyweight<StreamFormat> GetElementFormat(Element element) const override final;
		private:
			virtual Utils::poly_flyweight<StreamEncoding> GetEncodingStreamImpl() const override;
	};

	inline bool InitialStreamFormat::Encoding::equals(const StreamEncoding &other) const
	{
		return dynamic_cast<const InitialStreamFormat::Encoding *>(&other);
	}

	inline size_t InitialStreamFormat::Encoding::hash_code() const
	{
		return std::hash<std::type_index>()(std::type_index(typeid(InitialStreamFormat::Encoding)));
	}

	inline StreamEncoding *InitialStreamFormat::Encoding::clone() const&
	{
		return new InitialStreamFormat::Encoding();
	}

	inline bool InitialStreamFormat::equals(const StreamFormat &other) const
	{
		return dynamic_cast<const InitialStreamFormat *>(&other);
	}

	inline size_t InitialStreamFormat::hash_code() const
	{
		return std::hash<std::type_index>()(std::type_index(typeid(InitialStreamFormat)));
	}

	inline StreamFormat *InitialStreamFormat::clone() const&
	{
		return new InitialStreamFormat(*this);
	}

	inline Utils::poly_flyweight<StreamEncoding> InitialStreamFormat::GetEncodingStreamImpl() const
	{
		return InitialStreamFormat::Encoding();
	}
}

#endif
