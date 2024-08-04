#ifndef Kros_Core_detail_ContextScope_hpp
#define Kros_Core_detail_ContextScope_hpp

#include <memory>

#include "Kros/Core/Contexts/Context.hpp"

namespace Kros::Core::detail
{
	class ContextScope
	{
		public:
			ContextScope(const ContextScope&) = delete;
			ContextScope(ContextScope&&) = delete;

			ContextScope(std::shared_ptr<Context> context);
			~ContextScope();
		private:
			std::shared_ptr<Context> mOuterContext;
	};

	inline ContextScope::ContextScope(std::shared_ptr<Context> context) :
		mOuterContext(Context::GetCurrent())
	{
		Context::SetCurrent(move(context));
	}

	inline ContextScope::~ContextScope()
	{
		Context::SetCurrent(move(mOuterContext));
	}
};

#endif
