#ifndef Unicorn_Core_Symbolic_Codecs_RuntimeLengthArrayCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RuntimeLengthArrayCodec_hpp

#include <array>
#include <utility>
#include <vector>

#include <boost/any.hpp>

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
			private:
				const ElementCodec *mElementCodec;
				size_t mLength;
			public:
				constexpr RuntimeLengthArrayCodecImpl(const ElementCodec *elementCodec, size_t length) :
					mElementCodec(elementCodec),
					mLength(length)
				{
				};

				template <typename In>
				U Read(In &in) const
				{
					U obj;
					obj.reserve(mLength);

					for (size_t i = 0; i < mLength; ++i)
						obj.push_back(mElementCodec->template Read<U::element_type>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const U &obj) const
				{
					size_t writeSize = 0;
					for (size_t i = 0; i < mLength; ++i)
						writeSize += mElementCodec->GetWriteSize(obj.at(i));

					return writeSize;
				}

				template <typename Out>
				void Write(const U &obj, Out &out) const
				{
					for (size_t i = 0; i < mLength; ++i)
						mElementCodec->Write(obj.at(i), out);
				}
		};

		template <typename ElementCodec, typename Ue, size_t Ul, typename IndexSequence = std::make_index_sequence<Ul>>
		class RuntimeLengthArrayCodecImplArrayImpl
		{
		};

		template <typename ElementCodec, typename Ue, size_t Ul, size_t... Is>
		class RuntimeLengthArrayCodecImplArrayImpl<ElementCodec, Ue, Ul, std::index_sequence<Is...>>
		{
			private:
				template <size_t I, typename T>
				T &&Forward(T &&obj)
				{
					return std::forward<T>(obj);
				}

				const ElementCodec *mElementCodec;
			public:
				constexpr RuntimeLengthArrayCodecImplArrayImpl(const ElementCodec *elementCodec, size_t length) :
					mElementCodec(elementCodec)
				{
					if (Ul < length)
						throw std::logic_error("Array type is too small.");
				};

				template <typename In>
				std::array<Ue, Ul> Read(In &in) const
				{
					return { Forward<Is>(mElementCodec->template Read<Ue>(in))... };
				}

				constexpr size_t GetWriteSize(const std::array<Ue, Ul> &obj) const
				{
					// TODO: Use +... fold expression.

					size_t writeSize = 0;
					for (size_t i = 0; i < Ul; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::array<Ue, Ul> &obj, Out &out) const
				{
					// TODO: Use ,... fold expression.

					for (size_t i = 0; i < Ul; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};

		template <typename ElementCodec, typename Ue, size_t Ul>
		class RuntimeLengthArrayCodecImpl<ElementCodec, std::array<Ue, Ul>> :
			public RuntimeLengthArrayCodecImplArrayImpl<ElementCodec, Ue, Ul, std::make_index_sequence<Ul>>
		{
			public:
				constexpr RuntimeLengthArrayCodecImpl(const ElementCodec *elementCodec, size_t length) :
					RuntimeLengthArrayCodecImplArrayImpl<ElementCodec, Ue, Ul, std::make_index_sequence<Ul>>(elementCodec, length)
				{
				}
		};

		template <typename ElementCodec, typename Ue>
		class RuntimeLengthArrayCodecImpl<ElementCodec, std::vector<Ue>>
		{
			private:
				const ElementCodec *mElementCodec;
				size_t mLength;
			public:
				constexpr RuntimeLengthArrayCodecImpl(const ElementCodec *elementCodec, size_t length) :
					mElementCodec(elementCodec),
					mLength(length)
				{
				};

				template <typename In>
				std::vector<Ue> Read(In &in) const
				{
					std::vector<Ue> obj;
					obj.reserve(mLength);

					for (size_t i = 0; i < mLength; ++i)
						obj.push_back(mElementCodec->template Read<Ue>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const std::vector<Ue> &obj) const
				{
					size_t writeSize = 0;
					for (size_t i = 0; i < mLength; ++i)
						writeSize += mElementCodec->GetWriteSize(obj.at(i));

					return writeSize;
				}

				template <typename Out>
				void Write(const std::vector<Ue> &obj, Out &out) const
				{
					for (size_t i = 0; i < mLength; ++i)
						mElementCodec->Write(obj.at(i), out);
				}
		};

		template <typename ElementCodec>
		class RuntimeLengthArrayCodecImpl<ElementCodec, boost::any> :
			public RuntimeLengthArrayCodecImpl<ElementCodec, std::vector<boost::any>>
		{
			public:
				constexpr RuntimeLengthArrayCodecImpl(const ElementCodec *elementCodec, size_t length) :
					RuntimeLengthArrayCodecImpl<ElementCodec, std::vector<boost::any>>(elementCodec, length)
				{
				};
		};
	}

	template <typename ElementCodec>
	class RuntimeLengthArrayCodec
	{
		private:
			ElementCodec mElementCodec;
			size_t mLength;
		public:
			explicit RuntimeLengthArrayCodec(const ElementCodec &elementCodec, size_t length) :
				mElementCodec(elementCodec),
				mLength(length)
			{
			};

			explicit RuntimeLengthArrayCodec(ElementCodec &&elementCodec, size_t length) :
				mElementCodec(std::move(elementCodec)),
				mLength(length)
			{
			};

			template <typename U, typename In>
			auto Read(In &in) const ->
				decltype(detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).Read(in))
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).Read(in);
			}

			constexpr size_t GetWriteSize() const
			{
				return mLength * ElementCodec::GetWriteSize();
			}

			template <typename U>
			constexpr auto GetWriteSize(const U &obj) const ->
				decltype(detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).GetWriteSize(obj), size_t())
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).GetWriteSize(obj);
			}

			template <typename U, typename Out>
			auto Write(const U &obj, Out &out) const ->
				decltype(detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).Write(obj, out), void())
			{
				return detail::RuntimeLengthArrayCodecImpl<ElementCodec, U>(&mElementCodec, mLength).Write(obj, out);
			}
	};
}
}
}
}

#endif
