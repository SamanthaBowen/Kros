#ifndef Kros_Core_Module_hpp
#define Kros_Core_Module_hpp

#include <config.hpp>

#include <Kros/Utils/Id.hpp>

namespace Kros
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
