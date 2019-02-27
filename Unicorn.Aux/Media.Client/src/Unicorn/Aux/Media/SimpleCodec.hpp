#ifndef Unicorn_Aux_Media_SimpleCodec_hpp
#define Unicorn_Aux_Media_SimpleCodec_hpp

#include <atomic>
#include <thread>

#include "Sink.hpp"
#include "Source.hpp"
#include "StreamFormat.hpp"
#include "EndOfStream.hpp"
#include "FormatChange.hpp"

namespace Unicorn::Aux::Media
{
	template <typename TInputMessage, typename TOutputMessage>
	class SimpleCodec :
		public Sink, public Source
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

			template <typename... TArgs>
			std::unique_ptr<InStream> OpenRead(std::unique_ptr<InStream> innerStream, TArgs&&... args);
		protected:
			virtual void ConvertImpl(const TInputMessage &in, TOutputMessage &out) const = 0;
		private:
			std::unique_ptr<InStream> mInput;
			std::unique_ptr<OutStream> mOutput;

			std::atomic_bool mContinueStreaming;
			std::thread mThread;

			virtual void HandleOpenWrite(std::unique_ptr<InStream> stream) override final;
			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override final;

			void TryBeginStreaming();
			void HandleStreaming();
	};

	template <typename TInputMessage, typename TOutputMessage>
	SimpleCodec<TInputMessage, TOutputMessage>::~SimpleCodec()
	{
		mContinueStreaming = false;

		if (mThread.joinable())
			mThread.join();
	}

	template <typename TInputMessage, typename TOutputMessage>
	template <typename... TArgs>
	std::unique_ptr<InStream> SimpleCodec<TInputMessage, TOutputMessage>::OpenRead(std::unique_ptr<InStream> innerStream, TArgs&&... args)
	{
		AddInput(std::move(innerStream));
		return Source::OpenRead(std::forward<TArgs>(args)...);
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::HandleOpenWrite(std::unique_ptr<InStream> stream)
	{
		if (mInput)
			throw std::logic_error("Codec already has input.");

		mInput = std::move(stream);
		TryBeginStreaming();
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::HandleOpenRead(std::unique_ptr<OutStream> stream)
	{
		if (mOutput)
			throw std::logic_error("Codec already has output.");

		mOutput = std::move(stream);
		TryBeginStreaming();
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::TryBeginStreaming()
	{
		if (mInput and mOutput)
		{
			mContinueStreaming = true;
			mThread = std::thread(&SimpleCodec::HandleStreaming, this);
		}
	}

	template <typename TInputMessage, typename TOutputMessage>
	void SimpleCodec<TInputMessage, TOutputMessage>::HandleStreaming()
	{
		while (mContinueStreaming)
		{
			mInput->TryReadAny
			(
				[this](const Message &in)
				{
					if (const auto inC = dynamic_cast<const TInputMessage *>(&in))
					{
						const auto &inFormat = inC->GetFormat();

						mOutput->Write<TInputMessage>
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
						mOutput->Write<FormatChange>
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
						mOutput->Write<EndOfStream>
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
