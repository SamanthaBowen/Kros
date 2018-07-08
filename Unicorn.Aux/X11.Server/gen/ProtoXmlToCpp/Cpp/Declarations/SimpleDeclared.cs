using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class SimpleDeclared :
		IDeclared
	{
		public IScope Parent { get; private set; }
		public Identifier Identifier { get; private set; }

		protected SimpleDeclared(IScope parent, Identifier identifier)
		{
			Parent = parent;
			Identifier = identifier;
		}
	}
}
