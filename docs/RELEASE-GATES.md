# Production release gates
Status as of pre-alpha 0.2; this is a development branch, not a release candidate.

| Area | Current evidence | Required before launch |
|---|---|---|
| Unreal | C++ source, procedural HQ, offline save, gamepad and mobile touch source | Compile UE 5.0; run automation, packaging and first-run smoke tests |
| Mobile | Landscape config and prototype touch targets | SDK/NDK setup, device tests, safe areas, performance, thermal and memory profiling |
| Gameplay | 3 fictional route missions | Content pipeline, onboarding, progression balance, accessibility, original art/audio and QA |
| Server | Local SQLite service, server-computed rewards, cosmetics and revision checks | CI pass, recoverable account identity, TLS, production DB, backups, audit/observability, abuse controls, load tests |
| Cross-platform | Independent local server browser client and offline Unreal client | Secure account linking, authoritative UE networking, entitlement sync, reconciliation, offline/online separation |
| Commerce | Fictional credit purchases only | Store-specific checkout/receipt validation, refunds, parental controls as applicable, privacy and legal review |
| Web3 | Not implemented | Legal and storefront review; funded treasury, testnet contracts, independent audit, fraud/eligibility controls and secure custody or noncustodial design |
| Distribution | No store listing, signed package or release | Product naming/trademark checks, ratings, metadata, assets, policies, signing and approval |

## Immediate QA
- Verify clean checkout and build in UE5.0.
- Test first spawn, collision, HUD, three missions and save/relaunch; invalid save should safely fall back.
- Test gamepad and Android virtual joysticks/tap targets in landscape; check overlap, screen scaling and safe areas.
- Run Node 22 tests: `node --test server/*.test.cjs`. Verify restart persistence and separate player inventory.
- Keep production payments, tokens and payouts disabled until release gates are satisfied.

No live funds, credentials or signing secrets belong in this public repository.

UE 5.0 is the requested engine baseline. Stock UE 5.0's Android toolchain is not sufficient for current Google Play target API requirements; a separately validated toolchain/engine backport or later release strategy is needed. Native compile is still unverified.
