#ifndef Unicorn_Core_Symbolic_Function_hpp
#define Unicorn_Core_Symbolic_Function_hpp

#include <memory>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
		class Function;
	}

	namespace CurrentContext
	{
		Symbolic::Function GetFunction(uint64_t index);
		uint64_t GetFunctionIndex(const Symbolic::Function &function);
	}

	namespace Symbolic
	{
		namespace detail
		{
			class FunctionImpl;
		}

		class Function
		{
			friend class Core::Context;
			friend Function CurrentContext::GetFunction(uint64_t index);
			friend uint64_t CurrentContext::GetFunctionIndex(const Function &function);

			public:
				// Implicit Conversions
				// TODO: template <typename R, typename... Args> Function(R (&func)(Args...));
				// TODO: template <typename T, typename R, typename... Args> Function(R (&T::func)(Args...));

				bool operator==(const Function &rhs) const;
				bool operator!=(const Function &rhs) const;
				bool operator<(const Function &rhs) const;
				bool operator>(const Function &rhs) const;
				bool operator<=(const Function &rhs) const;
				bool operator>=(const Function &rhs) const;

				size_t hash_code() const;
				Utils::Text::utf8 to_string() const;
			private:
				std::shared_ptr<detail::FunctionImpl> mImpl;

				Function(std::shared_ptr<detail::FunctionImpl> &&impl);
		};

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
