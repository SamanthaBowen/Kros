using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class VariableDefinition
	{
		Variable mDeclaration;

		internal VariableDefinition(Variable declaration)
		{
			mDeclaration = declaration;
		}
	}
}
