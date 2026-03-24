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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberVariableDeclaration :
		VariableDeclaration<IClassDeclaration>, IMemberVariableDeclaration
	{
		private bool mIsStatic;

		public Accessibility Accessibility { get; set; }

		public bool IsStatic
		{
			get
			{
				return mIsStatic;
			}
			set
			{
				if ((value == false) && (mDefinition != null))
					throw new InvalidOperationException("Non-Static Member Variables cannot have a definition.");

				mIsStatic = value;
			}
		}

		public VariableDefinition Definition
		{
			get
			{
				return mDefinition;
			}
		}

		internal MemberVariableDeclaration(IClassDeclaration parent, Identifier identifier, IType type, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, type)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}

		public new VariableDefinition Define()
		{
			if (!mIsStatic)
				throw new InvalidOperationException("Non-Static Member Variables cannot have a definition.");

			return base.Define();
		}
	}
}
