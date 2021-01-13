#ifndef Unicorn_Core_ContextScope_hpp
#define Unicorn_Core_ContextScope_hpp

#include "Context.hpp"

namespace Unicorn
{
namespace Core
{
	class ContextScope
	{
		public:
			explicit ContextScope(std::shared_ptr<Context> &&context);
			~ContextScope();
	};

	inline ContextScope::ContextScope(std::shared_ptr<Context> &&context)
	{
		CurrentContext::Enter(std::move(context));
	}

	inline ContextScope::~ContextScope()
	{
		CurrentContext::Exit();
	}
}
}

#endif
