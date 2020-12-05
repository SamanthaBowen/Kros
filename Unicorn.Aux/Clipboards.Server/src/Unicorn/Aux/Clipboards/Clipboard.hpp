#ifndef Unicorn_Aux_Clipboards_Clipboard_hpp
#define Unicorn_Aux_Clipboards_Clipboard_hpp

#include <memory>
#include <set>

#include <Unicorn/Utils/Text/any_text.hpp>

#include "Clip.hpp"

namespace Unicorn::Aux::Clipboards
{
	//! \brief A clipboard that can hold at least one Clip, an object copied by the user (e.g. copied text with Ctrl+C).
	class Clipboard
	{
		public:
			//! \brief A functor that compares dates that Clips were created.
			struct TimeCreatedLess
			{
				bool operator()(const std::unique_ptr<Clip> &lhs, const std::unique_ptr<Clip> &rhs) const;
			};

			//! \brief Get the set of Clips available from this Clipboard.
			const std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> &GetClips();

			/*!
				\brief Get the Clip that the user will most likely want to access.

				\returns A pointer to the clip, or nullptr if no clips exist.
			*/
			const Clip *GetPrimaryClip();

			//! \brief Store an object as a newly created Clip.
			const Clip *CreateClip(const Utils::Text::any_text &obj);
		private:
			std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> mClips;
	};
}

#endif
