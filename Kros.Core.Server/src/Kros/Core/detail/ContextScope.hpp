/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
