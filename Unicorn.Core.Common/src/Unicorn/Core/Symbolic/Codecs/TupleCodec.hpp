#ifndef Unicorn_Core_Symbolic_Codecs_TupleCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_TupleCodec_hpp

#include <array>
#include <tuple>
#include <utility>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	namespace detail
	{
		template <typename T, typename IndexSequence, typename... ElementCodecs>
		class TupleCodecImpl;

		template <typename Element0, typename Element1, typename ElementCodec0, typename ElementCodec1>
		class TupleCodecImpl<std::pair<Element0, Element1>, std::integer_sequence<size_t, 0, 1>, ElementCodec0, ElementCodec1>
		{
			private:
				const std::tuple<ElementCodec0, ElementCodec1> *mCodecs;
			public:
				inline constexpr TupleCodecImpl(const std::tuple<ElementCodec0, ElementCodec1> *codecs) :
					mCodecs(codecs)
				{
				}

				template <typename U, typename In>
				U Read(In &in) const
				{
					return
						std::pair<Element0, Element1>
						{
							std::get<0>(*mCodecs).template Read<Element0>(in),
							std::get<1>(*mCodecs).template Read<Element1>(in)
						};
				}

				inline constexpr size_t GetWriteSize(const std::pair<Element0, Element1> &tuple) const
				{
					return
						std::get<0>(*mCodecs).GetWriteSize(std::get<0>(tuple)) +
						std::get<1>(*mCodecs).GetWriteSize(std::get<1>(tuple));
				}

				template <typename Out>
				inline void Write(const std::pair<Element0, Element1> &obj, Out &out) const
				{
					std::get<0>(*mCodecs).Write(std::get<0>(obj), out);
					std::get<1>(*mCodecs).Write(std::get<1>(obj), out);
				}
		};

		template <typename... Elements, size_t... Is, typename... ElementCodecs>
		class TupleCodecImpl<std::tuple<Elements...>, std::integer_sequence<size_t, Is...>, ElementCodecs...>
		{
			private:
				template <typename Dummy, typename Target>
				using Substitute = Target;

				struct unit { constexpr unit() = default; };

				static constexpr size_t Add()
				{
					return 0;
				}

				template <typename Arg0, typename... ArgsR>
				static constexpr Arg0 Add(Arg0 arg0, ArgsR... argsR)
				{
					return arg0 + TupleCodecImpl::Add(argsR...);
				}

				static constexpr unit Do(std::initializer_list<unit> args)
				{
					return unit();
				}

				template <size_t I, typename Out>
				unit WriteI(const std::tuple<Elements...> &obj, Out &out) const
				{
					std::get<I>(*mCodecs).Write(std::get<I>(obj), out);
					return unit();
				}

				const std::tuple<ElementCodecs...> *mCodecs;
			public:
				inline constexpr TupleCodecImpl(const std::tuple<ElementCodecs...> *codecs) :
					mCodecs(codecs)
				{
				}

				template <typename U, typename In>
				U Read(In &in) const
				{
					return std::tuple<Elements...>{std::get<Is>(*mCodecs).template Read<Elements>(in)...};
				}

				inline constexpr size_t GetWriteSize(const std::tuple<Elements...> &tuple) const
				{
					return TupleCodecImpl::Add(std::get<Is>(*mCodecs).GetWriteSize(std::get<Is>(tuple))...);
				}

				template <typename Out>
				inline void Write(const std::tuple<Elements...> &obj, Out &out) const
				{
					TupleCodecImpl::Do({WriteI<Is>(obj, out)...});
				}
		};
	}

	template <typename... ElementCodecs>
	class TupleCodec
	{
		private:
			std::tuple<ElementCodecs...> mCodecs;
		public:
			constexpr TupleCodec() = default;

			constexpr TupleCodec(const ElementCodecs &... codecs) :
				mCodecs({codecs...})
			{
			}

			constexpr TupleCodec(ElementCodecs &&... codecs) :
				mCodecs({std::move(codecs)...})
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return
					detail::TupleCodecImpl<U, std::index_sequence_for<ElementCodecs...>, ElementCodecs...>
					(&mCodecs).template Read<U>(in);
			}

			template <typename Tuple>
			constexpr size_t GetWriteSize(const Tuple &tuple) const
			{
				return
					detail::TupleCodecImpl<Tuple, std::index_sequence_for<ElementCodecs...>, ElementCodecs...>
					(&mCodecs).template GetWriteSize(tuple);
			}

			template <typename Tuple, typename Out>
			void Write(const Tuple &obj, Out &out) const
			{
				return
					detail::TupleCodecImpl<Tuple, std::index_sequence_for<ElementCodecs...>, ElementCodecs...>
					(&mCodecs).template Write(obj, out);
			}
	};

	template <>
	class TupleCodec<>
	{
		template <typename... Us>
		friend class TupleCodec;

		public:
			template <typename U, typename In>
			U Read(In &data) const
			{
				return std::tuple<>();
			}

			constexpr size_t GetWriteSize(std::tuple<> tuple) const
			{
				return 0;
			}

			template <typename Out>
			void Write(std::tuple<> obj, Out &out) const
			{
			}
	};
}
}
}
}

#endif
