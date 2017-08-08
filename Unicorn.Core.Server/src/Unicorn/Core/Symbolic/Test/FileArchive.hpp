#ifndef Unicorn_Core_Symbolic_Test_FileArchive_hpp
#define Unicorn_Core_Symbolic_Test_FileArchive_hpp

#include <deque>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "../Symbol.hpp"
#include "../../Interface.hpp"
#include "../Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class FileArchive;

	std::ofstream &operator<<(std::ofstream &file, const FileArchive &archive);
	std::ifstream &operator>>(std::ifstream &file, FileArchive &archive);

	class FileArchive
	{
		public:
			friend std::ofstream &operator<<(std::ofstream &file, const FileArchive &archive);
			friend std::ifstream &operator>>(std::ifstream &file, FileArchive &archive);

			FileArchive();

			FileArchive &operator<<(Expressions::Expression::ExpressionType expressionType);
			FileArchive &operator<<(const std::shared_ptr<const Symbol> &symbol);
			FileArchive &operator>>(Expressions::Expression::ExpressionType &expressionType);
			FileArchive &operator>>(std::shared_ptr<const Symbol> &symbol);

			void AddInterface(std::shared_ptr<Interface> interface);
		private:
			std::unordered_map<std::string, std::shared_ptr<const Interface>> mInterfaces;

			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<std::shared_ptr<const Symbol>>,
				boost::bimaps::unordered_set_of<uint64_t>
			>
			mSymbols;

			uint64_t mIndexNext;
			std::deque<char> mData;
	};
}
}
}

#endif
