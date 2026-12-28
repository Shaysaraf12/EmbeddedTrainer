#include <stdint.h>

// The one's complement checksum of len bytes (len is even), as IP computes it
uint16_t ip_checksum(const uint8_t *data, int len)
{
    // TODO
    return 0;
}

// The header length in bytes: IHL times 4
int ipv4_header_len(const uint8_t *hdr)
{
    // TODO
    return 0;
}

// 1 if this is a valid IPv4 header: version 4, IHL at least 5, the whole header
// fits in len bytes, and the checksum is right. Otherwise 0.
int ipv4_valid(const uint8_t *hdr, int len)
{
    // TODO
    return 0;
}

// The source address as a 32-bit number, for example 192.168.0.1 -> 0xC0A80001
uint32_t ipv4_src(const uint8_t *hdr)
{
    // TODO
    return 0;
}
