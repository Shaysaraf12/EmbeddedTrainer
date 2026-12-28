#include <stdint.h>

#define ETHERTYPE_VLAN 0x8100

// 1 if the frame was sent to everyone (destination MAC ff:ff:ff:ff:ff:ff)
int eth_is_broadcast(const uint8_t *frame)
{
    // TODO
    return 0;
}

// The EtherType. If the frame has a VLAN tag, the type after the tag.
uint16_t eth_type(const uint8_t *frame)
{
    // TODO
    return 0;
}

// Where the payload starts: 14, or 18 when the frame has a VLAN tag
int eth_payload_offset(const uint8_t *frame)
{
    // TODO
    return 0;
}

// The VLAN id (0 to 4095), or -1 if the frame has no VLAN tag
int eth_vlan_id(const uint8_t *frame)
{
    // TODO
    return 0;
}
