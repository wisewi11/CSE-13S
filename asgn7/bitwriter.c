#include "bitwriter.h"
struct Bitwriter{
	FILE *underlying_stream;
	uint8_t byte;
	uint8_t bit_position;
};


