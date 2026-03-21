#ifndef Kros_TestApps_Cli_TextActivity_TextActivity_hpp
#define Kros_TestApps_Cli_TextActivity_TextActivity_hpp

#include <Kros/Core/Tasks/Activity.hpp>

namespace Kros::TestApps
{
	class TextActivity :
		public virtual Kros::Core::Activity
	{
		public:
			using direct_bases = std::tuple<Kros::Core::Activity>;

			static Kros::Core::Interface interface();
			static Kros::Core::InterfaceDefinition definition();
			static Kros::Core::Symbol symbol();
			static Kros::Core::OpaqueClass symbolic_type();
		
			// TODO: Make these private.
			TextActivity(Kros::Core::OpaqueAccess access);
			void Initialize();
	};
};

#endif
