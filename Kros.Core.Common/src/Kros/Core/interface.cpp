#include "interface.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Utils::Text;
using namespace Kros::Core;

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();

		return Id { nil, domain + utf8(u8".") + path };
	}
}

Interface Core::interface()
{
	static Core::Interface sInterface { MakeId(u8"dev.kros", u8"Kros.Core"), 1 };

	return sInterface;
}
