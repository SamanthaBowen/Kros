#ifndef Unicorn_Aux_Clipboards_Clip_hpp
#define Unicorn_Aux_Clipboards_Clip_hpp

#include <boost/date_time/posix_time/ptime.hpp>
#include <boost/optional/optional.hpp>
#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Clipboards
{
	class Clipboard;

	/*!
		\brief An object copied by the user (e.g. copied text with Ctrl+C) along with metadata about how it was copied.
	*/
	class Clip
	{
		friend class Clipboard;

		public:
			// TODO: constexpr std::shared_ptr<Core::Fragment> GetOrigin() const;
			boost::posix_time::ptime GetTimeCreated() const;	//!< \return The date and time the Clip was created.
			boost::optional<Utils::Text::utf8> GetValue();		//!< \return The object that was copied or stored.
		private:
			boost::posix_time::ptime mTimeCreated;
			Utils::Text::utf8 mValue;

			Clip(const Utils::Text::any_text &obj);
	};

	inline boost::posix_time::ptime Clip::GetTimeCreated() const
	{
		return mTimeCreated;
	}
}
}
}

#endif
