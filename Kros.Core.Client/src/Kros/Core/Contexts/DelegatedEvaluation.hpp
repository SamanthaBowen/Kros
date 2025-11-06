#ifndef Kros_Core_Contexts_DelegatedEvaluation_hpp
#define Kros_Core_Contexts_DelegatedEvaluation_hpp

#include "Context.hpp"

namespace Kros::Core
{
	class DelegatedEvaluation :
		public Context
	{
		public:
			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Expression GetExpression() const;
		private:
			Expression mExpression;

			DelegatedEvaluation(OpaqueAccess access);
	};
};

#endif
