#ifndef Unicorn_Aux_Media_InputSyncronizer_hpp
#define Unicorn_Aux_Media_InputSyncronizer_hpp

#include <atomic>
#include <initializer_list>
#include <thread>

#include "SimpleCodec.hpp"
#include "Video/Frame.hpp"

namespace Unicorn::Aux::Media
{
	class InputSyncronizer
	{
		public:
			// TODO: Have constructor accept a clonable PoolStrategy.
			InputSyncronizer();
			~InputSyncronizer();

			std::vector<std::unique_ptr<InStream>> Syncronize(std::vector<std::unique_ptr<InStream>> &&streams);

			template <typename... TInStreams>
			std::vector<std::unique_ptr<InStream>> Syncronize(TInStreams&&... streams);
		private:
			class Node final :
				public Sink, public Source
			{
				public:
					std::unique_ptr<InStream> Input;
					std::unique_ptr<OutStream> Output;
				private:
					virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) override;
					virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override;
			};

			std::atomic_bool mContinueStreaming;
			std::thread mThread;

			std::vector<Node> mNodes;

			void HandleStreaming();
	};

	template <typename... TInStreams>
	std::vector<std::unique_ptr<InStream>> InputSyncronizer::Syncronize(TInStreams&&... streams)
	{
		return Syncronize({ std::forward<TInStreams>(streams)... });
	}
}

#endif
