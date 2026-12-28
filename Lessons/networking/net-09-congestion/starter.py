class Reno:
    def __init__(self, ssthresh=64):
        self.cwnd = 1          # in segments
        self.ssthresh = ssthresh
        self.acked = 0         # ACKs counted toward the next +1 in congestion avoidance

    def on_ack(self):
        """An ACK for one segment arrived."""
        # TODO

    def on_triple_dup_ack(self):
        """Three duplicate ACKs: a light loss."""
        # TODO

    def on_timeout(self):
        """A timeout: a heavy loss."""
        # TODO
