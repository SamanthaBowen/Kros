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

				var replyTypesCount = mX11.ReplyTypes.Count();

				if (replyTypesCount > 0)
				{
					if (replyTypesCount == 1)
						Visit(mX11.ReplyTypes.First());
					else
					{
						throw new NotImplementedException();

						/*
						foreach (var replyType in mX11.ReplyTypes)
							Visit(replyType);
						*/
					}
				}

				foreach (var member in mX11.Members)
					Visit(member);
			}

			return mCpp;
		}

		private void Visit(X11.ReplyType replyType)
		{
			var classDef = new ReplyTypeBuilder(mTranslator, replyType).Build();

			classDef.Accessibility = Cpp.Accessibility.Public;
			mCpp.AddDeclaration(classDef);
		}
	}
}
