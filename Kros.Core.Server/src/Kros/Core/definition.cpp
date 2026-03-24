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

#include <Kros/Core/interface.hpp>
#include <Kros/Core/detail/symbols.hpp>

#include <Kros/Core/Symbolic/FiatConceptClass.hpp>
#include <Kros/Core/Symbolic/FiatDataClass.hpp>
#include <Kros/Core/Symbolic/Expressions/Apply.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>
#include <Kros/Core/Symbolic/Expressions/Placeholder.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"
#include "Kros/Core/Runtimes/RuntimeSetup.hpp"
#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"

using namespace std;
using namespace Kros;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::detail;

namespace
{
	SymbolDefinition DefineGlobalMemberSymbol(Symbol symbol, Object value)
	{
		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), Literal { move(value) })
			};
	}

	template <typename T>
	SymbolDefinition DefineGlobalType()
	{
		return DefineGlobalMemberSymbol(T::symbol(), T::symbolic_type());
	}

	template <typename T>
	SymbolDefinition DefineExportGlobalFiatDataClass()
	{
		return DefineGlobalMemberSymbol(SymbolicTraits<T>::GetSymbol(), FiatDataClass::Export<T>());
	}

	SymbolDefinition DefineConstantFieldSymbol(Symbol symbol, OpaqueProcFunc function)
	{
		Expression procedureExpr = Apply { (Expression)Literal { (shared_ptr<Opaque>)move(function) }, (Expression)Placeholder(0) };

		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), Invoke { procedureExpr })
			};
	}

	InterfaceDefinition GenerateDefinition()
	{
		InterfaceDefinition def { Core::interface() };

		def.AddSymbolDefinition(DefineGlobalMemberSymbol(symbols::Id::symbol(), symbols::Id::value()));
		def.AddSymbolDefinition(DefineGlobalMemberSymbol(symbols::ReleaseStage::symbol(), symbols::ReleaseStage::value()));

		def.AddSymbolDefinition(DefineGlobalType<Context>());
		def.AddSymbolDefinition(DefineGlobalType<Domain>());
		def.AddSymbolDefinition(DefineGlobalType<AppInstance>());
		def.AddSymbolDefinition(DefineGlobalType<Runtime>());

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Context::Domain::symbol(),
				OpaqueProcFunc(&Context::GetDomain)
			)
		);

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Context::AppInstance::symbol(),
				OpaqueProcFunc(&Context::GetAppInstance)
			)
		);

		static_assert(std::is_base_of_v<Opaque, AppInstance>);
		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::AppInstance::Domain::symbol(),
				OpaqueProcFunc(&AppInstance::GetDomain)
			)
		);

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Runtime::AppInstance::symbol(),
				OpaqueProcFunc(&Runtime::GetAppInstance)
			)
		);

		def.AddSymbolDefinition
		(
			DefineGlobalMemberSymbol
			(
				symbols::ManagedModuleReference::symbol(),
				symbols::ManagedModuleReference::value()
			)
		);

		def.AddSymbolDefinition
		(
			DefineGlobalMemberSymbol
			(
				symbols::ManagedModuleVariant::symbol(),
				symbols::ManagedModuleVariant::value()
			)
		);

		def.AddSymbolDefinition
		(
			DefineGlobalMemberSymbol
			(
				symbols::RuntimeSetup::symbol(),
				symbols::RuntimeSetup::value()
			)
		);

		def.AddSymbolDefinition
		(
			DefineGlobalMemberSymbol
			(
				symbols::Native::GnuLinux::RuntimeSetup::symbol(),
				symbols::Native::GnuLinux::RuntimeSetup::value()
			)
		);

		return def;
	}
}

InterfaceDefinition Core::definition()
{
	static const auto gDefinition = GenerateDefinition();

	return gDefinition;
}

FiatDataClass symbols::Id::value()
{
	static const auto val = FiatDataClass::Export<Core::Id>();
	return val;
}

FiatDataClass symbols::ReleaseStage::value()
{
	static const auto val = FiatDataClass::Export<Core::ReleaseStage>();
	return val;
}

FiatDataClass symbols::Version::value()
{
	static const auto val = FiatDataClass::Export<Core::Version>();
	return val;
}

FiatDataClass symbols::ManagedModuleReference::value()
{
	static const auto val = FiatDataClass::Export<Core::ManagedModuleReference>();
	return val;
}

FiatDataClass symbols::ManagedModuleVariant::value()
{
	static const auto val = FiatDataClass::Export<Core::ManagedModuleVariant>();
	return val;
}

FiatConceptClass symbols::RuntimeSetup::value()
{
	static const auto val = FiatConceptClass::Export<Core::RuntimeSetup>();
	return val;
}

FiatDataClass symbols::LowLevel::Abi::value()
{
	static const auto val = FiatDataClass::Export<Core::LowLevel::Abi>();
	return val;
}

FiatDataClass symbols::Native::GnuLinux::RuntimeSetup::value()
{
	static const auto val = FiatDataClass::Export<Core::Native::GnuLinuxRuntimeSetup>();
	return val;
}

FiatDataClass symbols::Intent::value()
{
	static const auto val = FiatDataClass::Export<Core::Intent>();
	return val;
}

FiatDataClass symbols::IntentClassInfo::value()
{
	static const auto val = FiatDataClass::Export<Core::IntentClassInfo>();
	return val;
}

FiatDataClass symbols::IntentClass::value()
{
	static const auto val = FiatDataClass::Export<Core::IntentClass>();
	return val;
}

FiatDataClass symbols::IntentType::value()
{
	static const auto val = FiatDataClass::Export<Core::IntentType>();
	return val;
}
