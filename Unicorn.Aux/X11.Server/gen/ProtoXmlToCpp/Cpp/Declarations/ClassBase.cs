using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassBase
	{
		public Accessibility Accessibility { get; set; }
		public IType Type { get; set; }

		public ClassBase(IType type, Accessibility accessibility)
		{
			Accessibility = accessibility;
			Type = type;
		}
	}
}
