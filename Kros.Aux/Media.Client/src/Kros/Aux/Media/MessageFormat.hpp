#ifndef Kros_Aux_Media_MessageFormat_hpp
#define Kros_Aux_Media_MessageFormat_hpp

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>

#include "Element.hpp"

namespace Kros::Aux::Media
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
	struct hash<Kros::Aux::Media::MessageFormat>
	{
		std::size_t operator()(const Kros::Aux::Media::MessageFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
