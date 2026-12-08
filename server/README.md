# Ghost Network local alpha (0.2)
Requires Node.js 22.13+ (built-in SQLite; no npm packages).
From the repository root:
```sh
node --test server/*.test.cjs
node server/server.cjs
```
Open http://127.0.0.1:8787 in a browser. Create an operator; mission progress, XP, credits and cosmetics persist in server/hackers.sqlite. Session tokens persist in browser local storage and expire after 30 days. This is a local-only development login, not a recoverable account. Use a separate browser profile for another operator.
The server binds only to loopback. Do not expose it through a proxy or deploy it publicly: registration is anonymous, rate limiting is process-local, authentication is bearer-token based without account recovery, and puzzle solutions are intentionally easy to automate. No TLS, production identity, anti-bot controls or payment infrastructure exist. SQLite is chosen for the local single-process alpha; migration to a production database remains future work.
The Unreal prototype remains independent with session-only local balances. This API is a foundation, not a connected Unreal multiplayer system. Never use these credits as cryptocurrency or money.
API: POST /api/session with {}; GET /api/profile; POST /api/action with {type, node?, revision}; POST /api/purchase with {item}. All except session require the returned bearer token. A stale revision yields HTTP 409. Mission rewards and cosmetic prices are computed by the server, not trusted from the request. Purchases are atomic and duplicate ownership does not charge again.

Local requests enforce a loopback Host header, reject cross-origin requests, cap JSON bodies at 4 KiB, and use request/header timeouts. These are development safeguards, not a production security boundary or audit.
