#ifndef Kros_Utils_intrusive_flyweight_hpp
#define Kros_Utils_intrusive_flyweight_hpp

#include <boost/flyweight.hpp>
#include <boost/flyweight/key_value.hpp>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		struct intrusive_flyweight_key_extractor
		{
			const auto& operator()(const T& obj) const
			{
				return obj.get_key();
			}
		};

		template <typename T>
		using intrusive_flyweight_key_type = std::decay_t<decltype(std::declval<T>().get_key())>;
	}

	template <typename T>
	using intrusive_flyweight =
		boost::flyweights::flyweight
		<
			boost::flyweights::key_value
			<
				detail::intrusive_flyweight_key_type<T>,
				T,
				detail::intrusive_flyweight_key_extractor<T>
			>
		>;
}

#endif
