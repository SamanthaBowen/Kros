#ifndef Unicorn_Core_Symbolic_Codecs_ListCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ListCodec_hpp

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
		template <typename ElementCodec, typename LengthCodec, typename U>
		class ListCodecImpl
		{
		};

		template <typename ElementCodec, typename LengthCodec, typename Ue>
		class ListCodecImpl<ElementCodec, LengthCodec, std::vector<Ue>>
		{
			private:
				const ElementCodec *mElementCodec;
				const LengthCodec *mLengthCodec;
			public:
				constexpr ListCodecImpl(const ElementCodec *elementCodec, const LengthCodec *lengthCodec) :
					mElementCodec(elementCodec),
					mLengthCodec(lengthCodec)
				{
				};

				template <typename In>
				std::vector<Ue> Read(In &in) const
				{
					std::vector<Ue> obj;
					size_t size = mLengthCodec->template Read<size_t>(in);
					obj.reserve(size);

					for (size_t i = 0; i < size; ++i)
						obj.push_back(mElementCodec->template Read<Ue>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const std::vector<Ue> &obj) const
				{
					size_t size = obj.size();
					size_t writeSize = mLengthCodec->GetWriteSize(size);

					for (size_t i = 0; i < size; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::vector<Ue> &obj, Out &out) const
				{
					size_t size = obj.size();

					mLengthCodec->Write(size, out);

					for (size_t i = 0; i < size; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};
	}

	template <typename ElementCodec, typename LengthCodec>
	class ListCodec
	{
		private:
			ElementCodec mElementCodec;
			LengthCodec mLengthCodec;
		public:
			constexpr ListCodec(ElementCodec &&elementCodec = ElementCodec(), LengthCodec &&lengthCodec = LengthCodec()) :
				mElementCodec(std::move(elementCodec)),
				mLengthCodec(std::move(lengthCodec))
			{
			};

			template <typename U, typename In>
			U Read(In &in) const
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Read(in);
			}

			template <typename U>
			size_t GetWriteSize(const U &obj) const
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).GetWriteSize(obj);
			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Write(obj, out);
			}
	};
}
}
}
}

#endif
