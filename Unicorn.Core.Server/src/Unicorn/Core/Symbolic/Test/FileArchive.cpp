#include "FileArchive.hpp"

#include <array>
#include <boost/endian/conversion.hpp>

#include "Unicorn/Core/Symbolic/Codecs/ObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

ofstream &Unicorn::Core::Symbolic::operator<<(ofstream &file, const FileArchive &archive)
{
	uint64_t symbolCountL = native_to_little(archive.mSymbols.size());

	file.write(reinterpret_cast<char*>(&symbolCountL), sizeof(symbolCountL));

	for (int i = 0; i < archive.mIndexNext; ++i)
	{
		auto symbol = archive.mSymbols.right.at(i);
		uint64_t supersymbolIndexL;

		if (auto supersymbol = symbol.GetSupersymbol())
			supersymbolIndexL = native_to_little(archive.mSymbols.left.at(supersymbol));
		else
			supersymbolIndexL = numeric_limits<uint64_t>::max();

		file.write(reinterpret_cast<char*>(&supersymbolIndexL), sizeof(supersymbolIndexL));
		file << symbol.GetName() << '\0';
	}

	for (char c : archive.mData)
		file.put(c);

	return file;
}

ifstream &Unicorn::Core::Symbolic::operator>>(ifstream &file, FileArchive &archive)
{
	uint64_t symbolCountN;

	file.read(reinterpret_cast<char*>(&symbolCountN), sizeof(symbolCountN));
	symbolCountN = little_to_native(symbolCountN);

	for (int i = 0; i < symbolCountN; ++i)
	{
		uint64_t supersymbolIndexN;

		file.read(reinterpret_cast<char*>(&supersymbolIndexN), sizeof(supersymbolIndexN));
		supersymbolIndexN = little_to_native(supersymbolIndexN);

		utf8 name;
		getline(file, static_cast<string &>(name), '\0');

		if (supersymbolIndexN != numeric_limits<uint64_t>::max())
			archive.mSymbols.left.insert({archive.mSymbols.right.at(supersymbolIndexN).GetSubsymbol(name), archive.mIndexNext++});
		else
			archive.mSymbols.left.insert({archive.mInterfaces[name]->GetInterfaceSymbol(), archive.mIndexNext++});
	}

	char c;
	while (file.get(c))
		archive.mData.push_back(c);

	return file;
}

FileArchive::FileArchive() :
	mIndexNext(0)
{
}

FileArchive &FileArchive::operator<<(unsigned char byte)
{
	mData.push_back(byte);

	return *this;
}

FileArchive &FileArchive::operator<<(Expression::ExpressionType expressionType)
{
	return (*this << (unsigned char)(expressionType));
}

FileArchive &FileArchive::operator<<(const Symbol &symbol)
{
	if (!mSymbols.left.count(symbol))
	{
		if (auto supersymbol = symbol.GetSupersymbol())
		{
			if (!mSymbols.left.count(supersymbol))
				*this << supersymbol;
		}

		mSymbols.left.insert({symbol, mIndexNext++});
	}

	uint64_t index = mSymbols.left.at(symbol);
	index = native_to_little(index);

	for (int i = 0; i < sizeof(index); ++i)
		mData.push_back(reinterpret_cast<unsigned char*>(&index)[i]);

	return *this;
}

FileArchive &FileArchive::operator<<(const RemoteReference &remoteReference)
{
	uint64_t unit = native_to_little(remoteReference.Domain);
	uint64_t local = native_to_little(remoteReference.LocalReference);

	for (int i = 0; i < sizeof(unit); ++i)
		mData.push_back(reinterpret_cast<unsigned char*>(&unit)[i]);

	for (int i = 0; i < sizeof(local); ++i)
		mData.push_back(reinterpret_cast<unsigned char*>(&local)[i]);

	return *this;
}

FileArchive &FileArchive::operator<<(const SymbolicObject &object)
{
	// If ObjectCodec accepted a Context, we would pass null anyway.
	Codecs::ObjectCodec<boost::endian::order::little>().Write(object, mData);
	return *this;
}

FileArchive &FileArchive::operator>>(unsigned char &byte)
{
	byte = mData.front();
	mData.pop_front();

	return *this;
}

FileArchive &FileArchive::operator>>(Expression::ExpressionType &expressionType)
{
	expressionType = Expression::ExpressionType(mData.front());
	mData.pop_front();

	return *this;
}

FileArchive &FileArchive::operator>>(Symbol &symbol)
{
	uint64_t index;

	for (int i = 0; i < sizeof(index); ++i)
	{
		reinterpret_cast<unsigned char*>(&index)[i] = mData.front();
		mData.pop_front();
	}

	symbol = mSymbols.right.at(little_to_native(index));

	return *this;
}

FileArchive &FileArchive::operator>>(RemoteReference &symbol)
{
	uint64_t unit;
	uint64_t local;

	for (int i = 0; i < sizeof(unit); ++i)
	{
		reinterpret_cast<unsigned char*>(&unit)[i] = mData.front();
		mData.pop_front();
	}

	for (int i = 0; i < sizeof(local); ++i)
	{
		reinterpret_cast<unsigned char*>(&local)[i] = mData.front();
		mData.pop_front();
	}

	symbol = RemoteReference(little_to_native(unit), little_to_native(local));

	return *this;
}

FileArchive &FileArchive::operator>>(SymbolicObject &object)
{
	// If ObjectCodec accepted a Context, we would pass null anyway.
	object = Codecs::ObjectCodec<boost::endian::order::little>().template Read<SymbolicObject>(mData);
	return *this;
}

void FileArchive::AddInterface(shared_ptr<Interface> interface)
{
	mInterfaces[interface->GetName()] = interface;
}
