using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredMemberFunction :
		IDeclaredMemberFunctionOverload, IDeclaredFunction, IMemberFunction
	{
		new Identifier Identifier { get; }
	}
}
