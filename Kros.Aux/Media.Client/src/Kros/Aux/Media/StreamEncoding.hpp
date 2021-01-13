#ifndef Kros_Aux_Media_StreamEncoding_hpp
#define Kros_Aux_Media_StreamEncoding_hpp

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>

namespace Kros::Aux::Media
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
	struct hash<Kros::Aux::Media::StreamEncoding>
	{
		std::size_t operator()(const Kros::Aux::Media::StreamEncoding &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
