#ifndef Unicorn_Core_Native_NativeModule_hpp
#define Unicorn_Core_Native_NativeModule_hpp

#include <config.hpp>

#include <boost/uuid/nil_generator.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/Module.hpp"

namespace Unicorn
{
namespace Core
{
namespace Native
{
	class NativeRuntime;

	class NativeModule :
		public Module
	{
		friend class Native::NativeRuntime;

		public:
			// Quick and Dirty
			static std::shared_ptr<NativeModule> Qnd(const Utils::Text::utf8 &rdn, const Utils::Text::utf8 &path);

			explicit NativeModule(const Utils::Id &id, bool isExecutable, const Utils::Text::utf8 &payloadPath);
			virtual ~NativeModule();

			bool GetIsExecutable() const;
		private:
			bool mIsExecutable;
			int mPayloadFd;
			// TODO: Include Directories
	};

	inline std::shared_ptr<NativeModule> NativeModule::Qnd(const Utils::Text::utf8 &rdn, const Utils::Text::utf8 &path)
	{
		return
			std::make_shared<NativeModule>
			(
				Utils::Id
				(
					boost::uuids::nil_uuid(),
					rdn
				),
				true,
				path
			);
	}

	inline bool NativeModule::GetIsExecutable() const
	{
		return mIsExecutable;
	}
}
}
}

#endif
