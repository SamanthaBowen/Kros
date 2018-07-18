using System;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class FieldTranslation :
		IDataMemberTranslation<X11.Field>
	{
		private IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> mStructoid;
		private Cpp.IDeclaredMemberVariable mCppMember;
		private bool mInSwitch;
		private IDataTypeTranslation<X11.IType, Cpp.IType> mIntermediateTranslation;

		public ProtocolTranslation Protocol
		{
			get
			{
				return mStructoid.Protocol;
			}
		}

		public X11.Field X11Member { get; private set; }

		X11.Member IDataMemberTranslation.X11Member => X11Member;

		private bool IsEnumOrMask
		{
			get
			{
				return (X11Member.Enum != null) || (X11Member.Mask != null);
			}
		}

		public FieldTranslation(IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> structoid, X11.Field x11, bool inSwitch = false)
		{
			mStructoid = structoid;
			X11Member = x11;
			mInSwitch = inSwitch;

			if (X11Member.Type == Protocol.X11.TypesByName["ClientMessageData"])
				mIntermediateTranslation = new ClientMessageDataTranslation(Protocol, structoid.CppType.GetVariable("mFormat").Refer());
			else
				mIntermediateTranslation = Protocol.GetTranslation(X11Member.Type);

			GenerateCppMember();
		}

		private void GenerateCppMember()
		{
			Cpp.Identifier identifier = mStructoid.Protocol.GetCppPrivateFieldId(X11Member.Name);
			Cpp.IType type;

			if (X11Member.AltEnum != null)
			{
				if (IsEnumOrMask)
					throw new NotSupportedException();

				var class_ = Protocol.ToCpp(X11Member.Type);
				var enum_ = Protocol.ToCpp(X11Member.AltEnum);
				type = Protocol.Cpp.UnicornAuxX11.ProtocolAlternative.MakeInstance(class_, enum_);
			}
			else if (X11Member.Enum != null)
				type = mStructoid.Protocol.ToCpp(X11Member.Enum);
			else if (X11Member.Mask != null)
				type = mStructoid.Protocol.ToCpp(X11Member.Mask);
			else
				type = mIntermediateTranslation.CppType;

			if (mInSwitch)
				type = Protocol.CppEnvironment.StdOptional.MakeInstance(type);

			mCppMember = mStructoid.CppType.Definition.CreateVariable(identifier, type);
		}

		public void AppendReadStatements(Body body, Expression blobReader, Expression inStructRef)
		{
			Expression memberReference = mCppMember.Refer();

			if (mInSwitch)
				memberReference = memberReference.MakeDereference();

			if (X11Member.AltEnum != null)
			{
				// TODO: Implement
				body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
			}
			else if (IsEnumOrMask)
			{
				var localIntermediate = body.AddDeclareVariable(Protocol.GetCppLocalId(X11Member.Name), mIntermediateTranslation.CppType).Declaration;

				mIntermediateTranslation.AppendReadStatements(body, blobReader, localIntermediate.Refer());
				body.AddStatement(memberReference.MakeAssign(mCppMember.Type.Construct(localIntermediate.Refer())));
			}
			else
				mIntermediateTranslation.AppendReadStatements(body, blobReader, memberReference);
		}

		public void AppendWriteStatements(Body body, Expression blobWriter, Expression outStructValue)
		{
			Expression memberReference = mCppMember.Refer();

			if (mInSwitch)
				memberReference = memberReference.MakeDereference();

			if (X11Member.AltEnum != null)
			{
				// TODO: Implement
				body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
			}
			else if (IsEnumOrMask)
			{
				var localIntermediate = body.AddDeclareVariable(Protocol.GetCppLocalId(X11Member.Name), mIntermediateTranslation.CppType).Declaration;

				body.AddStatement(localIntermediate.Refer().MakeAssign(localIntermediate.Type.Construct(memberReference)));
				mIntermediateTranslation.AppendWriteStatements(body, blobWriter, localIntermediate.Refer());
			}
			else
				mIntermediateTranslation.AppendWriteStatements(body, blobWriter, memberReference);
		}
	}
}
