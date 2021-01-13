#ifndef Kros_Core_Symbolic_Test_FileArchive_hpp
#define Kros_Core_Symbolic_Test_FileArchive_hpp

#include <config.hpp>

#include <deque>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Kros/Core/RemoteReference.hpp"
#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/SymbolicObject.hpp"
#include "Kros/Core/Symbolic/Expressions/Expression.hpp"

namespace Kros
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
			FileArchive &operator<<(const Symbol &symbol);
			FileArchive &operator<<(const RemoteReference &remoteReference);
			FileArchive &operator<<(const SymbolicObject &object);
			FileArchive &operator>>(unsigned char &byte);
			FileArchive &operator>>(Expressions::Expression::ExpressionType &expressionType);
			FileArchive &operator>>(Symbol &symbol);
			FileArchive &operator>>(RemoteReference &symbol);
			FileArchive &operator>>(SymbolicObject &remoteReference);

			void AddInterface(std::shared_ptr<Interface> interface);
		private:
			std::unordered_map<std::string, std::shared_ptr<Interface>> mInterfaces;

			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<Symbol, std::hash<Symbol>>,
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
