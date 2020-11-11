#ifndef Unicorn_Aux_Media_MessageFormat_hpp
#define Unicorn_Aux_Media_MessageFormat_hpp

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>

#include "Element.hpp"

namespace Unicorn::Aux::Media
{
	//! \brief Base class of description of Message contents.
	class MessageFormat :
		public Utils::cloneable<MessageFormat>,
		public Utils::equatable<MessageFormat>
	{
		public:
			virtual Element GetElement() const = 0;
	};

	namespace detail
	{
		template <typename TMessage>
		class MessageFormat_ :
			public MessageFormat
		{
			public:
				virtual Element GetElement() const override final;
		};

		template <typename TMessage>
		inline Element MessageFormat_<TMessage>::GetElement() const
		{
			return TMessage::Element;
		}
	}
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
