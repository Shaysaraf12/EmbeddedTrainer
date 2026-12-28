def parse(line):
    """Turn one trace line into a dict with these keys:
    time (float), src and dst ('10.0.0.1.5000'), flags ('P.'),
    seq (the first byte, or None), ack (or None) and length (int)."""
    # TODO
    return {}


def retransmissions(lines):
    """The seq of every data segment (length > 0) that the same source already sent, in order."""
    # TODO
    return []


def dup_acks(lines):
    """How many pure ACKs (length 0, flags '.') repeat the ack of the previous pure ACK from the same source."""
    # TODO
    return 0


def first_reset(lines):
    """The time of the first segment with an R flag, or None."""
    # TODO
    return None
