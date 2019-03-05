#ifndef Unicorn_Aux_Media_Filter_hpp
#define Unicorn_Aux_Media_Filter_hpp

#include "Sink.hpp"
#include "Source.hpp"

namespace Unicorn::Aux::Media
{
	class Filter :
		public Sink, public Source
	{
		public:
			template <typename... TArgs>
			std::unique_ptr<InStream> OpenRead(std::unique_ptr<InStream> innerStream, TArgs&&... args);
		private:
			std::unique_ptr<InStream> mInput;
			std::unique_ptr<OutStream> mOutput;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) = 0;

			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) override final;
			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override final;
			void TryOpen();
	};

	template <typename... TArgs>
	std::unique_ptr<InStream> Filter::OpenRead(std::unique_ptr<InStream> innerStream, TArgs&&... args)
	{
		AddInput(std::move(innerStream));
		return Source::OpenRead(std::forward<TArgs>(args)...);
	}
}

#endif
