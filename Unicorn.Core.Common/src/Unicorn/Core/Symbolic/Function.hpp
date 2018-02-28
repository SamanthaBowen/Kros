#ifndef Unicorn_Core_Symbolic_Function_hpp
#define Unicorn_Core_Symbolic_Function_hpp

#include <memory>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		class SymbolicObject;

		namespace detail
		{
			class FunctionImpl;
			class LocalFunctionImpl;
			class RemoteFunctionImpl;

			template <typename>
			struct ValueTryGetter;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder>
			class UniqueCodec;
		}

		class Function
		{
			friend class Core::Context;
			friend class Symbolic::SymbolicObject;
			friend class detail::FunctionImpl;
			friend class detail::LocalFunctionImpl;
			friend class detail::RemoteFunctionImpl;

			template <typename>
			friend struct detail::ValueTryGetter;

			template <boost::endian::order EncodedOrder>
			friend class Codecs::UniqueCodec;

			public:
				Function() = default;
				Function(const Function &obj) = default;
				Function(Function &&obj) = default;

				explicit Function(std::function<SymbolicObject(SymbolicObject &&)> function);

				/* TODO:
				template <typename Tuple, typename... Args, std::size_t... I>
				auto unsymbolize_tuple(Tuple&& tuple, std::index_sequence<I...> = std::make_index_sequence<sizeof...(Args)>)
				{
					return std::tuple(std::get<I>(tuple).Get<Args>()...);
				}

				template <typename Result, typename... Args>
				Function export_tuple_function(Result (*f)(Args...))
				{
					auto g = [f](auto tuple)
					{
						return SymbolicObject(std::apply(f, unsymbolize_tuple(tuple)));
					};
					return Function(std::make_shared_please<LocalFunctionImpl>(g));
				}
				*/

				// Implicit Conversions
				// TODO: template <typename R, typename Arg> Function(std::function<R(Arg)> function);
				// TODO: template <typename R, typename... Args> Function(R (&func)(Args...));
				// TODO: template <typename T, typename R, typename... Args> Function(R (&T::func)(Args...));

				bool operator==(const Function &rhs) const;
				bool operator!=(const Function &rhs) const;
				bool operator<(const Function &rhs) const;
				bool operator>(const Function &rhs) const;
				bool operator<=(const Function &rhs) const;
				bool operator>=(const Function &rhs) const;

				Function &operator =(const Function &rhs) = default;
				Function &operator =(Function &&rhs) = default;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;

				RemoteReference GetRemoteReference() const;

				SymbolicObject operator()(SymbolicObject &&argument) const;
			private:
				std::shared_ptr<detail::FunctionImpl> mImpl;

				Function(const std::shared_ptr<detail::FunctionImpl> &impl);
				Function(std::shared_ptr<detail::FunctionImpl> &&impl);
		};

		inline Function::Function(const std::shared_ptr<detail::FunctionImpl> &impl) :
			mImpl(impl)
		{
		}

		inline Function::Function(std::shared_ptr<detail::FunctionImpl> &&impl) :
			mImpl(std::move(impl))
		{
		}

		inline bool Function::operator==(const Function &rhs) const
		{
			return mImpl == rhs.mImpl;
		}

		inline bool Function::operator!=(const Function &rhs) const
		{
			return mImpl != rhs.mImpl;
		}

		inline bool Function::operator<(const Function &rhs) const
		{
			return mImpl < rhs.mImpl;
		}

		inline bool Function::operator>(const Function &rhs) const
		{
			return mImpl > rhs.mImpl;
		}

		inline bool Function::operator<=(const Function &rhs) const
		{
			return mImpl <= rhs.mImpl;
		}

		inline bool Function::operator>=(const Function &rhs) const
		{
			return mImpl >= rhs.mImpl;
		}

		inline size_t Function::hash_code() const
		{
			return Utils::combined_hash(mImpl);
		}
	}
}
}

#include "detail/SymbolicObject.hpp"

namespace std
{
	template <>
	struct hash<Unicorn::Core::Symbolic::Function>
	{
		size_t operator()(const Unicorn::Core::Symbolic::Function &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
