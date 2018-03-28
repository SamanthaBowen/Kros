#ifndef Unicorn_Aux_X11_Protocol_Message_hpp
#define Unicorn_Aux_X11_Protocol_Message_hpp

#include <memory>
#include <boost/endian/conversion.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Message
	{
		public:
			template <typename... Out>
			Message(boost::endian::order endian, const Out &... out);

			template <typename... In>
			void Read(boost::endian::order endian, In &... in) const;

			void Append(Message &&attachment);
		private:
			std::vector<char> mData;
	};
}
}
}
}

#endif
