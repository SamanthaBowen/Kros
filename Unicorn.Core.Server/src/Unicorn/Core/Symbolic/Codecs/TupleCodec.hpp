#ifndef Unicorn_Core_Symbolic_Blobs_TupleBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_TupleBlob_hpp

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

		template <typename... Elements, size_t... Is, typename... ElementCodecs>
		class TupleCodecImpl<std::tuple<Elements...>, std::integer_sequence<size_t, Is...>, ElementCodecs...>
		{
			private:
				template <typename Dummy, typename Target>
				using Substitute = Target;

				struct unit { constexpr unit() {} };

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
				unit WriteI(const std::tuple<Elements...> &obj, Out &out)
				{
					std::get<I>(*mCodecs).Write(std::get<I>(obj), out);
					return unit();
				}

				std::tuple<ElementCodecs...> *mCodecs;
			public:
				inline constexpr TupleCodecImpl(std::tuple<ElementCodecs...> *codecs) :
					mCodecs(codecs)
				{
				}

				template <typename U>
				U Read(char *&data)
				{
					return std::tuple<Elements...>{std::get<Is>(*mCodecs).template Read<Elements>(data)...};
				}

				inline constexpr size_t GetWriteSize(const std::tuple<Elements...> &tuple)
				{
					return TupleCodecImpl::Add<Elements...>(std::get<Is>(*mCodecs).GetWriteSize(std::get<Is>(tuple))...);
				}

				template <typename Out>
				inline void Write(const std::tuple<Elements...> &obj, Out &out)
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

			template <typename U>
			U Read(char *&data)
			{
				return
					detail::TupleCodecImpl<U, std::index_sequence_for<ElementCodecs...>, ElementCodecs...>
					(&mCodecs).template Read<U>(data);
			}

			template <typename Tuple>
			constexpr size_t GetWriteSize(const Tuple &tuple)
			{
				return
					detail::TupleCodecImpl<Tuple, std::index_sequence_for<ElementCodecs...>, ElementCodecs...>
					(&mCodecs).template GetWriteSize(tuple);
			}

			template <typename Tuple, typename Out>
			void Write(const Tuple &obj, Out &out)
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
			template <typename U>
			U Read(char *&data)
			{
				return std::tuple<>();
			}

			constexpr size_t GetWriteSize(std::tuple<> tuple)
			{
				return 0;
			}

			template <typename Out>
			void Write(std::tuple<> obj, Out &out)
			{
			}
	};
}
}
}
}

#endif
