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

	class Clip
	{
		friend class Clipboard;

		public:
			// TODO: constexpr std::shared_ptr<Core::Fragment> GetOrigin() const;
			boost::posix_time::ptime GetTimeCreated() const;
			boost::optional<Utils::Text::utf8> GetValue();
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
