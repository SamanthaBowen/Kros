#ifndef Unicorn_Aux_Media_Filter_hpp
#define Unicorn_Aux_Media_Filter_hpp

#include "Node.hpp"
#include "Sink.hpp"
#include "Source.hpp"

namespace Unicorn::Aux::Media
{
	//! \brief A Node that filters content from a single input to a single output.
	class Filter :
		public Node
	{
		public:
			std::shared_ptr<SinkPin> GetSinkPin();
			std::shared_ptr<SourcePin> GetSourcePin();

			/*!
				\brief Connect a source to this node's sink pin.
				\returns This node's source pin.
			*/
			std::shared_ptr<SourcePin> Connect(Source &source);

			/*!
				\brief Connect a source to this node's sink pin.
				\returns This node's source pin.
			*/
			std::shared_ptr<SourcePin> Connect(const std::shared_ptr<Source> &source);

			/*!
				\brief Connect a source to this node's sink pin.
				\returns This node's source pin.
			*/
			std::shared_ptr<SourcePin> Connect(const std::shared_ptr<SourcePin> &source);

			//! \brief Connect a source to this node's sink pin and open a stream from this node's source pin.
			std::unique_ptr<InStream> Open(Source &source);

			//! \brief Connect a source to this node's sink pin and open a stream from this node's source pin.
			std::unique_ptr<InStream> Open(const std::shared_ptr<SourcePin> &source);
		protected:
			Filter();
		private:
			std::unique_ptr<SinkPin> mSink;
			std::unique_ptr<SourcePin> mSource;

			std::unique_ptr<InStream> mInput;
			std::unique_ptr<OutStream> mOutput;

			void HandleOpenWrite(std::unique_ptr<InStream> stream);
			void HandleOpenRead(std::unique_ptr<OutStream> stream);
			void TryHandleOpen();
			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) = 0;
	};

	inline std::shared_ptr<SinkPin> Filter::GetSinkPin()
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SinkPin>(weak_from_this().lock(), mSink.get());
	}

	inline std::shared_ptr<SourcePin> Filter::GetSourcePin()
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mSource.get());
	}

	inline std::shared_ptr<SourcePin> Filter::Connect(Source &source)
	{
		return Connect(source.GetPin());
	}

	inline std::shared_ptr<SourcePin> Filter::Connect(const std::shared_ptr<Source> &source)
	{
		return Connect(source->GetPin());
	}

	inline std::shared_ptr<SourcePin> Filter::Connect(const std::shared_ptr<SourcePin> &source)
	{
		mSink->Connect(source);
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mSource.get());
	}

	inline std::unique_ptr<InStream> Filter::Open(Source &source)
	{
		return Open(source.GetPin());
	}

	inline std::unique_ptr<InStream> Filter::Open(const std::shared_ptr<SourcePin> &source)
	{
		mSink->Connect(source);
		return mSource->Open();
	}
}

#endif
