// This pre-guard include avoids compile errors.
#include "Domain.hpp"

#ifndef Unicorn_Core_Activity_hpp
#define Unicorn_Core_Activity_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>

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

			using Domain::Stop;
			using Domain::AddStoppingHandler;
			using Domain::AddStoppedHandler;

			void Fork(std::shared_ptr<Activity> activity);
		// HACK: Should be private.
		public:
			Activity(std::unordered_set<std::shared_ptr<Runtime>> &&primaryRuntimes);
		private:
			struct ActivityInfo
			{
				boost::signals2::scoped_connection StoppedConnection;

				explicit ActivityInfo(boost::signals2::scoped_connection &&stoppedConnection);
			};

			std::unordered_map<std::shared_ptr<Activity>, ActivityInfo> mForkedActivityInfos;
			std::mutex mForkedActivitiesMutex;

			void HandleStopping();
			void HandleForkedActivityStopped(std::shared_ptr<Activity> activity);
	};
}
}

#endif
