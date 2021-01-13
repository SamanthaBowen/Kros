#ifndef Unicorn_Aux_Media_Video_Nodes_Tee_hpp
#define Unicorn_Aux_Media_Video_Nodes_Tee_hpp

#include "Unicorn/Aux/Media/Node.hpp"
#include "Unicorn/Aux/Media/Sink.hpp"
#include "Unicorn/Aux/Media/Source.hpp"
#include "Unicorn/Aux/Media/StreamFormat.hpp"

namespace Unicorn::Aux::Media::Nodes
{
	/*!
		\brief A Node that duplicates the Messages it receives across multiple outputs.

		Unlike DynamicTee, all outputs must be defined before the Tee can process Messages.
	*/
	class Tee :
		public Node
	{
		public:
			//! \param outputsCount The number of source pins that this Tee will generate.
			Tee(size_t outputsCount);

			std::shared_ptr<SinkPin> GetSinkPin();
			std::shared_ptr<SourcePin> GetSourcePin(size_t index);

			/*!
				\brief Connect a source to this node's sink pin.

				\returns A list of this node's source pins.
			*/
			std::vector<std::shared_ptr<SourcePin>> Connect(Source &source);

			/*!
				\brief Connect a source to this node's sink pin.

				\returns A list of this node's source pins.
			*/
			std::vector<std::shared_ptr<SourcePin>> Connect(const std::shared_ptr<SourcePin> &source);

			/*!
				\brief Connect a source to this node's sink pin and open streams from this node's source pins.

				\returns A list of streams from this node's source pins.
			*/
			std::vector<std::unique_ptr<InStream>> Open(Source &source);

			/*!
				\brief Connect a source to this node's sink pin and open streams from this node's source pins.

				\returns A list of streams from this node's source pins.
			*/
			std::vector<std::unique_ptr<InStream>> Open(const std::shared_ptr<SourcePin> &source);
		private:
			std::unique_ptr<SinkPin> mSink;
			std::vector<std::unique_ptr<SourcePin>> mSources;

			std::unique_ptr<InStream> mInput;
			std::vector<std::unique_ptr<OutStream>> mOutputs;

			void HandleOpenWrite(std::unique_ptr<InStream> stream);
			void HandleOpenRead(size_t index, std::unique_ptr<OutStream> stream);
			void TryHandleOpen();

			void HandleOpen(std::unique_ptr<InStream> input, std::vector<std::unique_ptr<OutStream>> outputs);
			void Consume(Utils::poly_any<Message> in, const std::vector<std::unique_ptr<OutStream>> &outputs);
	};

	inline std::shared_ptr<SinkPin> Tee::GetSinkPin()
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SinkPin>(weak_from_this().lock(), mSink.get());
	}

	inline std::shared_ptr<SourcePin> Tee::GetSourcePin(size_t index)
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mSources[index].get());
	}

	inline std::vector<std::shared_ptr<SourcePin>> Tee::Connect(Source &source)
	{
		return Connect(source.GetPin());
	}

	inline std::vector<std::unique_ptr<InStream>> Tee::Open(Source &source)
	{
		return Open(source.GetPin());
	}
}

#endif
