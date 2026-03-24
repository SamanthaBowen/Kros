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
using System.Globalization;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class LocalScopeStatement :
		Statement, ILocalScope
	{
		private uint mId;
		private HashSet<INameable> mDeclarations = new HashSet<INameable>();
		private uint mNextInnerId = 0;

		public INameableScope Parent { get; private set; }

		internal LocalScopeStatement(INameableScope parent, uint id)
		{
			Parent = parent;
			mId = id;
		}

		public string GetName(IScope scope = null)
		{
			if ((scope != null) && scope.IsUsing(Parent))
				return mId.ToString(CultureInfo.InvariantCulture);
			else if (Parent != null)
				return Parent.GetName(scope) + "::" + mId.ToString(CultureInfo.InvariantCulture);
			else
				return mId.ToString(CultureInfo.InvariantCulture);
		}

		public bool IsUsing(INameable nameable)
		{
			if (mDeclarations.Contains(nameable))
				return true;
			else if (Parent != null)
				return Parent.IsUsing(nameable);
			else
				return false;
		}

		internal void AddDeclaration(ILocalDeclaration declaration)
		{
			mDeclarations.Add(declaration);
		}

		internal uint GenerateNextInnerId()
		{
			return mNextInnerId++;
		}
	}
}
