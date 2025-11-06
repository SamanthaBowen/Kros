#ifndef Kros_Core_Contexts_DelegatedEvaluation_hpp
#define Kros_Core_Contexts_DelegatedEvaluation_hpp

#include <future>

#include "Context.hpp"

namespace Kros::Core
{
	class Runtime;

	class DelegatedEvaluation :
		public Context
	{
		public:
			using direct_bases = std::tuple<Context>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			DelegatedEvaluation(Expression expression);

			virtual std::shared_ptr<Runtime> GetRuntime() override final;
			virtual std::shared_ptr<AppInstance> GetAppInstance() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;
			virtual std::shared_ptr<Task> GetTask() override final;

			Expression GetExpression() const;
			std::shared_future<Object> GetResult() const;
			void SetResult(Object result);
			void SetException(/* TODO: Exception */);
		private:
			Expression mExpression;
			bool mFinished;
			std::promise<Object> mResultPromise;
			std::shared_future<Object> mResultFuture;

			virtual Context* GetContinuation() override final;
	};

	inline Expression DelegatedEvaluation::GetExpression() const
	{
		return mExpression;
	}
};

#include "Kros/Core/Runtimes/Runtime.hpp"

#endif
