#ifndef Kros_Core_Symbolic_detail_LocalProcedureImpl_hpp
#define Kros_Core_Symbolic_detail_LocalProcedureImpl_hpp

#include "ProcedureImpl.hpp"
#include "Kros/Core/detail/RemoteObjectManager.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
{
	class Procedure;

	namespace detail
	{
		class LocalProcedureImpl :
			public ProcedureImpl
		{
			friend class Symbolic::Procedure;

			public:
				template <typename Return>
				LocalProcedureImpl(Return (&procedure)());

				template <typename F>
				LocalProcedureImpl(F &&procedure);

				virtual SymbolicObject operator()() override;
			private:
				std::function<SymbolicObject()> mProcedure;
		};

		template <typename Return>
		LocalProcedureImpl::LocalProcedureImpl(Return (&procedure)()) :
			ProcedureImpl
			(
				Core::detail::RemoteObjectManager::GetInstance().Allocate
				(
					Core::detail::RemoteObjectManager::GetInstance().GetPseudoClass
					(
						Core::detail::RemoteObjectManager::PseudoClass::ProcedureImpl
					)
				)
			),
			mProcedure([procedure]() { return procedure(); })
		{
		}

		template <typename F>
		LocalProcedureImpl::LocalProcedureImpl(F &&procedure) :
			ProcedureImpl
			(
				Core::detail::RemoteObjectManager::GetInstance().Allocate
				(
					Core::detail::RemoteObjectManager::GetInstance().GetPseudoClass
					(
						Core::detail::RemoteObjectManager::PseudoClass::ProcedureImpl
					)
				)
			),
			mProcedure(std::forward<F>(procedure))
		{
		}
	}
}
}
}

#endif
