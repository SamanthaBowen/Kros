#ifndef Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp
#define Unicorn_Core_Symbolic_detail_LocalFunctionImpl_hpp

#include "FunctionImpl.hpp"
#include "Unicorn/Core/detail/RemoteObjectManager.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class Function;

	namespace detail
	{
		class LocalFunctionImpl :
			public FunctionImpl
		{
			friend class Symbolic::Function;

			public:
				template <typename Return, typename Arg>
				LocalFunctionImpl(Return (&function)(Arg));

				template <typename F>
				LocalFunctionImpl(F &&function);

				virtual SymbolicObject operator()(SymbolicObject &&argument) override;
			private:
				std::function<SymbolicObject(SymbolicObject&&)> mFunction;
		};

		template <typename Return, typename Arg>
		LocalFunctionImpl::LocalFunctionImpl(Return (&function)(Arg)) :
			FunctionImpl
			(
				Core::detail::RemoteObjectManager::GetInstance().Allocate
				(
					Core::detail::RemoteObjectManager::GetInstance().GetPseudoClass
					(
						Core::detail::RemoteObjectManager::PseudoClass::FunctionImpl
					)
				)
			),
			mFunction([function](SymbolicObject &&arg) { return function(arg.Get<Arg>()); })
		{
		}

		template <typename F>
		LocalFunctionImpl::LocalFunctionImpl(F &&function) :
			FunctionImpl
			(
				Core::detail::RemoteObjectManager::GetInstance().Allocate
				(
					Core::detail::RemoteObjectManager::GetInstance().GetPseudoClass
					(
						Core::detail::RemoteObjectManager::PseudoClass::FunctionImpl
					)
				)
			),
			mFunction(std::forward<F>(function))
		{
		}
	}
}
}
}

#endif
