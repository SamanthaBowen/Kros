using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IVariableDeclaration :
		IDeclaration
	{
		IType Type { get; set; }
	}
}
