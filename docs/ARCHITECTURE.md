# HACKERS // Engineering direction
## Vertical slice
One procedural hideout, first-person movement, three fixed fictional logic puzzles, HUD and locally saved offline XP/credits. No dependencies outside UE5.0. Browser preview is an independent design mockup. Target Windows first.

## Planned architecture
- Unreal client: movement, rendering, UI, input, accessibility and platform-specific packaging.
- Dedicated authoritative game server: match lifecycle and mission outcomes; never accept a client-supplied reward amount or arbitrary mission completion.
- Account service: authentication, player profile, progression, inventories and entitlement verification. PostgreSQL transaction ledger with unique award event IDs; integer balances; auditing and reconciliation.
- Commerce: storefront-specific billing and signed receipt validation; cosmetics and story content. No paid random rewards or pay-to-earn mechanics in the prototype.
- Reward service: optional, funded and capped treasury; separate off-chain credits and eligible on-chain rewards. Testnet-only trials after server validation. No keys in game clients. Production needs legal review, contract audit, abuse prevention, reconciliation, withdrawal limits and secure key management.
- Distribution: Windows first; Android needs touch controls, mobile renderer profile and device tests. Standard non-blockchain Steam build and separately reviewed Web3 edition for eligible storefronts. No covert feature unlocks or routing around store requirements.
- Security: all hacking takes place in fictional puzzle data or separately authorized sandbox environments.

## Acceptance checks
1. Open project and compile Editor target in UE5.0. Start Play with no missing assets.
2. Walk to each terminal in order; verify wrong node resets progress and three failures disconnect.
3. Correct routes: 2-1-3, 3-2-1, 1-3-2. Verify each award occurs once; final balance 300 credits, 150 XP. Reconnect cannot claim again.
4. Verify Windows package boots into hideout. Android is not release-ready.
5. Verify UI remains legible at 1280x720 and 1920x1080.
6. Browser preview: complete three puzzles; ensure reload resets demo balances.

## Next milestones
1. Replace blockout with original cyberpunk art, import approved SVG as UI design reference, add audio and accessibility.
2. Add mobile touch UI, multiplayer prototype and persistent accounts.
3. Implement and test server-side mission events and reward ledger.
4. Add cosmetic shop, payment-provider sandbox, platform receipt verification.
5. Add testnet-only wallet and optional claims after policy/legal review. Production payout remains a separate release decision.

No production infrastructure is deployed. No store submission or real-money integration has been performed.

## Implemented local alpha (0.2)
The independent Node.js/SQLite service now has server-computed fictional rewards, revision checks, a transaction ledger, persistent guest profiles, inventory and a browser client. Unreal offline saves and mobile/gamepad input source are implemented, but no Unreal-to-service integration exists. See [production release gates](RELEASE-GATES.md) and [local server instructions](../server/README.md).
