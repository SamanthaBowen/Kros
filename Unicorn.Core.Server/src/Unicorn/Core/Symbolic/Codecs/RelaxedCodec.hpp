#ifndef Unicorn_Core_Symbolic_Codecs_RelaxedCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RelaxedCodec_hpp

#include <typeinfo>
#include <boost/core/demangle.hpp>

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
		template <typename...>
		using void_t = void;
	}

	template <typename TCodec>
	class RelaxedCodec
	{
		private:
			template <typename U, typename Enable = void>
			struct Impl
			{
				constexpr Impl(const TCodec *codec)
				{
				}

				template <typename In>
				U Read(In &data)
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the codec " +
							boost::core::demangle(typeid(TCodec).name()) + "."
						);
				}

				size_t GetWriteSize(const U &val) const
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the codec " +
							boost::core::demangle(typeid(TCodec).name()) + "."
						);
				}

				template <typename Out>
				void Write(const U &obj, Out &out)
				{
					throw
						std::runtime_error
						(
							boost::core::demangle(typeid(U).name()) +
							" is incompatible with the codec " +
							boost::core::demangle(typeid(TCodec).name()) + "."
						);
				}
			};

			template <typename U>
			struct Impl
			<
				U,
				detail::void_t
				<
					decltype( std::declval<TCodec>().template Read<U>(std::declval<char *&>()) ),
					decltype( std::declval<TCodec>().GetWriteSize(std::declval<U>()) ),
					decltype( std::declval<TCodec>().Write(std::declval<U>(), std::declval<std::vector<char>&>()) )
				>
			>
			{
				const TCodec *Codec;

				constexpr Impl(const TCodec *codec) :
					Codec(codec)
				{
				}

				template <typename In>
				U Read(In &in)
				{
					return Codec->template Read<U>(in);
				}

				constexpr size_t GetWriteSize(const U &val) const
				{
					return Codec->GetWriteSize(val);
				}

				template <typename Out>
				void Write(const U &obj, Out &out)
				{
					Codec->Write(obj, out);
				}
			};

			TCodec mCodec;
		public:
			RelaxedCodec(TCodec &&codec = TCodec()) :
				mCodec(std::move(codec))
			{
			}

			template <typename U, typename In>
			U Read(In &data) const
			{
				return Impl<U>(&mCodec).Read(data);
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &val) const
			{
				return Impl<Object>(&mCodec).GetWriteSize(val);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out) const
			{
				Impl<Object>(&mCodec).Write(obj, out);
			}
	};
}
}
}
}

#endif
