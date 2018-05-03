#include "QueryExtensionHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Protocol/BlobReader.hpp"
#include "../latin1.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void QueryExtensionHandler::Handle(Client &client, const Request &request)
{
	latin1 name;

	BlobReader reader(request.Additional, client.GetClientChannel().GetEndian());
	uint16_t nameSize;
	reader.Read(nameSize);
	name.resize(nameSize);
	reader.ReadPad<2>();
	reader.Read(name.data(), name.size());

	cout << "QueryExtension(\"" << utf8(name) << "\")" << endl;
}
