using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberClassDeclaration :
		ClassDeclaration<IClassDeclaration>, IMemberDeclaration
	{
		public Accessibility Accessibility { get; set; }

		internal MemberClassDeclaration(IClassDeclaration parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier, classType)
		{
			Accessibility = accessibility;
		}
	}
}
