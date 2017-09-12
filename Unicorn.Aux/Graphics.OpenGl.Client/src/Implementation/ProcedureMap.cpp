#include "ProcedureMap.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

ProcedureMap::ProcedureMap()
{
}

ProcedureMap &ProcedureMap::GetInstance()
{
	static ProcedureMap gInstance;

	return gInstance;
}

void *ProcedureMap::Get(const string &name) const
{
	if (mMap.count(name) > 0)
		return mMap.at(name);
	else
		return nullptr;
}

void ProcedureMap::Add(string &&name, void *value)
{
	mMap.emplace(move(name), value);
}
