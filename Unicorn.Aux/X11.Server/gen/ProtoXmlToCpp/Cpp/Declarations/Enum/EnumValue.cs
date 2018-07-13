using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumValue :
		IReferable
	{
		public IEnumDeclaration Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public int Value { get; set; }

		internal EnumValue(IEnumDeclaration parent, Identifier identifier, int value)
		{
			Parent = parent;
			Identifier = identifier;
			Value = value;
		}

		public string GetName(IScope scope = null)
		{
			// TODO: Use scope.

			return Parent.GetName(scope) + "::" + Identifier;
		}

		public Reference Refer()
		{
			return new Reference(this);
		}
	}
}
