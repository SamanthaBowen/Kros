using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class StructBuilder :
		StructoidBuilder
	{
		X11.Struct mX11;

		public StructBuilder(Translator translator, X11.Struct struct_) :
			base(translator)
		{
			mX11 = struct_;
		}

		public Cpp.ClassDefinition Build()
		{
			if (mCpp == null)
			{
				mCpp = new Cpp.ClassDefinition(mTranslator.ToCppTypeId(mX11.Name), Cpp.ClassType.Struct);

				foreach (var member in mX11.Members)
					Visit(member);
			}

			return mCpp;
		}
	}
}
