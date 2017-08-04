#ifndef Unicorn_Aux_Clipboards_Clipboard_hpp
#define Unicorn_Aux_Clipboards_Clipboard_hpp

#include <memory>
#include <set>

#include <Unicorn/Utils/Text/any_text.hpp>

#include "Clip.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Clipboards
{
	/*!
		\brief A clipboard that can hold at least one Clip, an object copied by the user (e.g. copied text with Ctrl+C).
	*/
	class Clipboard
	{
		public:
			//! A functor that compares dates that Clips were created.
			struct TimeCreatedLess
			{
				bool operator()(const std::unique_ptr<Clip> &lhs, const std::unique_ptr<Clip> &rhs) const;
			};

			const std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> &GetClips();	//!< \return The set of Clips available from this Clipboard.
			Clip *GetPrimaryClip();														//!< \return The Clip that the user will most likely want to access.
			Clip *MakeClip(const Utils::Text::any_text &obj);							//!< \brief Store an object as a newly created Clip.
		private:
			std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> mClips;
	};
}
}
}

#endif
