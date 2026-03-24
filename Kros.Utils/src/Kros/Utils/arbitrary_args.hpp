/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_arbitrary_args_hpp
#define Kros_Utils_arbitrary_args_hpp

#include <type_traits>
#include <utility>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename... Args>
		struct Tuple;
	}

	template <typename... Params>
	class arbitrary_params;

	template <typename... Args>
	struct arbitrary_args
	{
		template <typename... Params>
		friend class arbitrary_params;

		public:
			constexpr arbitrary_args(Args &&... args);
		private:
			detail::Tuple<Args &&...> mTuple;
	};

	template <typename... Args>
	arbitrary_args(Args &&... args) -> arbitrary_args<Args...>;

	template <typename... Params>
	class arbitrary_params
	{
		public:
			constexpr arbitrary_params(Params &... params);

			template <typename... Args>
			constexpr arbitrary_params &operator=(arbitrary_args<Args...> &&args);
		private:
			detail::Tuple<Params &...> mTuple;
	};

	namespace detail
	{
		template <typename... Args>
		struct Tuple;

		template <>
		struct Tuple<>
		{
			template <typename... SuffixArgs>
			constexpr Tuple<SuffixArgs...> Concat(Tuple<SuffixArgs...> suffix) const&;

			template <typename... SuffixArgs>
			constexpr Tuple<SuffixArgs...> Concat(Tuple<SuffixArgs...> suffix) &&;
		};

		template <typename Arg0, typename... ArgsR>
		struct Tuple<Arg0, ArgsR...>
		{
			Arg0 First;
			Tuple<ArgsR...> Rest;

			template <typename... SuffixArgs>
			constexpr Tuple<Arg0, ArgsR..., SuffixArgs...> Concat(Tuple<SuffixArgs...> suffix) const&;

			template <typename... SuffixArgs>
			constexpr Tuple<Arg0, ArgsR..., SuffixArgs...> Concat(Tuple<SuffixArgs...> suffix) &&;
		};

		inline constexpr Tuple<> ConstructTuple()
		{
			return Tuple<> {};
		}

		template <typename Arg0>
		inline constexpr Tuple<Arg0> ConstructTuple(Arg0 &&arg0)
		{
			return Tuple<Arg0> { std::forward<Arg0>(arg0), ConstructTuple() };
		}

		template <typename Arg0, typename... ArgsR>
		inline constexpr Tuple<Arg0, ArgsR...> ConstructTuple(Arg0 &&arg0, ArgsR &&... argsR)
		{
			return Tuple<Arg0, ArgsR...> { std::forward<Arg0>(arg0), ConstructTuple<ArgsR...>(std::forward<ArgsR>(argsR)...) };
		}

		template <typename... SuffixArgs>
		inline constexpr Tuple<SuffixArgs...> Tuple<>::Concat(Tuple<SuffixArgs...> suffix) const&
		{
			return std::move(suffix);
		}

		template <typename... SuffixArgs>
		inline constexpr Tuple<SuffixArgs...> Tuple<>::Concat(Tuple<SuffixArgs...> suffix) &&
		{
			return std::move(suffix);
		}

		template <typename Arg0, typename... ArgsR>
		template <typename... SuffixArgs>
		inline constexpr Tuple<Arg0, ArgsR..., SuffixArgs...> Tuple<Arg0, ArgsR...>::Concat(Tuple<SuffixArgs...> suffix) const&
		{
			return Tuple<Arg0, ArgsR..., SuffixArgs...> { First, Rest.Concat(std::move(suffix)) };
		}

		template <typename Arg0, typename... ArgsR>
		template <typename... SuffixArgs>
		inline constexpr Tuple<Arg0, ArgsR..., SuffixArgs...> Tuple<Arg0, ArgsR...>::Concat(Tuple<SuffixArgs...> suffix) &&
		{
			return Tuple<Arg0, ArgsR..., SuffixArgs...> { std::move(First), std::move(Rest).Concat(std::move(suffix)) };
		}

		template <typename Lhs>
		inline constexpr auto AssignElement(Lhs &lhs, Tuple<> rhs)
		{
			lhs = Lhs();
			return std::move(rhs);
		}

		template <typename Lhs, typename RhsArg0, typename... RhsArgsR>
		inline constexpr auto AssignElement(Lhs &lhs, Tuple<RhsArg0, RhsArgsR...> rhs)
		{
			if constexpr (std::is_assignable_v<Lhs, RhsArg0>)
			{
				lhs = std::move(rhs.First);
				return std::move(rhs.Rest);
			}
			else
				return Tuple<RhsArg0> { std::move(rhs.First) }.Concat(AssignElement(lhs, std::move(rhs.Rest)));
		}

		inline constexpr void Assign(Tuple<> lhs, Tuple<> rhs)
		{
		}

		template <typename LhsArg0, typename... LhsArgsR, typename... RhsArgs>
		inline constexpr void Assign(Tuple<LhsArg0 &, LhsArgsR &...> lhs, Tuple<RhsArgs...> rhs)
		{
			Assign(lhs.Rest, AssignElement(lhs.First, std::move(rhs)));
		}
	}

	template <typename... Args>
	inline constexpr arbitrary_args<Args...>::arbitrary_args(Args &&... args) :
		mTuple(detail::ConstructTuple<Args &&...>(std::forward<Args>(args)...))
	{
	}

	template <typename... Params>
	inline constexpr arbitrary_params<Params...>::arbitrary_params(Params &... params) :
		mTuple(detail::ConstructTuple<Params &...>(params...))
	{
	}

	template <typename... Params>
	template <typename... Args>
	inline constexpr arbitrary_params<Params...> &arbitrary_params<Params...>::operator=(arbitrary_args<Args...> &&args)
	{
		Assign(mTuple, std::move(args.mTuple));
		return *this;
	}
}

#endif
