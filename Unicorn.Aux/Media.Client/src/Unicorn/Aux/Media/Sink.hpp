#ifndef Unicorn_Aux_Media_Sink_hpp
#define Unicorn_Aux_Media_Sink_hpp

#include "Stream.hpp"
#include "detail/Pipe.hpp"

namespace Unicorn::Aux::Media
{
	class Sink
	{
		public:
			virtual ~Sink() = default;

			void AddInput(std::unique_ptr<InStream> &&input);

			template <typename... TPools>
			std::unique_ptr<OutStream> OpenWrite(TPools&&... pools);
		private:
			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) = 0;
	};

	inline void Sink::AddInput(std::unique_ptr<InStream> &&input)
	{
		HandleOpenWrite(std::move(input));
	}

	template <typename... TPools>
	inline std::unique_ptr<InStream> Sink::OpenWrite(TPools&&... pools)
	{
		auto pipe = std::shared_ptr<detail::Pipe>(new detail::Pipe(std::forward<TPools>(pools)...));

		AddInput(std::unique_ptr<InStream>(new InStream(pipe)));
		return std::unique_ptr<OutStream>(new InStream(move(pipe)));
	}
}

#endif
