using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Reference :
		Expression
	{
		public IReferable Target { get; set; }

		public Reference(IReferable target)
		{
			Target = target;
		}

		public override string ToString()
		{
			return Target.ToString();
		}
	}
}
