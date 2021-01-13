#ifndef Unicorn_Core_Module_hpp
#define Unicorn_Core_Module_hpp

#include <config.hpp>

#include <Unicorn/Utils/Id.hpp>

namespace Unicorn
{
namespace Core
{
	class Module
	{
		public:
			explicit Module(const Utils::Id &id);
			virtual ~Module() = default;

			const Utils::Id &GetId() const;
		private:
			Utils::Id mId;
	};

	inline Module::Module(const Utils::Id &id) :
		mId(id)
	{
	}

	inline const Utils::Id &Module::GetId() const
	{
		return mId;
	}
}
}

#endif
