#ifndef Unicorn_Aux_Media_StreamEncoding_hpp
#define Unicorn_Aux_Media_StreamEncoding_hpp

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>

namespace Unicorn::Aux::Media
{
	//! \brief Represents a general protocol of encoding Messages in a Stream.
	class StreamEncoding :
		public Utils::cloneable<StreamEncoding>,
		public Utils::equatable<StreamEncoding>
	{
	};
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::StreamEncoding>
	{
		std::size_t operator()(const Unicorn::Aux::Media::StreamEncoding &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
