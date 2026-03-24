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

#ifndef Kros_Aux_Media_Video_Nodes_DynamicTee_hpp
#define Kros_Aux_Media_Video_Nodes_DynamicTee_hpp

#include <mutex>

#include "Kros/Aux/Media/Node.hpp"
#include "Kros/Aux/Media/Sink.hpp"
#include "Kros/Aux/Media/Source.hpp"
#include "Kros/Aux/Media/StreamFormat.hpp"

namespace Kros::Aux::Media::Nodes
{
	/*!
		\brief A Node that duplicates the Messages it receives across multiple outputs.

		Unlike Tee, outputs can be added even after the processing of Messages has started.
	*/
	class DynamicTee :
		public Node
	{
		public:
			DynamicTee();

			std::shared_ptr<SinkPin> GetSinkPin();
			std::unique_ptr<SourcePin> CreateSourcePin();

			//! \brief Connect a source to this node's sink pin.
			DynamicTee &Connect(Source &source);

			//! \brief Connect a source to this node's sink pin.
			DynamicTee &Connect(const std::shared_ptr<SourcePin> &source);
		private:
			std::unique_ptr<SinkPin> mSink;

			std::mutex mStreamMutexes;
			std::unique_ptr<InStream> mInput;
			std::vector<std::unique_ptr<OutStream>> mOutputs;

			void ConnectImpl(const std::shared_ptr<SourcePin> &source);

			void HandleOpenWrite(std::unique_ptr<InStream> stream);
			void HandleOpenRead(std::unique_ptr<OutStream> stream);

			void Consume(Utils::poly_any<Message> in);
	};

	inline std::shared_ptr<SinkPin> DynamicTee::GetSinkPin()
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SinkPin>(weak_from_this().lock(), mSink.get());
	}

	inline DynamicTee &DynamicTee::Connect(Source &source)
	{
		return Connect(source.GetPin());
	}

	inline DynamicTee &DynamicTee::Connect(const std::shared_ptr<SourcePin> &source)
	{
		ConnectImpl(source);
		return *this;
	}
}

#endif
