// This pre-guard include avoids compile errors.
#include "Domain.hpp"

#ifndef Unicorn_Core_Activity_hpp
#define Unicorn_Core_Activity_hpp

#include <memory>
#include <unordered_set>

namespace Unicorn
{
namespace Core
{
	class Activity :
		public Domain
	{
		friend class Core::Domain;

		public:
			virtual ~Activity() = default;

			// TODO: std::shared_ptr<Command> GetCommand() const;

			void Fork(const std::shared_ptr<Activity> &activity);
		// HACK: Should be private.
		public:
			Activity(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);
		private:
			std::unordered_set<std::shared_ptr<Activity>> mForkedActivities;
	};
}
}

#endif
