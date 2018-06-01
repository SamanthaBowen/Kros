using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class BaseDeclaration
	{
		public Accessibility Accessibility { get; set; }
		public Type Type { get; set; }

		public BaseDeclaration(Type type, Accessibility accessibility)
		{
			Accessibility = accessibility;
			Type = type;
		}

		public override string ToString()
		{
			return Accessibility.GetKeyword() + " " + Type.ToString();
		}
	}
}
