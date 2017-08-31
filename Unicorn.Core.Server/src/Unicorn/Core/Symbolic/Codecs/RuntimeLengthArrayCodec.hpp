#ifndef Unicorn_Core_Symbolic_Codecs_RuntimeLengthArrayCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RuntimeLengthArrayCodec_hpp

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
		template <typename ElementCodec, typename U>
		class RuntimeLengthArrayCodecImpl
		{
		};

		template <typename ElementCodec, typename Ue, typename Ul, typedef IndexSequence = std::make_index_sequence<Ul>>
		class RuntimeLengthArrayCodecImplArrayImpl
		{
		};

		template <typename ElementCodec, typename Ue, typename Ul, size_t... Is>
		class RuntimeLengthArrayCodecImplArrayImpl<ElementCodec, Ue, Ul, std::index_sequence<Is>>
		{
			private:
				template <size_t I, typename T>
				T &&Forward(T &&obj)
				{
					return std::forward<T>(obj);
				}

				const ElementCodec *mElementCodec;
				size_t mLength;
			public:
				constexpr RuntimeLengthArrayCodecImplArrayImpl(const ElementCodec *elementCodec, size_t length) :
					mElementCodec(elementCodec),
					mLength(length)
				{
					// TODO: Check Lengths and Throw Exception?
				};

				template <typename In>
				std::array<Ue, Length> Read(In &in) const
				{
					return { Forward<Is>(*mElementCodec->Read<Ue>(in))... };
				}

				constexpr size_t GetWriteSize(const std::array<Ue, Length> &obj) const
				{
					// TODO: Use +... fold expression.

					size_t writeSize = 0;
					for (size_t i = 0; i < Length; ++i)
						writeSize += mElementCodecs->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::array<Ue, Length> &obj, Out &out) const
				{
					// TODO: Use ,... fold expression.

					for (size_t i = 0; i < Length; ++i)
						mElementCodecs->Write(obj[i], out);
				}
		};

		template <typename ElementCodec, typename Ue, size_t Ul>
		class RuntimeLengthArrayCodecImpl<ElementCodec, std::array<Ue, Ul>> :
			public RuntimeLengthArrayCodecImplArrayImpl<ElementCodec, Ue, Ul, std::make_index_sequence<Ul>>
		{
			public:
				constexpr RuntimeLengthArrayCodecImpl(const std::vector<ElementCodec> *elementCodecs) :
					RuntimeLengthArrayCodecImplArrayImpl(elementCodecs)
				{
				}
		};

		template <typename ElementCodec, typename Ue>
		class RuntimeLengthArrayCodecImpl<ElementCodec, std::vector<Ue>>
		{
			private:
				const std::vector<ElementCodec> *mElementCodecs;
			public:
				template <typename Codecs>
				constexpr RuntimeLengthArrayCodecImpl(const std::vector<ElementCodec> *elementCodecs) :
					mElementCodecs(elementCodecs)
				{
				};

				template <typename In>
				std::vector<Ue> Read(In &in) const
				{
					std::vector<Ue> obj;
					obj.reserve(mElementCodecs->size());

					for (auto &&codec : *mElementCodec)
						obj.push_back(codec.Read<Ue>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const std::vector<Ue> &obj) const
				{
					size_t writeSize = 0;
					for (size_t i = 0; i < mElementCodecs->size(); ++i)
						writeSize += (*mElementCodecs)[i].GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::vector<Ue> &obj, Out &out) const
				{
					for (size_t i = 0; i < mElementCodecs->size(); ++i)
						(*mElementCodecs)[i].Write(obj[i], out);
				}
		};
	}

	template <typename ElementCodec>
	class RuntimeLengthArrayCodec
	{
		private:
			ElementCodec mElementCodec;
			size_t mLength;
		public:
			RuntimeLengthArrayCodec(ElementCodec &&elementCodec, size_t length) :
				mElementCodec(std::move(elementCodecs)),
				mLength(length)
			{
			};

			template <typename U, typename In>
			U Read(In &in) const
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLegnth).Read(in);
			}

			static constexpr size_t GetWriteSize() const
			{
				return mLength * ElementCodec::GetWriteSize();
			}

			template <typename U>
			constexpr size_t GetWriteSize(const U &obj) const
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLegnth).GetWriteSize(obj);
			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLegnth).Write(obj, out);
			}
	};
}
}
}
}

#endif
