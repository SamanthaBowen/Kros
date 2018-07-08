using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclared
	{
		IScope Parent { get; }
		Identifier Identifier { get; }
	}
}
