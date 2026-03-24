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

#ifndef Kros_Core_Contexts_Context_hpp
#define Kros_Core_Contexts_Context_hpp

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	class AppInstance;
	class Domain;
	class Object;

	namespace detail
	{
		template <typename T> class OpaqueClassAdaptorImpl;
		template <typename T> class Derived;
	}

	class Context :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<Context>;
		friend detail::Derived<Context>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Context> GetCurrent();

			// TODO: std::shared_ptr<Context> GetParent();
			std::shared_ptr<AppInstance> GetAppInstance();
			std::shared_ptr<Domain> GetDomain();
		private:
			std::shared_ptr<AppInstance> mAppInstance;
			std::shared_ptr<Domain> mDomain;

			Context(OpaqueAccess access);
	};

	namespace ThisContext
	{
		Object Evaluate(const Expression& expression);
	}
};

#include <Kros/Core/Symbolic/Object.hpp>
#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"

#endif
