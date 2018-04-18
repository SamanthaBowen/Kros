#ifndef Unicorn_Aux_X11_Protocol_Message_hpp
#define Unicorn_Aux_X11_Protocol_Message_hpp

#include <vector>
#include <boost/endian/conversion.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Channel;
	class MessageReader;

	class Message
	{
		friend class Protocol::Channel;
		friend class Protocol::MessageReader;

		public:
			Message() = default;
			Message(std::vector<char> data);

			void Append(Message message);
		private:
			std::vector<char> mData;
	};
}
}
}
}

#endif
