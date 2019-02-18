#ifndef Unicorn_Aux_Media_MessageFormat_hpp
#define Unicorn_Aux_Media_MessageFormat_hpp

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>

namespace Unicorn::Aux::Media
{
	class MessageFormat :
		public Utils::cloneable<MessageFormat>,
		public Utils::equatable<MessageFormat>
	{
	};
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::MessageFormat>
	{
		std::size_t operator()(const Unicorn::Aux::Media::MessageFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
