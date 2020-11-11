#ifndef Unicorn_Aux_Media_StreamFormat_hpp
#define Unicorn_Aux_Media_StreamFormat_hpp

#include <unordered_set>

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Element.hpp"
#include "MessageFormat.hpp"
#include "StreamEncoding.hpp"

namespace Unicorn::Aux::Media
{
	//! \brief Provides a limited set of MessageFormats to expect in a media stream.
	class StreamFormat :
		public Utils::cloneable<StreamFormat>,
		public Utils::equatable<StreamFormat>
	{
		public:
			virtual ~StreamFormat() = default;

			Utils::poly_flyweight<StreamEncoding> GetEncoding() const;
			const std::unordered_set<Utils::poly_flyweight<MessageFormat>> &GetMessageFormats() const;
			virtual Utils::poly_flyweight<StreamFormat> GetElementFormat(Element element) const = 0;
		protected:
			StreamFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats);
		private:
			std::unordered_set<Utils::poly_flyweight<MessageFormat>> mMessageFormats;

			virtual Utils::poly_flyweight<StreamEncoding> GetEncodingStreamImpl() const = 0;
	};

	inline StreamFormat::StreamFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats) :
		mMessageFormats(std::move(messageFormats))
	{
	}

	inline Utils::poly_flyweight<StreamEncoding> StreamFormat::GetEncoding() const
	{
		return GetEncodingStreamImpl();
	}

	inline const std::unordered_set<Utils::poly_flyweight<MessageFormat>> &StreamFormat::GetMessageFormats() const
	{
		return mMessageFormats;
	}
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
