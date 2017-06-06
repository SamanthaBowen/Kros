#ifndef Unicorn_Core_Symbolic_Test_FileArchive_hpp
#define Unicorn_Core_Symbolic_Test_FileArchive_hpp

#include <memory>
#include <vector>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "../Symbol.hpp"
#include "../Expressions/Expression.hpp"

namespace Unicorn::Core::Symbolic
{
	class FileArchive
	{
		public:
			FileArchive();

			FileArchive &operator<<(Expressions::Expression::ExpressionType expressionType);
			FileArchive &operator<<(std::shared_ptr<Symbol> symbol);
		private:
			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<std::shared_ptr<Symbol>>,
				boost::bimaps::unordered_set_of<uint64_t>
			>
			mSymbols;

			uint64_t mIndexNext;
			std::vector<char> mData;
	};
}

#endif
