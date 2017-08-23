#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

namespace Unicorn
{
namespace Core
{
	class Unit;

	class Runtime
	{
		friend class Unit;

		public:
			virtual ~Runtime() = default;
		private:
			virtual void Start() = 0;
	};
}
}



#endif
