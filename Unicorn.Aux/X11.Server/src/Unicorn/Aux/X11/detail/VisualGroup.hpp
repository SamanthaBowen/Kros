#ifndef Unicorn_Aux_X11_detail_VisualGroup
#define Unicorn_Aux_X11_detail_VisualGroup

#include <vector>

#include "../Visuals/Visual.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	namespace detail
	{
		class VisualGroup
		{
			friend class X11::Server;

			public:
				void Write(LowProtocol::BlobWriter &writer) const;
			private:
				uint8_t mDepth;
				uint8_t mPad0;
				uint8_t mPad1[4];
				std::vector<Visual*> mVisuals;
		};
	}
}

#endif
