#ifndef Unicorn_Aux_Media_Node_hpp
#define Unicorn_Aux_Media_Node_hpp

#include <memory>

namespace Unicorn::Aux::Media
{
	class Node :
		public std::enable_shared_from_this<Node>
	{
		public:
			virtual ~Node() = default;
	};
}

#endif
