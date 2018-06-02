using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class RequestTypeBuilder :
		StructoidBuilder
	{
		X11.RequestType mX11;

		public RequestTypeBuilder(Translator translator, X11.RequestType requestType) :
			base(translator)
		{
			mX11 = requestType;
		}

		public Cpp.ClassDefinition Build()
		{
			if (mCpp == null)
			{
				mCpp = new Cpp.ClassDefinition(mTranslator.ToCppTypeId(mX11.Name));

				mCpp.DeclareBase(new Cpp.QualifiedType("Request"));

				foreach (var member in mX11.Members)
					Visit(member);
			}

			return mCpp;
		}
	}
}
