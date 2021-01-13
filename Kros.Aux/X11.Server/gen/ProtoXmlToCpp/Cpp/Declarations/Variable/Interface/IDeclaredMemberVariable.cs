using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredMemberVariable :
		IDeclaredVariable, IMemberVariableDeclaration, IMemberVariable
	{
		new bool IsStatic { get; }
	}
}
