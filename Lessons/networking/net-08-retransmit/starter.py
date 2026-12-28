class Sender:
    def __init__(self, rto=1.0):
        self.base_rto = rto
        self.rto = rto
        self.unacked = []    # (seq, length) of every segment sent and not yet acknowledged, oldest first
        self.last_ack = None
        self.dup_acks = 0

    def send(self, seq, length):
        """A segment was sent."""
        # TODO

    def on_ack(self, ack):
        """An ACK arrived. Return the seq to send again (on the third duplicate ACK), or None."""
        # TODO
        return None

    def on_timeout(self):
        """The RTO ran out. Double it (up to 60) and return the oldest unacknowledged seq, or None."""
        # TODO
        return None

    def in_flight(self):
        """How many bytes were sent and not yet acknowledged."""
        # TODO
        return 0
