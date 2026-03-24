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

#ifndef Kros_Aux_Media_SimpleConverter_hpp
#define Kros_Aux_Media_SimpleConverter_hpp

#include <atomic>
#include <functional>
#include <thread>

#include "Filter.hpp"
#include "StreamFormat.hpp"
#include "Control/EndOfStream.hpp"
#include "Control/FormatChange.hpp"

namespace Kros::Aux::Media
{
	/*!
		\brief A simple implementation of Filter to convert messages from one message type to another.

		\tparam TInputMessage Source message type.
		\tparam TOutputMesage Destination message type.
	*/
	template <typename TInputMessage, typename TOutputMessage>
	class SimpleConverter :
		public Filter
	{
		public:
			virtual ~SimpleConverter();

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const = 0;

			virtual Utils::poly_flyweight<typename TOutputMessage::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<typename TInputMessage::Format> &inputFormat
			) const = 0;
		protected:
			virtual void HandleFormatChange(const Control::FormatChange &formatChange) {}
			virtual void Convert(TInputMessage &&in, TOutputMessage &out) = 0;
		private:
			std::atomic_bool mContinueStreaming;
			std::thread mThread;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override final;
			void HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output);

			void Consume(Utils::poly_any<Message> in, OutStream &output);
	};

	template <typename TInputMessage, typename TOutputMessage>
	SimpleConverter<TInputMessage, TOutputMessage>::~SimpleConverter()
	{
		mContinueStreaming = false;

		if (mThread.joinable())
			mThread.join();
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleConverter<TInputMessage, TOutputMessage>::HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
	{
		mContinueStreaming = true;

		// This involves a silly hack to allow the function object to be copyable.
		input->SetConsumerForAll
		(
			[this, output { std::shared_ptr<OutStream>(output.release()) }](auto message)
			{
				Consume(std::move(message), *output);
			}
		);

		//mThread = std::thread(&SimpleConverter::HandleThread, this, std::move(input), std::move(output));
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleConverter<TInputMessage, TOutputMessage>::HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
	{
		while (mContinueStreaming)
			Consume(input->Read(), *output);
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleConverter<TInputMessage, TOutputMessage>::Consume(Utils::poly_any<Message> in, OutStream &output)
	{
		if (auto inConvertable = dynamic_cast<TInputMessage *>(&*in))
		{
			TOutputMessage out(GetConvertedFormat(inConvertable->GetFormat()));

			out.SetMediaTimestampInfo(inConvertable->GetMediaTimestampInfo());
			out.SetTargetOutputTimestamp(inConvertable->GetTargetOutputTimestamp());
			Convert(std::move(*inConvertable), out);

			output.Write(std::move(out));
		}
		else if (const auto inFormatChange = dynamic_cast<const Control::FormatChange *>(&*in))
		{
			Control::FormatChange out;

			out.SetMediaTimestampInfo(inFormatChange->GetMediaTimestampInfo());
			out.SetTargetOutputTimestamp(inFormatChange->GetTargetOutputTimestamp());
			out.SetStreamFormat(GetConvertedFormat(inFormatChange->GetStreamFormat()));
			HandleFormatChange(out);

			output.Write(std::move(out));
		}
		else if (const auto eos = dynamic_cast<const Control::EndOfStream *>(&*in))
			output.Write(*eos);
		else
			throw std::logic_error("Message type not supported by Simple Codecs.");
	}
}

#endif
