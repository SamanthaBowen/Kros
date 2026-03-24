/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Symbol.hpp"
#include "Interface.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Hash/hash.hpp>

#include "detail/Serializers/Reflection.hpp"
#include "detail/ObjectCasters/Reflection.hpp"
#include "detail/Serializers/Resources.hpp"
#include "detail/Serializers/Text.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<Interface>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<uuid>::Skip(data, meta, outMeta);
	Serializer<utf8>::Skip(data, meta, outMeta);
	Serializer<uint32_t>::Skip(data, meta, outMeta);
}

Interface Serializer<Interface>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto idUuid = Serializer<uuid>::Read(data, meta);
	auto idRdn = Serializer<utf8>::Read(data, meta);
	auto id = Id { move(idUuid), move(idRdn) };

	const auto version = MajorVersion { Serializer<uint32_t>::Read(data, meta) };

	return Interface(move(id), version);
}

void Serializer<Interface>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Interface& obj)
{
	const auto& id = obj.GetId();

	Serializer<uuid>::Write(data, meta, id.Uuid);
	Serializer<utf8>::Write(data, meta, id.ReverseDomainName);
	Serializer<uint32_t>::Write(data, meta, obj.GetVersion().Major);
}

void Serializer<Subsymbol>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Symbol>::Skip(data, meta, outMeta);
	Serializer<utf8>::Skip(data, meta, outMeta);
}

Subsymbol Serializer<Subsymbol>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto supersymbol = Serializer<Symbol>::Read(data, meta);
	auto name = Serializer<utf8>::Read(data, meta);

	return Subsymbol(move(supersymbol), move(name));
}

void Serializer<Subsymbol>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Subsymbol& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.GetSupersymbol());
	Serializer<utf8>::Write(data, meta, obj.GetName());
}

bool ObjectCaster<Symbol>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
			return true;
		default:
			return false;
	}
}

Object ObjectCaster<Symbol>::ToObject(const Symbol& obj)
{
	if (obj.GetIsInterface())
		return Interface(obj);
	else
		return Subsymbol(obj);
}

Symbol ObjectCaster<Symbol>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::Interface:
			return object_cast<Interface>(obj);
		case ObjectPrimitiveType::Subsymbol:
			return object_cast<Subsymbol>(obj);
		default:
			throw bad_cast();
	}
}

namespace
{
	struct InterfaceId
	{
		Id Id;
		MajorVersion Version;

		bool operator ==(const InterfaceId& rhs) const;
		bool operator !=(const InterfaceId& rhs) const;
		bool operator <(const InterfaceId& rhs) const;
		bool operator <=(const InterfaceId& rhs) const;
		bool operator >(const InterfaceId& rhs) const;
		bool operator >=(const InterfaceId& rhs) const;
		// TODO: operator <=>

		size_t hash_code() const;
	};

	bool InterfaceId::operator ==(const InterfaceId& rhs) const
	{
		return
			(Id == rhs.Id) and
			(Version == rhs.Version);
	}

	bool InterfaceId::operator !=(const InterfaceId& rhs) const
	{
		return !(*this == rhs);
	}

	bool InterfaceId::operator <(const InterfaceId& rhs) const
	{
		if (Id < rhs.Id)
			return true;
		else if (Id > rhs.Id)
			return false;
		else
			return Version < rhs.Version;
	}

	bool InterfaceId::operator <=(const InterfaceId& rhs) const
	{
		if (Id < rhs.Id)
			return true;
		else if (Id > rhs.Id)
			return false;
		else
			return Version <= rhs.Version;
	}

	bool InterfaceId::operator >(const InterfaceId& rhs) const
	{
		return !(*this <= rhs);
	}

	bool InterfaceId::operator >=(const InterfaceId& rhs) const
	{
		return !(*this < rhs);
	}

	size_t InterfaceId::hash_code() const
	{
		return combined_hash(Id, Version);
	}
}

namespace std
{
	template <>
	struct hash<InterfaceId>
	{
		size_t operator ()(const InterfaceId& obj) const
		{
			return obj.hash_code();
		}
	};
}

class Symbol::Impl :
	public enable_shared_from_this<Symbol::Impl>
{
	public:
		unordered_map<utf8, weak_ptr<Subsymbol::Impl>> mSubsymbols;
		weak_ptr<Interface::Impl> mInterface;

		Impl(size_t depth);

		bool GetIsInterface() const;
		size_t GetDepth() const;
		shared_ptr<Subsymbol::Impl> Get(utf8_view name);
		shared_ptr<Subsymbol::Impl> Get(const utf8& name);
		shared_ptr<Subsymbol::Impl> Get(utf8&& name);
	protected:
		static shared_mutex sMutex;
	private:
		// TODO: Opaque Flyweight
		size_t mDepth;

		shared_ptr<Subsymbol::Impl> Find(utf8_view name);
};

