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

#ifndef Kros_Utils_Resources_uri_hpp
#define Kros_Utils_Resources_uri_hpp

#include <filesystem>
#include <optional>

#include "Kros/Utils/Text/utf.hpp"

namespace Kros::Utils
{
	class uri;
	
	class uriauthority_view
	{
		friend uri;
		
		public:
			constexpr std::optional<Text::utf8_view> user_info() const;
			
			// TODO: Resources::host
			constexpr Text::utf8_view host() const;
			
			constexpr std::optional<Text::utf8_view> port_text() const;
			// TODO: std::optional<uint64_t> port() const;
		private:
			std::optional<Text::utf8_view> mUserInfo;
			Text::utf8_view mHostText;
			std::optional<Text::utf8_view> mPortText;
	};
	
	class uripath_view
	{
		friend uri;
		
		public:
			constexpr bool is_absolute() const;
			constexpr const std::vector<Text::utf8_view>& segments_encoded() const;
		private:
			bool mIsAbsolute;
			std::vector<Text::utf8_view> mSegments;
	};
	
	// TODO: uri and iri?
	// TODO: uriparser uses strictly URIs and not IRIs. We should be translating to IRIs for the components, but still storing URI internally?
	class uri
	{
		// TODO: URI normalization without Unicode normalization.
		
		public:
			static Text::utf8 percent_decode(Text::utf8_view encoded);
			static Text::utf8 percent_encode(Text::utf8_view decoded);
			
			uri(Text::utf8 value);
			explicit uri(const std::filesystem::path& fsPath);
			
			template <size_t N>
			uri(const char (&value)[N]);
			
			constexpr operator Text::utf8_view() const;
			explicit operator std::filesystem::path() const;

			bool operator ==(const uri& rhs) const;
			bool operator !=(const uri& rhs) const;

			constexpr Text::utf8_view ascii() const;
			
			// TODO: Change to Text::ascii::caselesstext_view.
			Text::utf8_view scheme() const;
			
			std::optional<uriauthority_view> authority() const;
			uripath_view path() const;
			
			std::optional<Text::utf8_view> query_encoded() const;
			std::optional<Text::utf8_view> fragment_encoded() const;
		private:
			Text::utf8 mValue;
	};
	
	inline constexpr std::optional<Text::utf8_view> uriauthority_view::user_info() const
	{
		return mUserInfo;
	}
	
	inline constexpr Text::utf8_view uriauthority_view::host() const
	{
		return mHostText;
	}
	
	inline constexpr std::optional<Text::utf8_view> uriauthority_view::port_text() const
	{
		return mPortText;
	}
	
	inline constexpr bool uripath_view::is_absolute() const
	{
		return mIsAbsolute;
	}
	
	inline constexpr const std::vector<Text::utf8_view>& uripath_view::segments_encoded() const
	{
		return mSegments;
	}
	
	template <size_t N>
	inline uri::uri(const char (&value)[N]) :
		uri(Text::utf8(value))
	{
	}
	
	inline constexpr uri::operator Text::utf8_view() const
	{
		return mValue;
	}
	
	inline bool uri::operator ==(const uri& rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline bool uri::operator !=(const uri& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr Text::utf8_view uri::ascii() const
	{
		return mValue;
	}
}

#endif
