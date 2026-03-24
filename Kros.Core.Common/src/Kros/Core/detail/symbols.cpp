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

#include "symbols.hpp"

#include "Kros/Core/interface.hpp"
#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	Object GetStandardGlobal(Core::Symbol symbol)
	{
		Core::Expression function = Core::Expressions::Literal { Core::definition().GetSymbolDefinition(symbol).FieldDefinition.value() };
		Core::Expression argument = Core::Expressions::Literal { Core::RootObject {} };

		return
			ThisContext::Evaluate
			(
				Core::Expressions::Apply { move(function), move(argument) }
			);
	}
}

Symbol symbols::Domain::symbol()				{ return Subsymbol { Core::interface(), "Domain" }; }
Symbol symbols::System::symbol()				{ return Subsymbol { Core::interface(), "System" }; }
Symbol symbols::Session::symbol()				{ return Subsymbol { Core::interface(), "Session" }; }

Symbol symbols::Id::symbol()								{ return Subsymbol { Core::interface(), "Id" }; }
Symbol symbols::Id::Uuid::symbol()							{ return Subsymbol { Id::symbol(), "Uuid" }; }
Symbol symbols::Id::ReverseDomainName::symbol()				{ return Subsymbol { Id::symbol(), "ReverseDomainName" }; }
Symbol symbols::ReleaseStage::symbol()						{ return Subsymbol { Core::interface(), "ReleaseStage" }; }
Symbol symbols::ReleaseStage::Alpha::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Alpha" }; }
Symbol symbols::ReleaseStage::Beta::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Beta" }; }
Symbol symbols::ReleaseStage::ReleaseCandidate::symbol()	{ return Subsymbol { ReleaseStage::symbol(), "ReleaseCandidate" }; }
Symbol symbols::ReleaseStage::Release::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Release" }; }
Symbol symbols::Version::symbol()							{ return Subsymbol { Core::interface(), "Version" }; }

// Applications
Symbol symbols::Application::symbol()			{ return Subsymbol { Core::interface(), "Application" }; }
Symbol symbols::AppInstance::symbol()			{ return Subsymbol { Core::interface(), "AppInstance" }; }
Symbol symbols::AppInstance::Domain::symbol()	{ return Subsymbol { AppInstance::symbol(), "Domain" }; }

Symbol symbols::Runtime::symbol()					{ return Subsymbol { Core::interface(), "Runtime" }; }
Symbol symbols::Runtime::AppInstance::symbol()		{ return Subsymbol { Runtime::symbol(), "AppInstance" }; }
Symbol symbols::RuntimeSetup::symbol()				{ return Subsymbol { Core::interface(), "RuntimeSetup" }; }
Symbol symbols::ManagedModuleReference::symbol()	{ return Subsymbol { Core::interface(), "ManagedModuleReference" }; }
Symbol symbols::ManagedModuleVariant::symbol()		{ return Subsymbol { Core::interface(), "ManagedModuleVariant" }; }

Symbol symbols::LowLevel::symbol()							{ return Subsymbol { Core::interface(), "LowLevel" }; }
Symbol symbols::LowLevel::Abi::symbol()						{ return Subsymbol { symbols::LowLevel::symbol(), "Abi" }; }
Symbol symbols::LowLevel::Abi::HyphenatedTuple::symbol()	{ return Subsymbol { symbols::LowLevel::Abi::symbol(), "HyphenatedTuple" }; }

Symbol symbols::Native::symbol()							{ return Subsymbol { Core::interface(), "Native" }; }
Symbol symbols::Native::GnuLinux::symbol()					{ return Subsymbol { symbols::Native::symbol(), "GnuLinux" }; }
Symbol symbols::Native::GnuLinux::RuntimeSetup::symbol()	{ return Subsymbol { symbols::Native::GnuLinux::symbol(), "RuntimeSetup" }; }

