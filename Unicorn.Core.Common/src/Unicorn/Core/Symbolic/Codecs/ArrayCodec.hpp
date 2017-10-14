#ifndef Unicorn_Core_Symbolic_Codecs_ArrayCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ArrayCodec_hpp

#include <array>
#include <utility>
#include <vector>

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
		template <size_t I, typename T>
		T &&Forward(T &&obj)
		{
			return std::forward<T>(obj);
		}

		template <typename ElementCodec, size_t Length, typename U, typename IndexSequence = std::make_index_sequence<Length>>
		class ArrayCodecImpl
		{
		};

		template <typename ElementCodec, size_t Length, typename U, size_t... Is>
		class ArrayCodecImpl<ElementCodec, Length, U, std::index_sequence<Is...>>
		{
			private:
				const ElementCodec *mElementCodec;

				using ElementType = std::decay_t<decltype(*std::declval<U>().begin())>;
			public:
				constexpr ArrayCodecImpl(const ElementCodec *elementCodec) :
					mElementCodec(elementCodec)
				{
				};

				template <typename In>
				U Read(In &in) const
				{
					return { Forward<Is>(mElementCodec->template Read<ElementType>(in))... };
				}
		};

		template <typename ElementCodec, size_t Length, typename Ue, size_t... Is>
		class ArrayCodecImpl<ElementCodec, Length, Ue[Length], std::index_sequence<Is...>>
		{
			private:
				using Array = Ue[Length];

				const ElementCodec *mElementCodec;
			public:
				constexpr ArrayCodecImpl(const ElementCodec *elementCodec) :
					mElementCodec(elementCodec)
				{
				};

				constexpr size_t GetWriteSize(const Array &obj) const
				{
					// TODO: Use +... fold expression.

					size_t writeSize = 0;
					for (size_t i = 0; i < Length; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const Array &obj, Out &out) const
				{
					// TODO: Use ,... fold expression.

					for (size_t i = 0; i < Length; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};

		template <typename ElementCodec, size_t Length, typename Ue, size_t... Is>
		class ArrayCodecImpl<ElementCodec, Length, std::array<Ue, Length>, std::index_sequence<Is...>>
		{
			private:
				const ElementCodec *mElementCodec;
			public:
				constexpr ArrayCodecImpl(const ElementCodec *elementCodec) :
					mElementCodec(elementCodec)
				{
				};

				template <typename In>
				std::array<Ue, Length> Read(In &in) const
				{
					return { Forward<Is>(mElementCodec->template Read<Ue>(in))... };
				}

				constexpr size_t GetWriteSize(const std::array<Ue, Length> &obj) const
				{
					// TODO: Use +... fold expression.

					size_t writeSize = 0;
					for (size_t i = 0; i < Length; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::array<Ue, Length> &obj, Out &out) const
				{
					// TODO: Use ,... fold expression.

					for (size_t i = 0; i < Length; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};

		template <typename ElementCodec, size_t Length, typename Ue, size_t... Is>
		class ArrayCodecImpl<ElementCodec, Length, std::vector<Ue>, std::index_sequence<Is...>>
		{
			private:
				const ElementCodec *mElementCodec;
			public:
				constexpr ArrayCodecImpl(const ElementCodec *elementCodec) :
					mElementCodec(elementCodec)
				{
				};

				template <typename In>
				std::vector<Ue> Read(In &in) const
				{
					return { Forward<Is>(mElementCodec->template Read<Ue>(in))... };
				}

				constexpr size_t GetWriteSize(const std::vector<Ue> &obj) const
				{
					// TODO: Use +... fold expression.

					size_t writeSize = 0;
					for (size_t i = 0; i < Length; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::vector<Ue> &obj, Out &out) const
				{
					// TODO: Use ,... fold expression.

					for (size_t i = 0; i < Length; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};
	}

	template <typename ElementCodec, size_t Length>
	class ArrayCodec
	{
		private:
			ElementCodec mElementCodec;
		public:
			constexpr ArrayCodec(ElementCodec &&elementCodec = ElementCodec()) :
			mElementCodec(std::move(elementCodec))
			{
			};

			template <typename U, typename In>
			U Read(In &in) const
			{
				return detail::ArrayCodecImpl<ElementCodec, Length, U>(&mElementCodec).Read(in);
			}

			static constexpr size_t GetWriteSize()
			{
				return Length * ElementCodec::GetWriteSize();
			}

			template <typename U>
			constexpr size_t GetWriteSize(const U &obj) const
			{
				return detail::ArrayCodecImpl<ElementCodec, Length, U>(&mElementCodec).GetWriteSize(obj);
			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const
			{
				return detail::ArrayCodecImpl<ElementCodec, Length, U>(&mElementCodec).Write(obj, out);
			}
	};
}
}
}
}

#endif
