/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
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
				type = Protocol.Cpp.KrosAuxX11.ProtocolAlternative.MakeInstance(class_, enum_);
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

		public void AppendReadStatements(Body body, Expression server, Expression blobReader, Expression inStructRef)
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

				mIntermediateTranslation.AppendReadStatements(body, server, blobReader, localIntermediate.Refer());

				body.AddStatement(memberReference.MakeAssign(mCppMember.Type.Construct(localIntermediate.Refer())));
			}
			else
				mIntermediateTranslation.AppendReadStatements(body, server, blobReader, memberReference);
		}

		public void AppendWriteStatements(Body body, Expression server, Expression blobWriter, Expression outStructValue)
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
				var intermediateExpr = mIntermediateTranslation.CppType.Construct(memberReference);

				mIntermediateTranslation.AppendWriteStatements(body, server, blobWriter,intermediateExpr);
			}
			else
				mIntermediateTranslation.AppendWriteStatements(body, server, blobWriter, memberReference);
		}
	}
}
