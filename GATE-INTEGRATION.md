# Bedside gate integration
1. Import `PrivacyGate` from `./gate.ts` in the trusted sender on localhost or HTTPS.
2. Set up the existing filter and its onPrivacyChange callback before attaching the gate.
3. Before sharing, create `const gate = new PrivacyGate(filter, onGate)` once per sender.
4. Let `onGate(state)` display 'private' or 'open' and keep “Picture withheld” tied to filter health.
5. From a local click call `await gate.connect('serial')` or `await gate.connect('ble')` and handle rejection.
6. Call `gate.heartbeat(count, newestName)` on receiver changes, including (0, '') when empty. It repeats every 250 ms.
7. PRIVATE, loss or 1000 ms of silence activates robot privacy. Only fresh OPEN calls bedside.pullCord for the gate's own session.
8. Keep the callback installed, disable competing release controls during PRIVATE and independently expire stale receiver frames.
9. Use `await gate.close()` before reconnecting the same instance. Stop publishing before `await gate.dispose()`.
