#ifndef Unicorn_Aux_Media_StreamFormat_hpp
#define Unicorn_Aux_Media_StreamFormat_hpp

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>

namespace Unicorn::Aux::Media
{
	class StreamFormat :
		public Utils::cloneable<StreamFormat>,
		public Utils::equatable<StreamFormat>
	{
	};
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::StreamFormat>
	{
		std::size_t operator()(const Unicorn::Aux::Media::StreamFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
