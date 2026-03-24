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
using System.Collections.Generic;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class SwitchTranslation :
		IDataMemberTranslation<X11.Switch>
	{
		private IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> mStructoid;
		private List<IDataMemberTranslation> mMembers = new List<IDataMemberTranslation>();

		public ProtocolTranslation Protocol
		{
			get
			{
				return mStructoid.Protocol;
			}
		}

		public X11.Switch X11Member { get; private set; }

		X11.Member IDataMemberTranslation.X11Member => X11Member;

		public SwitchTranslation(IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> structoid, X11.Switch x11)
		{
			mStructoid = structoid;
			X11Member = x11;

			GenerateCppMembers();
		}

		private void GenerateCppMembers()
		{
			foreach (var bitCase in X11Member.Cases)
			{
				IDataMemberTranslation member;

				if (bitCase.Member is X11.Field)
					member = new FieldTranslation(mStructoid, (X11.Field)bitCase.Member, true);
				else if (bitCase.Member is X11.Switch)
					throw new NotSupportedException("Can't have Switch within Switch.");
				else
					throw new NotImplementedException();

				mMembers.Add(member);
			}
		}

		public void AppendReadStatements(Body body, Expression server, Expression blobReader, Expression inStructRef)
		{
			// TODO: Implement.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Body body, Expression server, Expression blobWriter, Expression outStructValue)
		{
			// TODO: Implement.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
