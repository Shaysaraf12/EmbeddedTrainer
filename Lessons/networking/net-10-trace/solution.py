def parse(line):
    """Turn one trace line into a dict with these keys:
    time (float), src and dst ('10.0.0.1.5000'), flags ('P.'),
    seq (the first byte, or None), ack (or None) and length (int)."""
    head, rest = line.split(": ", 1)
    time, _, src, _, dst = head.split()
    fields = {}
    for part in rest.split(", "):
        key, _, value = part.partition(" ")
        fields[key] = value
    seq = fields.get("seq")
    return {
        "time": float(time),
        "src": src,
        "dst": dst,
        "flags": fields["Flags"].strip("[]"),
        "seq": int(seq.split(":")[0]) if seq else None,
        "ack": int(fields["ack"]) if "ack" in fields else None,
        "length": int(fields.get("length", 0)),
    }


def retransmissions(lines):
    """The seq of every data segment (length > 0) that the same source already sent, in order."""
    seen, again = set(), []
    for p in map(parse, lines):
        if p["length"] > 0:
            key = (p["src"], p["seq"])
            if key in seen:
                again.append(p["seq"])
            seen.add(key)
    return again


def dup_acks(lines):
    """How many pure ACKs (length 0, flags '.') repeat the ack of the previous pure ACK from the same source."""
    last, count = {}, 0
    for p in map(parse, lines):
        if p["length"] == 0 and p["flags"] == ".":
            if last.get(p["src"]) == p["ack"]:
                count += 1
            last[p["src"]] = p["ack"]
    return count


def first_reset(lines):
    """The time of the first segment with an R flag, or None."""
    for p in map(parse, lines):
        if "R" in p["flags"]:
            return p["time"]
    return None