// Contexts
Symbol symbols::Context::symbol()							{ return Subsymbol { Core::interface(), "Context" }; }
Symbol symbols::Context::AppInstance::symbol()				{ return Subsymbol { Context::symbol(), "AppInstance" }; }
Symbol symbols::Context::Domain::symbol()					{ return Subsymbol { Context::symbol(), "Domain" }; }
Symbol symbols::DelegatedEvaluation::symbol()				{ return Subsymbol { Core::interface(), "DelegatedEvaluation" }; }
Symbol symbols::DelegatedEvaluation::Expression::symbol()	{ return Subsymbol { DelegatedEvaluation::symbol(), "Expression" }; }

// Tasks
Symbol symbols::Intent::symbol()							{ return Subsymbol { Core::interface(), "Intent" }; }
Symbol symbols::Intent::Class::symbol()						{ return Subsymbol { symbols::Intent::symbol(), "Class" }; }
Symbol symbols::Intent::Arguments::symbol()					{ return Subsymbol { symbols::Intent::symbol(), "Arguments" }; }
Symbol symbols::IntentClassInfo::symbol()					{ return Subsymbol { Core::interface(), "IntentClassInfo" }; }
Symbol symbols::IntentClassInfo::DirectIntentBase::symbol()	{ return Subsymbol { symbols::IntentClassInfo::symbol(), "DirectIntentBase" }; }
Symbol symbols::IntentClass::symbol()						{ return Subsymbol { Core::interface(), "IntentClass" }; }
Symbol symbols::IntentClass::Name::symbol()					{ return Subsymbol { symbols::IntentClass::symbol(), "Name" }; }
Symbol symbols::IntentClass::Info::symbol()					{ return Subsymbol { symbols::IntentClass::symbol(), "Info" }; }
Symbol symbols::IntentType::symbol()						{ return Subsymbol { Core::interface(), "IntentType" }; }
Symbol symbols::IntentType::Class::symbol()					{ return Subsymbol { symbols::IntentType::symbol(), "Class" }; }
Symbol symbols::ActivityIntent::symbol()					{ return Subsymbol { Core::interface(), "ActivityIntent" }; }
Symbol symbols::ActivityIntent::Resource::symbol()			{ return Subsymbol { symbols::ActivityIntent::symbol(), "Resource" }; }
Symbol symbols::ServiceIntent::symbol()						{ return Subsymbol { Core::interface(), "ServiceIntent" }; }
Symbol symbols::Task::symbol()								{ return Subsymbol { Core::interface(), "Task" }; }
Symbol symbols::Activity::symbol()							{ return Subsymbol { Core::interface(), "Activity" }; }
Symbol symbols::Service::symbol()							{ return Subsymbol { Core::interface(), "Service" }; }
Symbol symbols::TaskClass::symbol()							{ return Subsymbol { Core::interface(), "TaskClass" }; }
Symbol symbols::TaskClass::IntentType::symbol()				{ return Subsymbol { symbols::TaskClass::symbol(), "IntentType" }; }
Symbol symbols::Intents::symbol()							{ return Subsymbol { Core::interface(), "Intents" }; }
Symbol symbols::Intents::Open::symbol()						{ return Subsymbol { symbols::Intents::symbol(), "Open" }; }
Symbol symbols::Intents::View::symbol()						{ return Subsymbol { symbols::Intents::symbol(), "View" }; }
Symbol symbols::Intents::Edit::symbol()						{ return Subsymbol { symbols::Intents::symbol(), "Edit" }; }
Symbol symbols::Intents::Play::symbol()						{ return Subsymbol { symbols::Intents::symbol(), "Play" }; }
Symbol symbols::Intents::detail::ActivateSystem::symbol()	{ return Subsymbol { symbols::Intents::symbol(), "ActivateSystem" }; }
Symbol symbols::Intents::detail::ActivateSession::symbol()	{ return Subsymbol { symbols::Intents::symbol(), "ActivateSession" }; }
