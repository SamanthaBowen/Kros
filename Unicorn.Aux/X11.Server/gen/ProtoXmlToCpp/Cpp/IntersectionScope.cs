using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class IntersectionScope :
		IScope
	{
		private List<IScope> mScopes;

		public IntersectionScope(params IScope[] scopes)
		{
			mScopes = new List<IScope>(scopes);
		}

		public bool IsUsing(INameable nameable)
		{
			foreach (var scope in mScopes)
			{
				if (scope.IsUsing(nameable))
					return true;
			}

			return false;
		}
	}
}
