# Explain Flint in an interview
- **Order book:** waiting buy and sell orders. Best price first, then oldest first.
- **add:** match against the best opposite price; the leftover waits.
- **cancel:** the id gives the slot, which is unlinked from its price queue.
- **Why fixed memory:** asking for memory while trading costs unpredictable time.
- **Risk gate:** kill switch, order size limit, position limit.
- **p50 / p99:** typical time, and the time 99% of orders beat.
- **Formal proof:** a tool checks a rule for every input, not only test cases.
- **Limits:** simulation only; the hardware proof uses a small book; no board test.