class Interface::Impl :
	public Symbol::Impl
{
	public:
		InterfaceId mId;

		Impl(InterfaceId id);
		~Impl();

		static shared_ptr<Interface::Impl> Get(const InterfaceId& id);
	private:
		// TODO: Replace with something like tbb::concurrent_unordered_map
		static unordered_map<InterfaceId, weak_ptr<Interface::Impl>> &GetInterfaces();

		static shared_ptr<Interface::Impl> Find(const InterfaceId& id);
};

class Subsymbol::Impl :
	public Symbol::Impl
{
	friend Subsymbol;

	public:
		Impl(shared_ptr<Symbol::Impl> supersymbol, utf8 name);
		~Impl();
	private:
		shared_ptr<Symbol::Impl> mSupersymbol;
		utf8 mName;
	public:
		inline const utf8& GetName() const
		{
			return mName;
		}
};

shared_mutex Symbol::Impl::sMutex;

shared_ptr<Subsymbol::Impl> Symbol::Impl::Find(utf8_view name)
{
	const auto iter = mSubsymbols.find(name);
	if (iter != mSubsymbols.end())
	{
		if (auto impl = iter->second.lock())
			return impl;
	}

	return nullptr;
}

shared_ptr<Subsymbol::Impl> Symbol::Impl::Get(utf8_view name)
{
	{
		shared_lock lk { sMutex };

		if (auto impl = Find(name))
			return impl;
	}

	shared_ptr<Subsymbol::Impl> impl;

	{
		unique_lock lk { sMutex };

		// HACK: We have have check again in case two threads try and fail at the same time.
		impl = Find(name);
		if (impl)
			return impl;

		impl = make_shared<Subsymbol::Impl>(shared_from_this(), name);
		impl->mInterface = mInterface;
		mSubsymbols.erase(name);
		mSubsymbols.emplace(name, impl);
	}

	return impl;
}

shared_ptr<Subsymbol::Impl> Symbol::Impl::Get(const utf8& name)
{
	return Get(utf8_view(name));
}

shared_ptr<Subsymbol::Impl> Symbol::Impl::Get(utf8&& name)
{
	{
		shared_lock lk { sMutex };

		if (auto impl = Find(name))
			return impl;
	}

	shared_ptr<Subsymbol::Impl> impl;

	{
		unique_lock lk { sMutex };

		// HACK: We have have check again in case two threads try and fail at the same time.
		impl = Find(name);
		if (impl)
			return impl;

		impl = make_shared<Subsymbol::Impl>(shared_from_this(), move(name));
		impl->mInterface = mInterface;
		mSubsymbols.erase(impl->GetName());
		mSubsymbols.emplace(impl->GetName(), impl);
	}

	return impl;
}

// TODO: Replace with something like tbb::concurrent_unordered_map
unordered_map<InterfaceId, weak_ptr<Interface::Impl>> &Interface::Impl::GetInterfaces()
{
	static unordered_map<InterfaceId, weak_ptr<Interface::Impl>> gInterfaces;

	return gInterfaces;
}

shared_ptr<Interface::Impl> Interface::Impl::Find(const InterfaceId& id)
{
	const auto& interfaces = GetInterfaces();
	const auto iter = interfaces.find(id);
	if (iter != interfaces.end())
	{
		if (auto impl = iter->second.lock())
			return impl;
	}

	return nullptr;
}

shared_ptr<Interface::Impl> Interface::Impl::Get(const InterfaceId& id)
{
	auto& interfaces = GetInterfaces();

	{
		shared_lock lk { sMutex };

		if (auto impl = Find(id))
			return impl;
	}

	shared_ptr<Interface::Impl> impl;

	{
		unique_lock lk { sMutex };

		// HACK: We have have check again in case two threads try and fail at the same time.
		impl = Find(id);
		if (impl)
			return impl;

		impl = make_shared<Interface::Impl>(id);
		impl->mInterface = impl;
		interfaces.erase(id);
		interfaces.emplace(move(id), impl);
	}

	return impl;
}

Symbol::Impl::Impl(size_t depth) :
	mDepth(depth)
{
}

bool Symbol::Impl::GetIsInterface() const
{
	return mDepth <= 0;
}

size_t Symbol::Impl::GetDepth() const
{
	return mDepth;
}

Interface::Impl::Impl(InterfaceId id) :
	Symbol::Impl(0),
	mId(move(id))
{
}

Subsymbol::Impl::Impl(shared_ptr<Symbol::Impl> supersymbol, utf8 name) :
	Symbol::Impl(supersymbol->GetDepth() + 1),
	mSupersymbol(move(supersymbol)),
	mName(move(name))
{
}

Interface::Impl::~Impl()
{
	unique_lock lk { sMutex };

	GetInterfaces().erase(mId);
}

