#ifndef Kros_Core_Applications_Application_hpp
#define Kros_Core_Applications_Application_hpp

#include <Kros/Utils/Poly/poly_any.hpp>
#include "Kros/Core/Runtimes/RuntimeSetup.hpp"

namespace Kros::Core
{
	class Application
	{
		public:
			// TODO: static Symbol symbol();
			// TODO: static OpaqueClass symbolic_type();

			Application(Utils::poly_any<RuntimeSetup> initialRuntimeSetup);

			const Utils::poly_any<RuntimeSetup>& GetInitialRuntimeSetup() const;
			// TODO: GetSpecifiedPermissions
		private:
			Utils::poly_any<RuntimeSetup> mInitialRuntimeSetup;
	};

	inline Application::Application(Utils::poly_any<RuntimeSetup> initialRuntimeSetup) :
		mInitialRuntimeSetup(std::move(initialRuntimeSetup))
	{
	}

	inline const Utils::poly_any<RuntimeSetup>& Application::GetInitialRuntimeSetup() const
	{
		return mInitialRuntimeSetup;
	}
}

#endif
