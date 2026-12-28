#include <stdint.h>

// The one's complement checksum of len bytes (len is even), as IP computes it
uint16_t ip_checksum(const uint8_t *data, int len)
{
    uint32_t sum = 0;
    for (int i = 0; i + 1 < len; i += 2)
        sum += (uint32_t)((data[i] << 8) | data[i + 1]);
    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);
    return (uint16_t)~sum;
}

// The header length in bytes: IHL times 4
int ipv4_header_len(const uint8_t *hdr)
{
    return (hdr[0] & 0x0F) * 4;
}

// 1 if this is a valid IPv4 header: version 4, IHL at least 5, the whole header
// fits in len bytes, and the checksum is right. Otherwise 0.
int ipv4_valid(const uint8_t *hdr, int len)
{
    if (len < 20 || (hdr[0] >> 4) != 4)
        return 0;
    int hlen = ipv4_header_len(hdr);
    if (hlen < 20 || hlen > len)
        return 0;
    return ip_checksum(hdr, hlen) == 0;
}

// The source address as a 32-bit number, for example 192.168.0.1 -> 0xC0A80001
uint32_t ipv4_src(const uint8_t *hdr)
{
    return ((uint32_t)hdr[12] << 24) | ((uint32_t)hdr[13] << 16) | ((uint32_t)hdr[14] << 8) | hdr[15];
}
