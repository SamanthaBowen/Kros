#ifndef Unicorn_Aux_Clipboards_Clip_hpp
#define Unicorn_Aux_Clipboards_Clip_hpp

#include <chrono>
#include <optional>

#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn::Aux::Clipboards
{
	class Clipboard;

	/*!
		\brief An object copied by the user (e.g. copied text with Ctrl+C) along with metadata about how it was copied.
	*/
	class Clip
	{
		friend class Clipboard;

		public:
			// TODO: constexpr std::shared_ptr<Core::Domain> GetOrigin() const;
			std::chrono::steady_clock::time_point GetTimeCreated() const;	//!< \return The date and time the Clip was created.
			std::optional<Utils::Text::utf8> GetValue();					//!< \return The object that was copied or stored.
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
