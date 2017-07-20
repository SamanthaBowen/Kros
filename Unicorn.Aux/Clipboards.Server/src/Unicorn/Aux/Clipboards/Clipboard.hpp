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
	class Clipboard
	{
		public:
			struct TimeCreatedLess
			{
				bool operator()(const std::unique_ptr<Clip> &lhs, const std::unique_ptr<Clip> &rhs) const;
			};

			const std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> &GetClips();
			Clip *GetPrimaryClip();
			Clip *MakeClip(const Utils::Text::any_text &obj);
		private:
			std::multiset<std::unique_ptr<Clip>, TimeCreatedLess> mClips;
	};
}
}
}

#endif
