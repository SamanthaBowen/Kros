using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	/// <summary>
	/// Represents a C++ meta object that has a scope, either in terms of 
	/// availibility or in terms of naming.
	/// </summary>
	public interface IScoped<out TScope> :
		INameable
		where TScope : IScope
	{
		TScope Parent { get; }
	}
}
