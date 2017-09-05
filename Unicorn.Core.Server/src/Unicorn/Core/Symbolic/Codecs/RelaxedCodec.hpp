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
			template <typename U, typename In, typename Enable = void>
			struct ReadImpl
			{
				constexpr ReadImpl(const TCodec *codec)
				{
				}

				U Read(In &in)
				{
					throw
						std::runtime_error
						(
							"Codec " + boost::core::demangle(typeid(TCodec).name())
							+ " is incompatible with object type " + boost::core::demangle(typeid(U).name())
							+ " and input stream type " + boost::core::demangle(typeid(In).name())
						);
				}
			};

			template <typename U, typename In>
			struct ReadImpl
			<
				U,
				In,
				detail::void_t
				<
					decltype( std::declval<TCodec>().template Read<U>(std::declval<In &>()) )
				>
			>
			{
				const TCodec *Codec;

				constexpr ReadImpl(const TCodec *codec) :
					Codec(codec)
				{
				}

				U Read(In &in)
				{
					return Codec->template Read<U>(in);
				}
			};

			template <typename U, typename Enable = void>
			struct GetWriteSizeImpl
			{
				constexpr GetWriteSizeImpl(const TCodec *codec)
				{
				}

				size_t GetWriteSize(const U &val) const
				{
					throw
						std::runtime_error
						(
							"Codec " + boost::core::demangle(typeid(TCodec).name())
							+ " is incompatible with object type " + boost::core::demangle(typeid(U).name())
						);
				}
			};

			template <typename U>
			struct GetWriteSizeImpl
			<
				U,
				detail::void_t
				<
					decltype( std::declval<TCodec>().GetWriteSize(std::declval<U>()) )
				>
			>
			{
				const TCodec *Codec;

				constexpr GetWriteSizeImpl(const TCodec *codec) :
					Codec(codec)
				{
				}

				constexpr size_t GetWriteSize(const U &val) const
				{
					return Codec->GetWriteSize(val);
				}
			};

			template <typename U, typename Out, typename Enable = void>
			struct WriteImpl
			{
				constexpr WriteImpl(const TCodec *codec)
				{
				}

				void Write(const U &obj, Out &out)
				{
					throw
						std::runtime_error
						(
							"Codec " + boost::core::demangle(typeid(TCodec).name())
							+ " is incompatible with object type " + boost::core::demangle(typeid(U).name())
							+ " and outpiut stream type " + boost::core::demangle(typeid(Out).name())
						);
				}
			};

			template <typename U, typename Out>
			struct WriteImpl
			<
				U,
				Out,
				detail::void_t
				<
					decltype( std::declval<TCodec>().Write(std::declval<U>(), std::declval<Out &>()) )
				>
			>
			{
				const TCodec *Codec;

				constexpr WriteImpl(const TCodec *codec) :
					Codec(codec)
				{
				}

				void Write(const U &obj, Out &out)
				{
					Codec->Write(obj, out);
				}
			};

			TCodec mCodec;
		public:
			RelaxedCodec(const TCodec &codec) :
				mCodec(codec)
			{
			}

			RelaxedCodec(TCodec &&codec = TCodec()) :
				mCodec(std::move(codec))
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return ReadImpl<U, In>(&mCodec).Read(in);
			}

			template <typename Object>
			constexpr size_t GetWriteSize(const Object &val) const
			{
				return GetWriteSizeImpl<Object>(&mCodec).GetWriteSize(val);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out) const
			{
				WriteImpl<Object, Out>(&mCodec).Write(obj, out);
			}
	};

	template <typename TCodec>
	RelaxedCodec<std::decay_t<TCodec>> MakeRelaxed(TCodec &&codec)
	{
		return RelaxedCodec<std::decay_t<TCodec>>(std::forward<TCodec>(codec));
	}
}
}
}
}

#endif
