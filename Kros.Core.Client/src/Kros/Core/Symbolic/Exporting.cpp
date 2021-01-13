#include "Exporting.hpp"

#include "Kros/Core/Context.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Exporting;
using namespace Kros::Core::Symbolic::Expressions;

SymbolBuilder::SymbolBuilder(const utf8 &name) :
	Name(name)
{
}

SymbolBuilder::SymbolBuilder(utf8 &&name) :
	Name(move(name))
{
}

Symbol SymbolBuilder::BuildSymbol(Symbol supersymbol)
{
	return supersymbol.GetOrCreateSubsymbol(move(Name));
}

NamespaceBuilder::NamespaceBuilder(Utils::Text::utf8 &&namespaceName, const NamespaceExportInfo &info) :
	SymbolBuilder(info.Name.get_value_or(namespaceName))
{
}

NamespaceBuilder &NamespaceBuilder::AddNamespace(Utils::Text::utf8 &&namespaceName, const NamespaceExportInfo &info)
{
	unique_ptr<NamespaceBuilder> memberPtr(new NamespaceBuilder(move(namespaceName), info));
	NamespaceBuilder &member = *memberPtr;

	mMembers.emplace_back(move(memberPtr));
	return member;
}

SymbolicObject NamespaceBuilder::BuildObject(Namespace container, Symbol supersymbol)
{
	Symbol symbol = BuildSymbol(supersymbol);
	return BuildNamespace(container, symbol);
}

Namespace NamespaceBuilder::BuildNamespace(Namespace container, Symbol symbol)
{
	// TODO: Parent Namespace Identifier
	Access identifier(container.GetIdentifier(), symbol);
	Namespace namespace_ = Namespace(identifier);

	for (auto &member : mMembers)
	{
		Symbol memberSymbol = member->BuildSymbol(symbol);

		// TODO: Add member to namespaceImpl.
		member->BuildObject(namespace_, memberSymbol);
	}

	return namespace_;
}

InterfaceBuilder::InterfaceBuilder(Utils::Text::utf8 &&namespaceName, const InterfaceExportInfo &info) :
	NamespaceBuilder(move(namespaceName), NamespaceExportInfo(info.Id.ReverseDomainName)),
	Uuid(info.Id.Uuid)
{
}

shared_ptr<Interface> InterfaceBuilder::Build()
{
	auto interface = CurrentContext::ExportInterface(Id(Uuid, Name));

	// TODO: Add to root namespace.
	BuildNamespace(Namespace::GetRootNamespace(), interface->GetInterfaceSymbol());
	return interface;
}
