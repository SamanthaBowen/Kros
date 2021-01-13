using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	/// <summary>
	/// Represents a C++ scope that governs what C++ meta objects are availible 
	/// and how qualitifed their names have to be.
	/// </summary>
	public interface IScope
	{
		bool IsUsing(INameable nameable);
	}
}
