using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ClassBase
	{
		public Accessibility Accessibility { get; set; }
		public IClass Type { get; set; }

		public ClassBase(IClass type, Accessibility accessibility)
		{
			Accessibility = accessibility;
			Type = type;
		}
	}
}
