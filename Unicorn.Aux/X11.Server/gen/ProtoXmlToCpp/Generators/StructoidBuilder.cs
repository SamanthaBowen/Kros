using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public abstract class StructoidBuilder
	{
		protected Translator mTranslator;
		protected Cpp.ClassDefinition mCpp;
		int mPadCount = 0;

		public StructoidBuilder(Translator translator)
		{
			mTranslator = translator;
		}

		protected void Visit(X11.Member member)
		{
			Visit(member, false);
		}

		private void Visit(X11.Member member, bool optional)
		{
			if (member is X11.ExpressedField)
				Visit((X11.ExpressedField)member);
			else if (member is X11.Field)
				Visit((X11.Field)member, optional);
			else if (member is X11.List)
				Visit((X11.List)member, optional);
			else if (member is X11.Pad)
				Visit((X11.Pad)member);
			else if (member is X11.Switch)
				Visit((X11.Switch)member, optional);
			else
				throw new NotSupportedException();
		}

		private void Visit(X11.ExpressedField field)
		{
		}

		private void Visit(X11.Field field, bool optional)
		{
			Cpp.Type type = mTranslator.ToCppType(field.Type);

			if (optional)
				type = mTranslator.Environment.StdOptional.TemplateInstance(type);

			mCpp.DeclareVariable(mTranslator.ToCppPrivateFieldId(field.Name), type);
		}

		private void Visit(X11.List list, bool optional)
		{
			Cpp.Type elementType = mTranslator.ToCppType(list.ElementType);
			Cpp.Type type;
			int count;

			if ((list.Count != null) && (list.Count.TryEvaluate(out count)))
				type = elementType.MakeArrayType(count);
			else
				type = mTranslator.Environment.StdVector.TemplateInstance(elementType);

			if (optional)
				type = mTranslator.Environment.StdOptional.TemplateInstance(type);

			mCpp.DeclareVariable(mTranslator.ToCppPrivateFieldId(list.Name), type);
		}

		private void Visit(X11.Pad pad)
		{
			if (!pad.Size.HasValue)
				throw new NotImplementedException();

			mCpp.DeclareVariable("mPad" + mPadCount++, mTranslator.Environment.Uint8.MakeArrayType(pad.Size.Value));
		}

		private void Visit(X11.Switch switch_, bool optional)
		{
			if (optional)
				throw new NotSupportedException("Can't have Switch within Switch.");

			foreach (var case_ in switch_.Cases)
				Visit(case_.Member, true);
		}
	}
}
