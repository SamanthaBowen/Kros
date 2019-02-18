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
			std::unique_ptr<InStream> Open(TPools&&... pools);
		private:
			virtual void HandleOpen(std::unique_ptr<OutStream> stream) = 0;
	};

	template <typename... TPools>
	std::unique_ptr<InStream> Source::Open(TPools&&... pools)
	{
		auto stream = std::make_shared<detail::Pipe>(std::forward<TPools>(pools)...);

		HandleOpen(std::make_unique<OutStream>(stream));
		return std::make_unique<InStream>(stream);
	}
}

#endif
