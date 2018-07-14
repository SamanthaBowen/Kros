using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public abstract class StructoidTranslation<TX11, TCpp>
		where TX11 : X11.Structoid
        where TCpp : Cpp.IDeclaredClass
	{
		private Cpp.IDeclaredMemberFunction mRead;
		private Cpp.Parameter mReadReaderParam;
		private Cpp.Parameter mReadInParam;
		private Cpp.IDeclaredMemberFunction mWrite;
		private Cpp.Parameter mWriteWriterParam;
		private Cpp.Parameter mWriteOutParam;

		public ProtocolTranslation Protocol { get; private set; }
		public TX11 X11Type { get; private set; }
		public TCpp CppType { get; private set; }

		int mPadCount = 0;

		protected StructoidTranslation(ProtocolTranslation protocol, TX11 x11, TCpp cpp)
		{
			Protocol = protocol;
			X11Type = x11;
			CppType = cpp;
			CppType.Define();

			mRead =
				CppType.Definition.CreateFunction
				(
					"Read", true, Cpp.Accessibility.Public,
					Protocol.CppEnvironment.Void
				);
			mReadReaderParam = mRead.AddParameter("reader", Protocol.Cpp.LowProtocol.BlobReader.MakeReferenceType());
			mReadInParam = mRead.AddParameter("in", CppType.MakeReferenceType());

			mRead.Define();

			mWrite =
				CppType.Definition.CreateFunction
				(
					"Write", true, Cpp.Accessibility.Public,
					Protocol.CppEnvironment.Void
				);
			mWriteWriterParam = mWrite.AddParameter("writer", Protocol.Cpp.LowProtocol.BlobWriter.MakeReferenceType());
			mWriteOutParam = mWrite.AddParameter("out", CppType.MakeConstRefType());

			mWrite.Define();
		}

		protected int GenerateNewPadNumber()
		{
			return mPadCount++;
		}

		protected void Translate(X11.Member member)
		{
			Translate(member, false);

			// TODO: Translate to C++ Member Variable and C++ Read/Write Statements
		}

		private void Translate(X11.Member member, bool optional)
		{
			if (member is X11.ExpressedField)
				Translate((X11.ExpressedField)member, optional);
			else if (member is X11.Field)
				Translate((X11.Field)member, optional);
			else if (member is X11.List)
				Translate((X11.List)member, optional);
			else if (member is X11.Pad)
				Translate((X11.Pad)member);
			else if (member is X11.Switch)
				Translate((X11.Switch)member, optional);
			else
				throw new NotSupportedException();
		}

		private void Translate(X11.ExpressedField field, bool optional)
		{
			// TODO: Might require manual intervention.

			Cpp.IType type = Protocol.ToCpp(field.Type);

			if (optional)
				type = Protocol.CppEnvironment.StdOptional.MakeInstance(type);

			CppType.Definition.CreateVariable(Protocol.GetCppPrivateFieldId(field.Name), type);
		}

		private void Translate(X11.Field field, bool optional)
		{
			if (optional)
				throw new NotImplementedException();

			var fieldTypeTranslation = Protocol.GetTranslation(field.Type);

			if (field.AltEnum != null)
				throw new NotImplementedException();

			if ((field.Enum != null) || (field.Mask != null))
			{

			}

			CppType.Definition.CreateVariable(Protocol.GetCppPrivateFieldId(field.Name), fieldTypeTranslation.CppType);

			mRead.Definition.Body.AddStatement(fieldTypeTranslation.MakeReadStatement(mReadReaderParam.Refer(), mReadInParam.Refer()));
			mWrite.Definition.Body.AddStatement(fieldTypeTranslation.MakeWriteStatement(mWriteWriterParam.Refer(), mWriteOutParam.Refer()));
		}

		private void Translate(X11.List list, bool optional)
		{
			Cpp.IType type;
			int count;

			if ((list.Count != null) && (list.Count.TryEvaluate(out count)))
				type = Protocol.ToCpp(list.ElementType).MakeArrayType(count);
			else
				type = Protocol.GetCppType(list);

			if (optional)
				type = Protocol.CppEnvironment.StdOptional.MakeInstance(type);

			CppType.Definition.CreateVariable(Protocol.GetCppPrivateFieldId(list.Name), type);
		}

		protected virtual void Translate(X11.Pad pad)
		{
			if (pad.Size.HasValue)
				CppType.Definition.CreateVariable("mPad" + GenerateNewPadNumber(), Protocol.CppEnvironment.UInt8.MakeArrayType(pad.Size.Value));
			else if (pad.Align.HasValue)
			{
				// TODO: For serialization.
			}
			else
				throw new NotSupportedException();
		}

		private void Translate(X11.Switch switch_, bool optional)
		{
			if (optional)
				throw new NotSupportedException("Can't have Switch within Switch.");

			foreach (var case_ in switch_.Cases)
				Translate(case_.Member, true);
		}
	}
}
