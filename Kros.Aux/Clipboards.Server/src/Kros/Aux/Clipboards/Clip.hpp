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

#ifndef Kros_Aux_Clipboards_Clip_hpp
#define Kros_Aux_Clipboards_Clip_hpp

#include <chrono>
#include <optional>

#include <Kros/Utils/Text/any_text.hpp>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Aux::Clipboards
{
	class Clipboard;

	//! \brief An object copied by the user (e.g. copied text with Ctrl+C) along with metadata about how it was copied.
	class Clip
	{
		friend class Clipboard;

		public:
			// TODO: constexpr std::shared_ptr<Core::Domain> GetOrigin() const;
			std::chrono::steady_clock::time_point GetTimeCreated() const;	//!< Get the time point when this was copied.
			std::optional<Utils::Text::utf8> GetValue() const;				//!< Get the object that was copied.
		private:
			std::chrono::steady_clock::time_point mTimeCreated;
			Utils::Text::utf8 mValue;

			Clip(const Utils::Text::any_text &obj);
	};

	inline std::chrono::steady_clock::time_point Clip::GetTimeCreated() const
	{
		return mTimeCreated;
	}
}

#endif
