#ifndef Unicorn_Aux_Colors_channel_traits_hpp
#define Unicorn_Aux_Colors_channel_traits_hpp

#include <type_traits>
#include <limits>

namespace Unicorn
{
namespace Aux
{
namespace Colors
{
namespace detail
{
	template <typename T, typename Enabled = void>
	struct channel_traits;

	template <typename T>
	struct channel_traits<T, std::enable_if_t<std::is_integral_v<T>>>
	{
		static constexpr T min = 0;
		static constexpr T max = std::numeric_limits<T>::max();

		template <typename U>
		static constexpr U to(T src)
		{
			return U(channel_traits<U>::max * double(src) / max);
		}

		template <typename U>
		static constexpr T from(U src)
		{
			return T(max * double(src) / channel_traits<U>::max);
		}
	};

	template <typename T>
	struct channel_traits<T, std::enable_if_t<std::is_floating_point_v<T>>>
	{
		static constexpr T min = 0.0;
		static constexpr T max = 1.0;

		template <typename U>
		static constexpr U to(T src)
		{
			return U(channel_traits<U>::max * src);
		}

		template <typename U>
		static constexpr T from(U src)
		{
			return T(src) / channel_traits<U>::max;
		}
	};
}
}
}
}

#endif
