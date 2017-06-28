#ifndef Unicorn_Core_Symbolic_Blobs_TupleBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_TupleBlob_hpp

#include <array>
#include <tuple>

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
		template <typename T, typename... ElementBlobs>
		struct TupleReader;

		template <>
		struct TupleReader<std::tuple<>>
		{
			inline std::tuple<> operator()(char *&data)
			{
				return std::tuple<>();
			}
		};

		template <typename... ElementBlobs, typename... Elements>
		struct TupleReader<std::tuple<Elements...>, ElementBlobs...>
		{
			inline std::tuple<Elements...> operator()(char *&data)
			{
				return std::tuple<Elements...>{ElementBlobs().template Read<Elements>(data)...};
			}
		};
	}

	template <typename... ElementBlobs>
	class TupleBlob;

	template <>
	class TupleBlob<>
	{
		template <typename... Us>
		friend class TupleBlob;

		public:
			template <typename U>
			U Read(char *&data)
			{
				return detail::TupleReader<U>()(data);
			}

			constexpr size_t GetWriteSize(std::tuple<> tuple)
			{
				return 0;
			}

			template <typename Out>
			void Write(std::tuple<> obj, Out &out)
			{
			}
		private:
			template <size_t I, typename Tuple>
			constexpr size_t GetWriteSizeI(const Tuple &tuple)
			{
				return 0;
			}

			template <size_t I, typename Tuple, typename Out>
			inline void WriteI(const Tuple &tuple, Out &out)
			{
			}
	};

	template <typename ElementBlobFirst, typename... ElementBlobsRemaining>
	class TupleBlob<ElementBlobFirst, ElementBlobsRemaining...>
	{
		template <typename... Us>
		friend class TupleBlob;

		public:
			template <typename U>
			U Read(char *&data)
			{
				return detail::TupleReader<U, ElementBlobFirst, ElementBlobsRemaining...>()(data);
			}

			template <typename First, typename... Remaining>
			constexpr size_t GetWriteSize(const std::tuple<First, Remaining...> &tuple)
			{
				return GetWriteSizeI<0, std::tuple<First, Remaining...>>(tuple);
			}

			template <typename Out, typename First, typename... Remaining>
			void Write(const std::tuple<First, Remaining...> &obj, Out &out)
			{
				WriteI<0>(obj, out);
			}
		private:
			template <size_t I, typename Tuple>
			constexpr size_t GetWriteSizeI(const Tuple &tuple)
			{
				return
					ElementBlobFirst().GetWriteSize(std::get<I>(tuple)) +
					TupleBlob<ElementBlobsRemaining...>().template GetWriteSizeI<I + 1, Tuple>(tuple);
			}

			template <size_t I, typename Tuple, typename Out>
			inline void WriteI(const Tuple &tuple, Out &out)
			{
				ElementBlobFirst().Write(std::get<I>(tuple), out);
				TupleBlob<ElementBlobsRemaining...>().template WriteI<I + 1>(tuple, out);
			}
	};
}
}
}
}

#endif
