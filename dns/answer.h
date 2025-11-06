#pragma once

#include <string>
#include <cstdint>

#include "binary.h"
#include "decoded.h"

namespace dns {
	/*
	  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	/                    NAME                       /
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	|                   ATYPE                       |
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	|                   CLASS                       |
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	|                     TTL                       |
	|                                               |
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	|                  RDLENGTH                     | <- // The length of the RDATA field.
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--|
	/                    RDATA                      /
	+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
	*/
	struct answer {
		// The domain name that was queried, in the same format as the QNAME in the questions.
		std::string name;
		// Two octets containing one of th type codes. This field specifies the meaning of the data in the RDATA field.
		uint16_t atype;
		// Two octets which specify the class of the data in the RDATA field.
		uint16_t aclass;
		// The number of seconds the results can be cached.
		uint32_t ttl;
		/*
			The data of the response. The format is dependent on the TYPE field: if the TYPE is 0x0001
			for A records, then this is the IP address (4 octets). If the type is 0x0005 for CNAMEs, then this
			is the name of the alias. If the type is 0x0002 for name servers, then this is the name of the
			server. Finally if the type is 0x000f for mail servers, the format is
			+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
			|                  PREFERENCE                   |
			+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
			/                   EXCHANGE                    /
			/                                               /
			+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
			where PREFERENCE is a 16 bit integer which specifies the preference of this mail server, and
			EXCHANGE is a domain name stored in the same format as QNAMEs. The latter two types are
			only relevant for the graduate version of this project.
		*/
		byte_array rdata;

		static decoded<answer> decode(const byte_array& data);
		static byte_array encode(const answer& answer);
	};
}
