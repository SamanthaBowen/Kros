using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class VariableDefinition
	{
		IVariableDeclaration mDeclaration;

		internal VariableDefinition(IVariableDeclaration declaration)
		{
			mDeclaration = declaration;
		}
	}
}
