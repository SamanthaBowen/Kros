#ifndef Unicorn_Aux_Media_EndOfStream_hpp
#define Unicorn_Aux_Media_EndOfStream_hpp

#include <typeindex>
#include <typeinfo>
#include <Unicorn/Utils/poly_flyweight.hpp>

#include "Message.hpp"

namespace Unicorn::Aux::Media
{
	class EndOfStream :
		public Message
	{
		public:
			class Format :
				public detail::MessageFormat_<EndOfStream>
			{
				public:
					Format();

					virtual bool equals(const MessageFormat &other) const override;
					virtual size_t hash_code() const override;
					virtual MessageFormat *clone() const& override;
			};

			EndOfStream();
			EndOfStream(const Utils::poly_flyweight<Format> &format);

			Utils::poly_flyweight<Format> GetFormat() const;
	};

	inline EndOfStream::Format::Format()
	{
	}

	inline bool EndOfStream::Format::equals(const MessageFormat &other) const
	{
		return dynamic_cast<const EndOfStream::Format *>(&other);
	}

	inline size_t EndOfStream::Format::hash_code() const
	{
		return std::type_index(typeid(EndOfStream)).hash_code();
	}

	inline MessageFormat *EndOfStream::Format::clone() const&
	{
		return new EndOfStream::Format();
	}

	inline EndOfStream::EndOfStream()
	{
	}

	inline EndOfStream::EndOfStream(const Utils::poly_flyweight<Format> &format)
	{
	}

	inline Utils::poly_flyweight<EndOfStream::Format> EndOfStream::GetFormat() const
	{
		return EndOfStream::Format();
	}
}

#endif
