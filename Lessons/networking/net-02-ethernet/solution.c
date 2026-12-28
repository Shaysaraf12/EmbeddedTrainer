#include <stdint.h>

#define ETHERTYPE_VLAN 0x8100

static uint16_t read16(const uint8_t *p)
{
    return (uint16_t)((p[0] << 8) | p[1]);
}

// 1 if the frame was sent to everyone (destination MAC ff:ff:ff:ff:ff:ff)
int eth_is_broadcast(const uint8_t *frame)
{
    for (int i = 0; i < 6; i++)
        if (frame[i] != 0xFF)
            return 0;
    return 1;
}

// The EtherType. If the frame has a VLAN tag, the type after the tag.
uint16_t eth_type(const uint8_t *frame)
{
    uint16_t type = read16(frame + 12);
    return type == ETHERTYPE_VLAN ? read16(frame + 16) : type;
}

// Where the payload starts: 14, or 18 when the frame has a VLAN tag
int eth_payload_offset(const uint8_t *frame)
{
    return read16(frame + 12) == ETHERTYPE_VLAN ? 18 : 14;
}

// The VLAN id (0 to 4095), or -1 if the frame has no VLAN tag
int eth_vlan_id(const uint8_t *frame)
{
    if (read16(frame + 12) != ETHERTYPE_VLAN)
        return -1;
    return read16(frame + 14) & 0x0FFF;
}
