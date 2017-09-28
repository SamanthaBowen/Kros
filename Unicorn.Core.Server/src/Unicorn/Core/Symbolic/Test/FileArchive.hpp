#ifndef Unicorn_Core_Symbolic_Test_FileArchive_hpp
#define Unicorn_Core_Symbolic_Test_FileArchive_hpp

#include <config.hpp>

#include <deque>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/SymbolRef.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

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

			FileArchive &operator<<(unsigned char byte);
			FileArchive &operator<<(Expressions::Expression::ExpressionType expressionType);
			FileArchive &operator<<(const SymbolRef &symbol);
			FileArchive &operator<<(const RemoteReference &remoteReference);
			FileArchive &operator<<(const SymbolicObject &object);
			FileArchive &operator>>(unsigned char &byte);
			FileArchive &operator>>(Expressions::Expression::ExpressionType &expressionType);
			FileArchive &operator>>(SymbolRef &symbol);
			FileArchive &operator>>(RemoteReference &symbol);
			FileArchive &operator>>(SymbolicObject &remoteReference);

			void AddInterface(std::shared_ptr<Interface> interface);
		private:
			std::unordered_map<std::string, std::shared_ptr<Interface>> mInterfaces;

			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<SymbolRef, std::hash<SymbolRef>>,
				boost::bimaps::unordered_set_of<uint64_t>
			>
			mSymbols;

			uint64_t mIndexNext;
			std::deque<unsigned char> mData;
	};
}
}
}

#endif
