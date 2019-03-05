#ifndef Unicorn_Aux_Media_SimpleCodec_hpp
#define Unicorn_Aux_Media_SimpleCodec_hpp

#include <atomic>
#include <thread>

#include "Filter.hpp"
#include "StreamFormat.hpp"
#include "EndOfStream.hpp"
#include "FormatChange.hpp"

namespace Unicorn::Aux::Media
{
	template <typename TInputMessage, typename TOutputMessage>
	class SimpleCodec :
		public Filter
	{
		public:
			virtual ~SimpleCodec();

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const = 0;

			virtual Utils::poly_flyweight<typename TOutputMessage::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<typename TInputMessage::Format> &inputFormat
			) const = 0;
		protected:
			virtual void ConvertImpl(const TInputMessage &in, TOutputMessage &out) const = 0;
		private:
			std::atomic_bool mContinueStreaming;
			std::thread mThread;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override final;
			void HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output);
	};

	template <typename TInputMessage, typename TOutputMessage>
	SimpleCodec<TInputMessage, TOutputMessage>::~SimpleCodec()
	{
		mContinueStreaming = false;

		if (mThread.joinable())
			mThread.join();
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
	{
		mContinueStreaming = true;
		mThread = std::thread(&SimpleCodec::HandleThread, this, std::move(input), std::move(output));
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
	{
		while (mContinueStreaming)
		{
			input->TryReadAny
			(
				[this, &output](const Message &in)
				{
					if (const auto inC = dynamic_cast<const TInputMessage *>(&in))
					{
						const auto &inFormat = inC->GetFormat();

						output->Write<TInputMessage>
						(
							GetConvertedFormat(inFormat),
							[this, inC](TInputMessage &out)
							{
								out.SetMediaTimestampInfo(inC->GetMediaTimestampInfo());
								out.SetTargetOutputTimestamp(inC->GetTargetOutputTimestamp());
								ConvertImpl(*inC, out);
							}
						);
					}
					else if (const auto inF = dynamic_cast<const FormatChange *>(&in))
					{
						output->Write<FormatChange>
						(
							FormatChange::Format(),
							[this, inF](FormatChange &out)
							{
								out.SetMediaTimestampInfo(inF->GetMediaTimestampInfo());
								out.SetTargetOutputTimestamp(inF->GetTargetOutputTimestamp());
								out.SetStreamFormat(GetConvertedFormat(inF->GetStreamFormat()));
							}
						);
					}
					else if (const auto eos = dynamic_cast<const EndOfStream *>(&in))
					{
						output->Write<EndOfStream>
						(
							EndOfStream::Format(),
							[eos](EndOfStream &out)
							{
								out = *eos;
							}
						);

						mContinueStreaming = false;
					}
					else
						throw std::logic_error("Message type not supported by Simple Codecs.");
				}
			);
		}
	}
}

#endif
