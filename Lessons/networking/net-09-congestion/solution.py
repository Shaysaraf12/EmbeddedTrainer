class Reno:
    def __init__(self, ssthresh=64):
        self.cwnd = 1          # in segments
        self.ssthresh = ssthresh
        self.acked = 0         # ACKs counted toward the next +1 in congestion avoidance

    def on_ack(self):
        """An ACK for one segment arrived."""
        if self.cwnd < self.ssthresh:
            self.cwnd += 1
            return
        self.acked += 1
        if self.acked >= self.cwnd:
            self.cwnd += 1
            self.acked = 0

    def on_triple_dup_ack(self):
        """Three duplicate ACKs: a light loss."""
        self.ssthresh = max(self.cwnd // 2, 2)
        self.cwnd = self.ssthresh
        self.acked = 0

    def on_timeout(self):
        """A timeout: a heavy loss."""
        self.ssthresh = max(self.cwnd // 2, 2)
        self.cwnd = 1
        self.acked = 0
