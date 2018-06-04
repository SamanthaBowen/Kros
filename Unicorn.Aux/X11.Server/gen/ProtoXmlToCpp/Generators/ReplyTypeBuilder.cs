using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class ReplyTypeBuilder :
		StructoidBuilder
	{
		X11.ReplyType mX11;

		public ReplyTypeBuilder(Translator translator, X11.ReplyType replyType) :
			base(translator)
		{
			mX11 = replyType;
		}

		public Cpp.ClassDefinition Build()
		{
			if (mCpp == null)
			{
				mCpp = new Cpp.ClassDefinition("Reply");

				mCpp.DeclareBase(new Cpp.QualifiedType("Reply"));

				foreach (var member in mX11.Members)
					Visit(member);
			}

			return mCpp;
		}
	}
}
