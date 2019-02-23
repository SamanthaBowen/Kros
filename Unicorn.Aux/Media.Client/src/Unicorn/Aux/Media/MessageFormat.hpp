#ifndef Unicorn_Aux_Media_MessageFormat_hpp
#define Unicorn_Aux_Media_MessageFormat_hpp

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/equatable.hpp>

#include "PoolExhaustionBehavior.hpp"

namespace Unicorn::Aux::Media
{
	class PoolBase;

	enum class Element
	{
		Control,
		Video,
		// TODO: Audio,
		// TODO: Captioning or Captions,
		// TODO: Metadata
	};

	class MessageFormat :
		public Utils::cloneable<MessageFormat>,
		public Utils::equatable<MessageFormat>
	{
		public:
			virtual Element GetElement() const = 0;
			virtual std::unique_ptr<PoolBase> CreatePool(size_t buffersCount, PoolExhaustionBehavior exhaustionBehavior) const = 0;
	};

	namespace detail
	{
		template <typename TMessage>
		class MessageFormat_ :
			public MessageFormat
		{
			public:
				virtual Element GetElement() const override final;
				virtual std::unique_ptr<PoolBase> CreatePool(size_t buffersCount, PoolExhaustionBehavior exhaustionBehavior) const override final;
		};
	}
}

#include "Pool.hpp"

namespace Unicorn::Aux::Media::detail
{
	template <typename TMessage>
	inline Element MessageFormat_<TMessage>::GetElement() const
	{
		return TMessage::Element;
	}

	template <typename TMessage>
	inline std::unique_ptr<PoolBase> MessageFormat_<TMessage>::CreatePool(size_t buffersCount, PoolExhaustionBehavior exhaustionBehavior) const
	{
		return std::make_unique<Pool<TMessage>>((const typename TMessage::Format &)(*this), buffersCount, exhaustionBehavior);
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