Subsymbol::Impl::~Impl()
{
	unique_lock lk { sMutex };

	mSupersymbol->mSubsymbols.erase(mName);
}

Symbol::Symbol(shared_ptr<Impl> impl) :
	mImpl(move(impl))
{
}

Symbol::Symbol(Interface other) :
	mImpl(move(other.mImpl))
{
}

Symbol::Symbol(Subsymbol other) :
	mImpl(move(other.mImpl))
{
}

Symbol::~Symbol()
{
}

Symbol::operator Interface() const
{
	if (GetIsInterface())
		return Interface(static_pointer_cast<Interface::Impl>(mImpl));
	else
		throw bad_cast();
}

Symbol::operator Subsymbol() const
{
	if (GetIsSubsymbol())
		return Subsymbol(static_pointer_cast<Subsymbol::Impl>(mImpl));
	else
		throw bad_cast();
}

bool Symbol::operator <(const Symbol& rhs) const
{
	if (GetIsInterface())
	{
		if (rhs.GetIsInterface())
			return (Interface)(*this) < (Interface)(rhs);
		else
			return (Interface)(*this) <= rhs.GetInterface();
	}
	else
		return (Subsymbol)(*this) < (Subsymbol)(rhs);
}

bool Symbol::operator >(const Symbol& rhs) const
{
	if (GetIsInterface())
	{
		if (rhs.GetIsInterface())
			return (Interface)(*this) > (Interface)(rhs);
		else
			return (Interface)(*this) >= rhs.GetInterface();
	}
	else
		return (Subsymbol)(*this) > (Subsymbol)(rhs);
}

string Symbol::to_string() const
{
	if (GetIsInterface())
		return ((Interface)*this).to_string();
	else
		return ((Subsymbol)*this).to_string();
}

string Interface::to_string() const
{
	ostringstream str;

	str << "[" << GetId().ReverseDomainName << ", " << GetId().Uuid << "]";
	return str.str();
}

string Subsymbol::to_string() const
{
	ostringstream str;

	str << GetSupersymbol() << "." << GetName();
	return str.str();
}

bool Symbol::GetIsInterface() const
{
	return mImpl->GetIsInterface();
}

bool Symbol::GetIsSubsymbol() const
{
	return !mImpl->GetIsInterface();
}

Interface Symbol::GetInterface() const
{
	return Interface(mImpl->mInterface.lock());
}

Interface::Interface(Id id, MajorVersion version) :
	Interface(Impl::Get(InterfaceId { move(id), version }))
{
}

Interface::Interface(shared_ptr<Impl> impl) :
	mImpl(move(impl))
{
}

Interface::~Interface()
{
}

bool Interface::operator <(const Interface& rhs) const
{
	return mImpl->mId < rhs.mImpl->mId;
}

bool Interface::operator <=(const Interface& rhs) const
{
	return mImpl->mId <= rhs.mImpl->mId;
}

bool Interface::operator >(const Interface& rhs) const
{
	return mImpl->mId > rhs.mImpl->mId;
}

bool Interface::operator >=(const Interface& rhs) const
{
	return mImpl->mId >= rhs.mImpl->mId;
}

Id Interface::GetId() const
{
	return mImpl->mId.Id;
}

MajorVersion Interface::GetVersion() const
{
	return mImpl->mId.Version;
}

Subsymbol::Subsymbol(shared_ptr<Impl> impl) :
	mImpl(move(impl))
{
}

Subsymbol::Subsymbol(Symbol supersymbol, utf8_view name) :
	mImpl(supersymbol.mImpl->Get(name))
{
}

Subsymbol::Subsymbol(Symbol supersymbol, utf8&& name) :
	mImpl(supersymbol.mImpl->Get(move(name)))
{
}

Subsymbol::~Subsymbol()
{
}

bool Subsymbol::operator <(const Subsymbol& rhs) const
{
	const auto supersymbol = GetSupersymbol();
	const auto rhsSupersymbol = rhs.GetSupersymbol();

	if (supersymbol < rhsSupersymbol)
		return true;
	else if (supersymbol > rhsSupersymbol)
		return false;
	else
		return mImpl->mName < rhs.mImpl->mName;
}

bool Subsymbol::operator >(const Subsymbol& rhs) const
{
	const auto supersymbol = GetSupersymbol();
	const auto rhsSupersymbol = rhs.GetSupersymbol();

	if (supersymbol > rhsSupersymbol)
		return true;
	else if (supersymbol < rhsSupersymbol)
		return false;
	else
		return mImpl->mName > rhs.mImpl->mName;
}

Symbol Subsymbol::GetSupersymbol() const
{
	return Symbol(mImpl->mSupersymbol);
}

utf8 Subsymbol::GetName() const
{
	return mImpl->mName;
}

Interface Subsymbol::GetInterface() const
{
	return Interface(mImpl->mInterface.lock());
}
