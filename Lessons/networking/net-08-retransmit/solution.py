class Sender:
    def __init__(self, rto=1.0):
        self.base_rto = rto
        self.rto = rto
        self.unacked = []    # (seq, length) of every segment sent and not yet acknowledged, oldest first
        self.last_ack = None
        self.dup_acks = 0

    def send(self, seq, length):
        """A segment was sent."""
        self.unacked.append((seq, length))

    def on_ack(self, ack):
        """An ACK arrived. Return the seq to send again (on the third duplicate ACK), or None."""
        if ack == self.last_ack and self.unacked:
            self.dup_acks += 1
            return self.unacked[0][0] if self.dup_acks == 3 else None
        self.last_ack = ack
        self.dup_acks = 0
        self.rto = self.base_rto
        self.unacked = [(seq, length) for seq, length in self.unacked if seq + length > ack]
        return None

    def on_timeout(self):
        """The RTO ran out. Double it (up to 60) and return the oldest unacknowledged seq, or None."""
        if not self.unacked:
            return None
        self.rto = min(self.rto * 2, 60.0)
        return self.unacked[0][0]

    def in_flight(self):
        """How many bytes were sent and not yet acknowledged."""
        return sum(length for _, length in self.unacked)
