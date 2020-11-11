#ifndef Unicorn_Aux_Media_Control_EndOfStream_hpp
#define Unicorn_Aux_Media_Control_EndOfStream_hpp

#include <typeindex>
#include <typeinfo>
#include <Unicorn/Utils/Poly/poly_flyweight.hpp>

#include "Unicorn/Aux/Media/Message.hpp"

namespace Unicorn::Aux::Media::Control
{
	//! \brief Message that indicates that no more Messages exist in the media after the given timestamp.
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

			static constexpr const Element Element = Element::Control;

			EndOfStream();
			EndOfStream(const Utils::poly_flyweight<Format> &format);

			virtual Message *clone() const& override;
			virtual Message *clone() && override;

			Utils::poly_flyweight<Format> GetFormat() const;
		private:
			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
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

	inline Message *EndOfStream::clone() const&
	{
		return new EndOfStream(*this);
	}

	inline Message *EndOfStream::clone() &&
	{
		return new EndOfStream(std::move(*this));
	}

	inline Utils::poly_flyweight<EndOfStream::Format> EndOfStream::GetFormat() const
	{
		return EndOfStream::Format();
	}

	inline Utils::poly_flyweight<MessageFormat> EndOfStream::GetFormatImpl() const
	{
		return GetFormat();
	}
}

#endif
