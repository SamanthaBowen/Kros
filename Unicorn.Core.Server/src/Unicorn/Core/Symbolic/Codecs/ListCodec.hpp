#ifndef Unicorn_Core_Symbolic_Codecs_ListCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ListCodec_hpp

#include <array>
#include <utility>
#include <vector>

#include <boost/any.hpp>

#include <Unicorn/Utils/collection.hpp>

#include "PrimitiveCodec.hpp"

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
				U Read(In &in) const
				{
					// TODO: SFINAE for Reserve and PushBack/Insert

					U obj;
					size_t size = mLengthCodec->template Read<size_t>(in);
					Utils::reserve(obj, size);

					for (size_t i = 0; i < size; ++i)
						Utils::push_back_or_insert(obj, mElementCodec->template Read<typename U::value_type>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const U &obj) const
				{
					size_t size = obj.size();
					size_t writeSize = mLengthCodec->GetWriteSize(size);

					for (auto &&item : obj)
						writeSize += mElementCodec->GetWriteSize(item);

					return writeSize;
				}

				template <typename Out>
				void Write(const U &obj, Out &out) const
				{
					size_t size = obj.size();

					mLengthCodec->Write(size, out);

					for (auto &&item : obj)
						mElementCodec->Write(item, out);
				}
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

		template <typename ElementCodec, typename LengthCodec, typename Ue>
		class ListCodecImpl<ElementCodec, LengthCodec, std::set<Ue>>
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
				std::set<Ue> Read(In &in) const
				{
					std::set<Ue> obj;
					size_t size = mLengthCodec->template Read<size_t>(in);

					for (size_t i = 0; i < size; ++i)
						obj.insert(mElementCodec->template Read<Ue>(in));

					return obj;
				}

				constexpr size_t GetWriteSize(const std::set<Ue> &obj) const
				{
					size_t size = obj.size();
					size_t writeSize = mLengthCodec->GetWriteSize(size);

					for (size_t i = 0; i < size; ++i)
						writeSize += mElementCodec->GetWriteSize(obj[i]);

					return writeSize;
				}

				template <typename Out>
				void Write(const std::set<Ue> &obj, Out &out) const
				{
					size_t size = obj.size();

					mLengthCodec->Write(size, out);

					for (size_t i = 0; i < size; ++i)
						mElementCodec->Write(obj[i], out);
				}
		};

		template <typename ElementCodec, typename LengthCodec>
		class ListCodecImpl<ElementCodec, LengthCodec, boost::any> :
			public ListCodecImpl<ElementCodec, LengthCodec, std::vector<boost::any>>
		{
			public:
				constexpr ListCodecImpl(const ElementCodec *elementCodec, const LengthCodec *lengthCodec) :
					ListCodecImpl<ElementCodec, LengthCodec, std::vector<boost::any>>(elementCodec, lengthCodec)
				{
				};
		};
	}

	template <typename ElementCodec, typename LengthCodec = PrimitiveCodec<size_t>>
	class ListCodec
	{
		private:
			ElementCodec mElementCodec;
			LengthCodec mLengthCodec;
		public:
			constexpr explicit ListCodec(const ElementCodec &elementCodec, LengthCodec &&lengthCodec = LengthCodec()) :
				mElementCodec(elementCodec),
				mLengthCodec(std::move(lengthCodec))
			{
			};

			constexpr explicit ListCodec(ElementCodec &&elementCodec = ElementCodec(), LengthCodec &&lengthCodec = LengthCodec()) :
				mElementCodec(std::move(elementCodec)),
				mLengthCodec(std::move(lengthCodec))
			{
			};

			template <typename U, typename In>
			auto Read(In &in) const ->
				decltype(detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Read(in))
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Read(in);
			}

			template <typename U>
			auto GetWriteSize(const U &obj) const ->
				decltype(detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).GetWriteSize(obj), size_t())
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).GetWriteSize(obj);
			}

			template <typename U, typename Out>
			auto Write(const U &obj, Out &out) const ->
				decltype(detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Write(obj, out), void())
			{
				return detail::ListCodecImpl<ElementCodec, LengthCodec, U>(&mElementCodec, &mLengthCodec).Write(obj, out);
			}
	};
}
}
}
}

#endif
