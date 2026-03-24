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

#include <algorithm>
#include <iostream>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>

#ifdef USE_BOTAN
#include <botan/bcrypt.h>
#include <botan/auto_rng.h>
#include <botan/secmem.h>
#endif

#include "Kros/InternalTools/RemoteSkeleton/Pose.hpp"
#include "Kros/InternalTools/RemoteSkeleton/Frame.hpp"

#include "LeapMotionV2.hpp"
#include "Stream.hpp"

using namespace std;
using namespace boost::asio;
using namespace Kros::InternalTools::RemoteSkeleton;

#ifdef USE_BOTAN
using namespace Botan;

template <typename CharT, typename Traits = char_traits<CharT>>
using secure_basic_string = basic_string<CharT, Traits, secure_allocator<CharT>>;

using secure_string = secure_basic_string<char>;

string Hash(const string &passphrase)
{
	AutoSeeded_RNG rng;

	return generate_bcrypt(passphrase, rng);
}

bool CheckString(const string &passphraseAttempt, const string &passphraseHashed)
{
	return check_bcrypt(ReadString(stream), passwordHashed);
}
#else

#ifdef MVSC
#warning "When Botan is not used, passphrase is definately stored in memory plaintext."
#endif

const string &Hash(const string &passphrase)
{
	return passphrase;
}

bool CheckString(const string &passphraseAttempt, const string &passphraseHashed)
{
	return passphraseAttempt == passphraseHashed;
}
#endif

template <typename Stream>
void HandleStream(Stream &stream, const string &passwordHashed)
{
	LeapMotionV2 leapMotion;

	if (CheckString(ReadString(stream), passwordHashed))
	{
		cout << "Passphrase correct." << endl;
		Write(stream, "OK");
	}
	else
	{
		cout << "PASSPHRASE INCORRECT!" << endl;
		Write(stream, "NO");
		return;
	}

	try
	{
		Frame frame;

		while (ReadBool(stream))
		{
			leapMotion.Update(frame);

			stream.write_some(const_buffer(&frame, sizeof(frame)));
		}
	}
	catch (const boost::system::system_error &ex)
	{
		cout << ex.what() << endl;
		return;
	}
}

int main()
{
	cout << "Remote Skeleton Server" << endl;
	cout << "sizeof(Frame) == " << sizeof(Frame) << endl;

	/*
	string serverAddress;

	cout << "Server Address: " << flush;
	cin >> serverAddress;

	cout << "Passphrase: " << flush;
	*/

	string passphraseHashed;

	{
		string passphrase;
		//cin >> passphrase;
		passphrase = "";

		passphraseHashed = Hash(passphrase);

		// Note: This still reveals length in memory.
		fill(passphrase.begin(), passphrase.end(), '\0');
	}

	while (true)
	{
		cout << "Listening..." << endl;

		io_context ioctx;
		//ip::tcp::endpoint serverEndpoint(ip::make_address(serverAddress), 60740);
		ip::tcp::endpoint serverEndpoint(ip::address_v4::any(), 60740);
		
		/*
		ssl::context sslctx(ssl::context::method::tls);

		sslctx.set_options
		(
			ssl::context::default_workarounds |
			ssl::context::no_sslv2 | ssl::context::no_sslv3 |
			ssl::context::no_tlsv1 | ssl::context::no_tlsv1_1
		);

		sslctx.set_password_callback
		(
			[](size_t maxLength, ssl::context::password_purpose purpose)
			{
				return "NotSecure";
			}
		);

		sslctx.use_certificate_chain_file("tls/Public.crt");
		sslctx.use_private_key_file("tls/Private.key", ssl::context::pem);
		*/

		ip::tcp::acceptor acceptor(ioctx, serverEndpoint);
		//ssl::stream<ip::tcp::socket> stream(ip::tcp::socket(ioctx), sslctx);
		ip::tcp::socket stream(ioctx);
		//stream.set_verify_mode(ssl::verify_none);

		//acceptor.accept(stream.next_layer());
		acceptor.accept(stream);
		//stream.next_layer().set_option(ip::tcp::no_delay(true));
		stream.set_option(ip::tcp::no_delay(true));
		//stream.handshake(ssl::stream_base::handshake_type::server);

		HandleStream(stream, passphraseHashed);
	}

	return EXIT_SUCCESS;
}
