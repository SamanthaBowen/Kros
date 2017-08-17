#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

namespace Unicorn
{
namespace Core
{
	class Fragment;

	class Runtime
	{
		friend class Fragment;

		public:
			virtual ~Runtime() = default;
		private:
			virtual void Start() = 0;
	};
}
}



#endif
