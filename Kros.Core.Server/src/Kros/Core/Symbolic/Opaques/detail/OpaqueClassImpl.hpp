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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassImpl_hpp

#include <memory>
#include <unordered_set>
#include <variant>

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Nullable.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassCreation.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp"

namespace Kros::Core
{
	class OpaqueClass;
	struct OpaqueClassCreation;
	struct OpaqueClassInfo;
	struct OpaqueClassInit;

	template <typename T>
	class OpaqueClassPrivate;
}

namespace Kros::Core::detail
{
	class OpaqueProcFuncImpl;
	class OpaqueConstructorFuncImpl;
	class OpaqueStubImpl;
	class OpaqueClassPrivateImpl;

	class OpaqueClassImpl :
		public Opaque
	{
		friend OpaqueClass;
		friend OpaqueProcFuncImpl;
		friend OpaqueConstructorFuncImpl;
		friend OpaqueStubImpl;
		friend OpaqueClassPrivateImpl;

		public:
			OpaqueClassImpl(OpaqueClassCreation creation, DeferredOpaqueInitialization_t);

			const OpaqueClassInfo& GetInfo() const;
			const OpaqueClassInit& GetInit() const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const OpaqueClassImpl* type) const;
		private:
			struct BootstrappedClasses
			{
				class OpaqueClass OpaqueClass;
				class OpaqueClass OpaqueProcFunc;
				class OpaqueClass OpaqueConstructorFunc;
				class OpaqueClass OpaqueClassPrivate;
			};

			static OpaqueClassInit InitializeClass();
			static BootstrappedClasses GenerateBootstrappedClasses();
			static const BootstrappedClasses& GetBootstrappedClasses();

			std::weak_ptr<OpaqueClassPrivateImpl> mPrivate;
			OpaqueClassInfo mInfo;
			std::variant<OpaqueClassInit, Function> mInitOrClassInitializer;
			std::optional<std::vector<OpaqueClass>> mInitializationOrder;

			std::function<std::shared_ptr<Opaque> (Object argument)> mFactory;

			OpaqueClassImpl(Opaque::uninitialized_class_t class_, OpaqueClassCreation creation);

			void Initialize();
			OpaqueClassPrivate<void> CreatePrivate();
			const std::vector<OpaqueClass>& GetInitializationOrder();
			const Function& GetInitializer() const;
			const Function& GetDestructor() const;
			const Nullable<Function>& GetStandardConstructorFunction() const;

			void Validate();
	};

	inline const OpaqueClassInfo& OpaqueClassImpl::GetInfo() const
	{
		return mInfo;
	}

	inline const OpaqueClassInit& OpaqueClassImpl::GetInit() const
	{
		return std::get<OpaqueClassInit>(mInitOrClassInitializer);
	}

	inline const Function& OpaqueClassImpl::GetInitializer() const
	{
		return GetInit().Initializer;
	}

	inline const Function& OpaqueClassImpl::GetDestructor() const
	{
		return GetInit().Destructor;
	}

	inline const Nullable<Function>& OpaqueClassImpl::GetStandardConstructorFunction() const
	{
		return GetInit().StandardConstructorFunction;
	}
}

#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp"

#endif
