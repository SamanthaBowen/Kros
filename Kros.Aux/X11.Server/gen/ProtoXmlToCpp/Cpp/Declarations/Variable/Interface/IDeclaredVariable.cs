using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IDeclaredVariable :
		IVariableDeclaration, IVariable
	{
		new IType Type { get; }
	}
}
