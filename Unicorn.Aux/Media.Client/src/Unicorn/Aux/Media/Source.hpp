#ifndef Unicorn_Aux_Media_Source_hpp
#define Unicorn_Aux_Media_Source_hpp

#include "Stream.hpp"
#include "detail/Pipe.hpp"

namespace Unicorn::Aux::Media
{
	class Source
	{
		public:
			virtual ~Source() = default;

			template <typename... TPools>
			std::unique_ptr<InStream> OpenRead(TPools&&... pools);
		private:
			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) = 0;
	};

	template <typename... TPools>
	inline std::unique_ptr<InStream> Source::OpenRead(TPools&&... pools)
	{
		auto pipe = std::shared_ptr<detail::Pipe>(new detail::Pipe(std::forward<TPools>(pools)...));

		HandleOpenRead(std::unique_ptr<OutStream>(new OutStream(pipe)));
		return std::unique_ptr<InStream>(new InStream(move(pipe)));
	}
}

#endif
