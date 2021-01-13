using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredMemberVariable :
		IDeclaredVariable, IMemberVariableDeclaration, IMemberVariable
	{
		new bool IsStatic { get; }
	}
}
