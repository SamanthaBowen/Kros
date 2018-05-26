using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class Statement
	{
		public sealed override string ToString()
		{
			return ToString(0);
		}

		public abstract string ToString(int indent);
	}
}
