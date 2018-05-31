using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public partial class Generator
	{
		public Cpp.Declaration Generate(X11.Member member)
		{
			if (member is X11.ExpressedField)
				throw new NotImplementedException();
			else if (member is X11.Field)
				return Generate((X11.Field)member);
			else if (member is X11.List)
				return Generate((X11.List)member);
			else if (member is X11.Pad)
				return new Cpp.VariableDeclaration("Pad", mEnvironment.Uint8.MakeArrayType(((X11.Pad)member).Size.Value));
			else if (member is X11.Switch)
				throw new NotImplementedException();
			else
				throw new NotSupportedException();
		}

		public Cpp.Declaration Generate(X11.Field field)
		{
			return new Cpp.VariableDeclaration(field.Name, ToCppType(field.Type));
		}

		public Cpp.Declaration Generate(X11.List list)
		{
			return new Cpp.VariableDeclaration(list.Name, mEnvironment.StdVector.TemplateInstance(ToCppType(list.ElementType)));
		}
	}
}
