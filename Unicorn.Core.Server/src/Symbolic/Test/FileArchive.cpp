#include "FileArchive.hpp"

using namespace std;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

FileArchive::FileArchive() :
	mIndexNext(0)
{
}

FileArchive &FileArchive::operator<<(Expression::ExpressionType expressionType)
{
	mData.push_back(char(expressionType));

	return *this;
}

FileArchive &FileArchive::operator<<(shared_ptr<Symbol> symbol)
{
	if (!mSymbols.left.count(symbol))
		mSymbols.left.insert(symbol, mIndexNext++);

	uint64_t index = mSymbols.left.at(symbol);
	// TODO: Endian.
}
