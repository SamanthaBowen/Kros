#ifndef Unicorn_Core_Symbolic_Blobs_RelaxedBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RelaxedBlob_hpp

#include <typeinfo>
#include <boost/core/demangle.hpp>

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
		template <typename...>
		using void_t = void;
	}

	template <typename TBlob>
	class RelaxedBlob
	{
		private:
			template <typename U, typename Enable = void>
			struct Impl
			{
				constexpr Impl(const TBlob *blob)
				{
				}

				U Read(const char *&data)
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the blob " +
							boost::core::demangle(typeid(TBlob).name()) + "."
						);
				}

				size_t GetWriteSize(const U &val) const
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the blob " +
							boost::core::demangle(typeid(TBlob).name()) + "."
						);
				}

				template <typename Out>
				void Write(const U &obj, Out &out)
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the blob " +
							boost::core::demangle(typeid(TBlob).name()) + "."
						);
				}
			};

			template <typename U>
			struct Impl
			<
				U,
				detail::void_t
				<
					decltype( std::declval<TBlob>().template Read<U>(std::declval<const char *&>()) ),
					decltype( std::declval<TBlob>().GetWriteSize(std::declval<U>()) )
				>
			>
			{
				const TBlob *Blob;

				constexpr Impl(const TBlob *blob) :
					Blob(blob)
				{
				}

				U Read(const char *&data)
				{
					return Blob->template Read<U>(data);
				}

				constexpr size_t GetWriteSize(const U &val) const
				{
					return Blob->GetWriteSize(val);
				}

				template <typename Out>
				void Write(const U &obj, Out &out)
				{
					Blob->Write(obj, out);
				}
			};

			TBlob mBlob;
		public:
			RelaxedBlob(TBlob &&blob = TBlob()) :
				mBlob(blob)
			{
			}

			template <typename U>
			U Read(const char *&data) const
			{
				return Impl<U>(&mBlob).Read(data);
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &val) const
			{
				return Impl<Object>(&mBlob).GetWriteSize(val);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out) const
			{
				Impl<Object>(&mBlob).Write(obj, out);
			}
	};
}
}
}
}

#endif
