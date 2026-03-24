/*
	Kros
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

#ifndef Kros_Aux_Media_Source_hpp
#define Kros_Aux_Media_Source_hpp

#include <memory>

#include "Node.hpp"

namespace Kros::Aux::Media
{
	//! A Node with only one SourcePin.
	class Source :
		public Node
	{
		public:
			std::shared_ptr<SourcePin> GetPin();

			std::unique_ptr<InStream> Open();

			//! \brief Connect a sink to the pin.
			void Connect(const std::shared_ptr<SinkPin> &sink);
		protected:
			Source();
		private:
			std::unique_ptr<SourcePin> mPin;

			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) = 0;
	};

	inline std::shared_ptr<SourcePin> Source::GetPin()
	{
		// aliasing shared pointer constructor
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mPin.get());
	}

	inline std::unique_ptr<InStream> Source::Open()
	{
		return GetPin()->Open();
	}

	inline void Source::Connect(const std::shared_ptr<SinkPin> &sink)
	{
		return GetPin()->Connect(sink);
	}
}

#endif
