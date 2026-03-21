#include "TextActivity.hpp"

#include <boost/uuid/nil_generator.hpp>

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;
using namespace Kros::TestApps;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<TextActivity>();
}

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();

		return Id { nil, domain + utf8(u8".") + path };
	}
}

Interface TextActivity::interface()
{
	static Core::Interface sInterface { MakeId(u8"dev.kros", u8"Kros.TestApps.TextActivity"), 1 };

	return sInterface;
}

Symbol TextActivity::symbol()
{
	return interface();
}

OpaqueClass TextActivity::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		object_cast<OpaqueClass>(ThisContext::Evaluate(Access { Literal { RootObject() }, symbol() }));

	return gSymbolicType;
}

TextActivity::TextActivity(OpaqueAccess access) :
	Opaque(access),
	Task(access),
	Activity(move(access))
{
}

void TextActivity::Initialize()
{
}
