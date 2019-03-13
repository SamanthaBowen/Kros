#ifndef Unicorn_Aux_Media_Filter_hpp
#define Unicorn_Aux_Media_Filter_hpp

#include "Node.hpp"
#include "Sink.hpp"
#include "Source.hpp"

namespace Unicorn::Aux::Media
{
	class Filter :
		public Node
	{
		public:
			SinkPin *GetSinkPin();
			SourcePin *GetSourcePin();

			SourcePin &Connect(Source &source);
			SourcePin &Connect(SourcePin &source);
			std::unique_ptr<InStream> Open(Source &source);
			std::unique_ptr<InStream> Open(SourcePin &source);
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

	inline SinkPin *Filter::GetSinkPin()
	{
		return mSink.get();
	}

	inline SourcePin *Filter::GetSourcePin()
	{
		return mSource.get();
	}

	inline SourcePin &Filter::Connect(Source &source)
	{
		return Connect(*source.GetPin());
	}

	inline SourcePin &Filter::Connect(SourcePin &source)
	{
		mSink->Connect(source);
		return *mSource;
	}

	inline std::unique_ptr<InStream> Filter::Open(Source &source)
	{
		return Open(*source.GetPin());
	}

	inline std::unique_ptr<InStream> Filter::Open(SourcePin &source)
	{
		mSink->Connect(source);
		return mSource->Open();
	}
}

#endif
