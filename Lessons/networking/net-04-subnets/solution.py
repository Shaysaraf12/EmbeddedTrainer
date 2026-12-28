def ip_to_int(text):
    """'192.168.0.1' -> 3232235521"""
    number = 0
    for part in text.split("."):
        number = (number << 8) | int(part)
    return number


def int_to_ip(number):
    """3232235521 -> '192.168.0.1'"""
    return ".".join(str((number >> shift) & 0xFF) for shift in (24, 16, 8, 0))


def _mask(prefix):
    return (0xFFFFFFFF << (32 - prefix)) & 0xFFFFFFFF


def in_subnet(ip, cidr):
    """True if ip ('10.1.2.3') is inside cidr ('10.1.0.0/16')"""
    network, prefix = cidr.split("/")
    mask = _mask(int(prefix))
    return ip_to_int(ip) & mask == ip_to_int(network) & mask


def longest_prefix_match(routes, ip):
    """routes maps a CIDR to a next hop, for example {'10.0.0.0/8': 'A'}.
    Return the next hop of the most specific route that contains ip, or None."""
    best, best_prefix = None, -1
    for cidr, hop in routes.items():
        prefix = int(cidr.split("/")[1])
        if prefix > best_prefix and in_subnet(ip, cidr):
            best, best_prefix = hop, prefix
    return best
