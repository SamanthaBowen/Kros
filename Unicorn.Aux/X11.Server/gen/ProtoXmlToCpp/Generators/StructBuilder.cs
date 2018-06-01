using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class StructBuilder
	{
		Translator mTranslator;
		X11.Struct mX11;
		Cpp.ClassDefinition mCpp;

		public StructBuilder(Translator translator, X11.Struct struct_)
		{
			mTranslator = translator;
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

		private void Visit(X11.Member member)
		{
			if (member is X11.ExpressedField)
				throw new NotImplementedException();
			else if (member is X11.Field)
				Visit((X11.Field)member);
			else if (member is X11.List)
				Visit((X11.List)member);
			else if (member is X11.Pad)
				Visit((X11.Pad)member);
			else if (member is X11.Switch)
				throw new NotImplementedException();
			else
				throw new NotSupportedException();
		}

		private void Visit(X11.Field field)
		{
			mCpp.DeclareVariable(mTranslator.ToCppPublicFieldId(field.Name), mTranslator.ToCppType(field.Type));
		}

		private void Visit(X11.List list)
		{
			Cpp.Type elementType = mTranslator.ToCppType(list.ElementType);
			Cpp.Type type;
			int count;

			if (list.Count.TryEvaluate(out count))
				type = elementType.MakeArrayType(count);
			else
				type = mTranslator.Environment.StdVector.TemplateInstance(elementType);

			mCpp.DeclareVariable(mTranslator.ToCppPublicFieldId(list.Name), type);
		}

		private void Visit(X11.Pad pad)
		{
		}
	}
}
