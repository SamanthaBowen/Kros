using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberVariableDeclaration :
		IVariableDeclaration, IMemberDeclaration
	{
		bool IsStatic { get; }
	}
}
