#ifndef Kros_Core_Tasks_Task_hpp
#define Kros_Core_Tasks_Task_hpp

#include <chrono>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include "Intent.hpp"
#include "TaskClass.hpp"

namespace Kros::Core
{
	class Task :
		public virtual Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			// TODO: TaskClass GetClass() const;
			// TODO: std::shared_ptr<Agent> GetAgent() const;
			Intent GetIntent() const;
		private:
			// TODO: std::shared_ptr<Agent> mAgent;
			std::chrono::steady_clock::time_point mTimeLaunched;

			virtual Intent GetIntentImpl() const = 0;
	};
};

#endif
