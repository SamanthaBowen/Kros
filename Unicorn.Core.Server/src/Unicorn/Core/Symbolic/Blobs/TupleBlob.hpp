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
namespace Blobs
{
	namespace detail
	{
		template <typename T, typename IndexSequence, typename... ElementBlobs>
		class TupleBlobImpl;

		template <typename... Elements, size_t... Is, typename... ElementBlobs>
		class TupleBlobImpl<std::tuple<Elements...>, std::integer_sequence<size_t, Is...>, ElementBlobs...>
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
					return arg0 + TupleBlobImpl::Add(argsR...);
				}

				static constexpr unit Do(std::initializer_list<unit> args)
				{
					return unit();
				}

				template <size_t I, typename Out>
				unit WriteI(const std::tuple<Elements...> &obj, Out &out)
				{
					std::get<I>(*mBlobs).Write(std::get<I>(obj), out);
					return unit();
				}

				std::tuple<ElementBlobs...> *mBlobs;
			public:
				inline constexpr TupleBlobImpl(std::tuple<ElementBlobs...> *blobs) :
					mBlobs(blobs)
				{
				}

				template <typename U>
				U Read(char *&data)
				{
					return std::tuple<Elements...>{std::get<Is>(*mBlobs).template Read<Elements>(data)...};
				}

				inline constexpr size_t GetWriteSize(const std::tuple<Elements...> &tuple)
				{
					return TupleBlobImpl::Add<Elements...>(std::get<Is>(*mBlobs).GetWriteSize(std::get<Is>(tuple))...);
				}

				template <typename Out>
				inline void Write(const std::tuple<Elements...> &obj, Out &out)
				{
					TupleBlobImpl::Do({WriteI<Is>(obj, out)...});
				}
		};
	}

	template <typename... ElementBlobs>
	class TupleBlob
	{
		private:
			std::tuple<ElementBlobs...> mBlobs;
		public:
			TupleBlob() = default;

			TupleBlob(ElementBlobs &&... blobs) :
				mBlobs({std::move(blobs)...})
			{
			}

			template <typename U>
			U Read(char *&data)
			{
				return
					detail::TupleBlobImpl<U, std::index_sequence_for<ElementBlobs...>, ElementBlobs...>
					(&mBlobs).template Read<U>(data);
			}

			template <typename Tuple>
			constexpr size_t GetWriteSize(const Tuple &tuple)
			{
				return
					detail::TupleBlobImpl<Tuple, std::index_sequence_for<ElementBlobs...>, ElementBlobs...>
					(&mBlobs).template GetWriteSize(tuple);
			}

			template <typename Tuple, typename Out>
			void Write(const Tuple &obj, Out &out)
			{
				return
					detail::TupleBlobImpl<Tuple, std::index_sequence_for<ElementBlobs...>, ElementBlobs...>
					(&mBlobs).template Write(obj, out);
			}
	};

	template <>
	class TupleBlob<>
	{
		template <typename... Us>
		friend class TupleBlob;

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
