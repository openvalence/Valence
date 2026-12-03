// ============================================================================
// GENERATED FILE — DO NOT EDIT.
// Source of truth: spec/registry/registry.yaml
// Regenerate:      python tools/gen_registry_header.py   (--check in CI)
// ============================================================================
#pragma once

#include <cstdint>
#include <string_view>

namespace valence {

inline constexpr uint8_t  kProtocolVersion = 1;
inline constexpr uint8_t  kHeaderBytes     = 8;

enum class FrameType : uint8_t {
    HELLO = 0x00,  // c2h, control, §6.2
    WELCOME = 0x01,  // h2c, control, §6.3
    PING = 0x03,  // any, raw, §6.5
    PONG = 0x04,  // any, raw, §6.5
    CLOCK = 0x05,  // any, raw, §7.1
    SUBSCRIBE = 0x06,  // c2h, control, §6.6
    UNSUBSCRIBE = 0x07,  // c2h, control, §6.6
    GRANT = 0x08,  // h2c, control, §10.2
    STATE = 0x0B,  // h2c, data, §9.1
    STREAM = 0x0C,  // any, data, §9.2
    INTENT = 0x0D,  // c2h, control, §9.3
    ECHO = 0x0E,  // h2c, control, §9.3
    EVENT = 0x0F,  // h2c, control, §9.4
    NACK = 0x10,  // h2c, control, §16.1
    GOODBYE = 0x11,  // any, control, §6.8
    PROBE = 0x12,  // any, raw, §6.4
    PROBE_REPORT = 0x13,  // c2h, control, §6.4
    PAIR_REQ = 0x14,  // c2h, control, §12.2
    PAIR_GRANT = 0x15,  // h2c, control, §12.2
    ACKMASK = 0x16,  // any, raw, §13.3
    BEACON = 0x17,  // h2c, raw, §13.7, §13.3.1
    PUBLISH = 0x18,  // c2h, control, §6.6
    CATALOG_READY = 0x19,  // c2h, raw, §8.4
    BLOB_REQ = 0x1A,  // c2h, control, §8.4
    BLOB_CHUNK = 0x1B,  // h2c, raw, §8.4
    AUTH = 0x1C,  // c2h, control, §12.2
    HUB_SIG = 0x1D,  // h2c, control, §12.2
    DISCOVER_PROBE = 0x1E,  // c2h, raw, §13.8, §13.3.1
    DISCOVER_REPLY = 0x1F,  // h2c, raw, §13.8
    BLOB_DONE = 0x20,  // any, raw, §8.4
    JOIN_REQ = 0x21,  // c2h, raw, §13.3.2
    JOIN_REPLY = 0x22,  // h2c, raw, §13.3.2
    ESTOP = 0xE5,  // any, raw, §5.5, §11.2
};

namespace flags {
inline constexpr uint8_t FRAG_START = 1u << 0;  // §5.6
inline constexpr uint8_t FRAG_MORE = 1u << 1;  // §5.6
}  // namespace flags

enum class ChannelClass : uint8_t {
    STATE = 0,
    STREAM = 1,
    INTENT = 2,
    EVENT = 3,
    STORE = 4,
};

enum class AccessLevel : uint8_t {
    watch = 0,
    control = 1,
    configure = 2,
};

enum class Priority : uint8_t {
    background = 0,
    normal = 1,
    elevated = 2,
    critical = 3,
};

enum class PackedFieldType : uint8_t {
    u8 = 0,
    i8 = 1,
    u16 = 2,
    i16 = 3,
    u32 = 4,
    i32 = 5,
    f32 = 6,
    bitfield8 = 7,
    str16 = 8,
    str32 = 9,
    str64 = 10,
};

namespace channels {
inline constexpr uint16_t catalog = 0x0001;  // STATE: layout etag_lo u32 + etag_hi u32 (the 8 etag bytes in wire order) + chunk_count u16 + entry_count u16 = 12 B; catalog meta (RFC-097): on-change, retained, `watch` access, `normal` priority. Every client MUST subscribe (RFC-077). Announces user-space growth without revoking readiness (§6.4, §8.6); a change outside the user space still sends clients back to SYNCING.
inline constexpr uint16_t session_roster = 0x0002;  // STATE: RFC-047 §3: allocated and specified (RFC-018), NOT implemented: no reference catalog builder declares it (see RFC-QUEUE.md deferred ledger, SPEC.md §18). `status: reserved` is the machine-checkable fact the registry never carried before: a channel can be allocated and described on paper without any conformant hub being able to claim it is live. Specified layout: generation u16 + count u8 + flags u8, then 8 packed slots {session_id u32, role u8, flags u8, name str16} = 8x22 + 4 = 180 B, inside the 242 B floor at default_max_clients_ws 8. The str16 name (feasibility pass) is intended to FIX the never-replayed-join-events blocker: a late joiner would learn existing sessions' names from the roster snapshot instead of missed 0x0007 events. Names over 16 B would truncate here; the full name rides 0x0007 while the session lives.
inline constexpr uint16_t safety = 0x0003;  // STATE: latched safety word (§11.1, RFC-085): bit0 ESTOP, bit3 PAUSE; bits 1/2 (STOP/HOLD) retired, zero on send. Then cause + owner + estop_seq; appended modes byte: bit0 override, bit1 home_required (RFC-127: set whenever the hub is unhomed, every boot included; cleared by a completed home or an application's asserted-home verb); modes bit1 was bypass_limits before RFC-085.
inline constexpr uint16_t control_owner = 0x0004;  // STATE: owning session per arbiter source (§11.4). 4 slots {src<i> u8, owner<i> u32 (0 = unowned)} = 20 B, then appended per slot (RFC-098) {kind<i> u8 (source_kinds), client_kind<i> str16, client_name<i> str32}, the owner's HELLO kind and name, zero-filled when unowned: 216 B. Names are display strings, never a key.
inline constexpr uint16_t safety_intents = 0x0005;  // INTENT: the three safety pairs (§11, RFC-085; safety_intent_ops): pause/resume, override/return, estop/release. pause and estop role-exempt; the rest `control`.
inline constexpr uint16_t hub_status = 0x0006;  // STATE: boot_id, heap, uptime, transport stats. NO fw version: RFC-016 puts identity in WELCOME `identity`: one home, no drift.
inline constexpr uint16_t session_events = 0x0007;  // EVENT: join/leave/takeover/eviction notifications
inline constexpr uint16_t log = 0x0008;  // EVENT: RFC-017: device log in-band: {level u8, tag, hub-ms, message <=128 B} via the `body` sub-map. Bounded drop-oldest with the §9.4 visible drop counter, `background` priority, `watch` access. Declares a replay depth (log_replay_depth_default) so the hub MAY replay its ring tail on grant, the named exception to §9.4's no-replay rule. Retires /api/log; the serial-silent handoff re-binds from 'first HTTP GET' to 'first log grant'.
inline constexpr uint16_t session_admin = 0x0009;  // INTENT: RFC-018: {op: evict, session_id} -> hub GOODBYEs the target with SESSION_EVICTED. `configure` access: and note RFC-027 makes configure reachable BY CEREMONY now (§12.2's 'admin only via the hub's own UI' sentence is struck), so this power is deliberately pairing-reachable.
inline constexpr uint16_t pending_pairing = 0x000A;  // STATE: RFC-027(a) knock-and-approve: the bounded pending list (pairing_pending_max) as protocol state: {generation u16, count u8, flags u8} + slots {instance_id u64, kind u8, expires_s u16, name str16}. Any `configure` session approves/denies via 0x0009 (session_admin_ops pair_approve/pair_deny); the joiner needs one button and no display. TWO FIELD CLARIFICATIONS made when M4b implemented this: `kind` is the `pairing_modes` BIT that produced the knock (1 knock_approve / 2 pin_proof / 4 push_to_pair), so an approving UI can say HOW the device asked; and the countdown is `expires_s`, NOT ms; pairing_window_default_s is 120, i.e. 120000 ms, which does not fit the u16 the slot layout allocates. Seconds is also the only resolution an approval UI can use. `flags` bit0 = a pairing association window is currently OPEN (RFC-027(c) push-to-pair), which is how window state stays observable in-band for a session that connected before the window opened.
inline constexpr uint16_t pairing_events = 0x000B;  // EVENT: RFC-027: knock arrived / approved / denied / expired, plus pairing-window open/close. EVENT twin of 0x000A.
inline constexpr uint16_t paired_devices = 0x000C;  // STORE: trust-ledger store descriptor: {store_id, kind 'trust.ledger', capacity paired_devices_max, per_item_max, name_max}. Items are read/revoked by any `configure` session via BLOB_REQ on blob_namespaces.store + the 0x0009 admin surface. Whole encoded ledger stays under trust_ledger_max_bytes (one NVS page).
inline constexpr uint16_t paired_devices_roster = 0x000D;  // STATE: the 0x000C store's roster: {generation u16, count u8, capacity u8}. On-change, tiny; a generation bump means 're-enumerate' (fetch again over BLOB_REQ). `configure` access: the paired-device list is not open reading.
inline constexpr uint16_t safety_events = 0x000E;  // EVENT: RFC/§9.4 duality: the EVENT TWIN of the `safety` STATE channel (0x0003). Kinds in `safety_event_kinds`; fields ride the scoped `body` (40) sub-map keyed by this channel's own catalog schema (word, cause, owner_session, estop_seq, level). `critical` priority and `watch` access, matching its STATE twin exactly: an edge nobody is allowed to be denied and nobody is allowed to shed. Carries `seq_of_state` (34) naming the 0x0003 frame it corresponds to, which is what lets a client that missed the edge reconcile against the latch it DID receive. Emitted on TRANSITIONS ONLY: a repeated ESTOP frame re-broadcasts the STATE (that is §11.2's loss recovery) but does NOT re-emit the edge, because an edge that did not happen is a lie.
inline constexpr uint16_t provisioning = 0x000F;  // INTENT: RFC-069 (§13.9), specified, not yet implemented by a reference hub: client-pushed network credentials. `configure` access. Schema: 1 op (action.provision over provisioning_ops), 2 ssid (tstr, secret), 3 passphrase (tstr, secret, may be empty), 4 ipv4 / 5 ws_port (uint, ECHO result keys). Accepted only on BLE GATT, serial or in-process bindings, with a pairing window open or the hub factory-fresh; else NACK ACCESS_DENIED. Answer deferred until the join concludes (provision_join_timeout_ms): ECHO with `true` for each secret key, or NACK NETWORK_JOIN_FAILED. Credentials never appear anywhere else. RFC-121: the gate's window term also passes on serial or in-process and for a session approved by a pairing-control press; never started while a motion source runs (NACK SOURCE_CONFLICT); served in the provisioning catalog in config mode (§13.4.1) and answered live there, before any reboot; no reboot on NACK.
inline constexpr uint16_t accessories = 0x0010;  // STORE: RFC-076 (§8.10): the accessory-record store, kind 'accessory.record', `watch` access, registered item grammar `accessory_record_keys` (§8.7 carve-out: protocol content). One item per paired accessory.
inline constexpr uint16_t accessories_roster = 0x0011;  // STATE: RFC-076 (§8.10): {generation u16, count u8, capacity u8, online 4 x bitfield8, safe 4 x bitfield8, unconfirmed_estop 4 x bitfield8} = 16 B, `watch`. Bit i of each mask = the accessory in slot i of the accessories store. capacity = the host's accessory capacity. RFC-077 tail (§5.4 append): per_accessory_entries u8, free_entries u16, free_layout_fields u16, free_schema_fields u16, free_catalog_bytes u16 = 25 B total; a host MUST NOT advertise room it lacks. RFC-121: free_catalog_bytes saturates at 65,535 and never advertises room past catalog_max_bytes.
inline constexpr uint16_t accessory_admin = 0x0012;  // INTENT: RFC-076 (§8.10): `configure`; one op select with role action.accessory over `accessory_admin_ops` (window_open, forget {accessory_id}, rename {accessory_id, name}). Forgetting is host-side only.
inline constexpr uint16_t relationships = 0x0013;  // STORE: RFC-078 (§8.11): the relationship store, kind 'relationship.map', `watch` access, registered item grammar `relationship_keys` (§8.7 carve-out: the hub interprets the item). Capacity at most relationships_max.
inline constexpr uint16_t relationships_roster = 0x0014;  // STATE: RFC-078 (§8.11): {generation u16, count u8, capacity u8, armed 2 x bitfield8, faulted 2 x bitfield8} = 8 B, `watch`; bit i = rel_id i. Carries store_id (entry key 17) naming 0x0013.
inline constexpr uint16_t relationships_write = 0x0015;  // INTENT: RFC-078 (§8.11): `configure`; an action.store op select over store_ops (save creates/replaces, delete, rename; enabling is a save with `enabled` changed) carrying store_id (entry key 17) naming 0x0013. A save closing a feedback loop is refused INVALID_VALUE. No arm op: arming is safety-intents resume (§11.6). RFC-089: its slot, name and item fields carry the `store.*` roles; the store has no live state to capture, so a save without `store.item` is INVALID_VALUE.
inline constexpr uint16_t settings_trial = 0x0016;  // INTENT: RFC-099 (§9.3): `control`; one op select (key 1, role action.trial) over `trial_ops`: commit persists every value the sender trial-wrote and clears its trial set, revert restores every pre-trial value and clears it. Acts only on the sender's own set. Hub-handled. Declaring this channel is how a hub says it supports the `trial` key (cbor_keys 51): a client MUST NOT send `trial` to a hub without it, because §4.3 makes such a hub ignore the key and persist the write.
}  // namespace channels

enum class CborKey : uint8_t {
    proto_ver = 1,  // uint: HELLO/WELCOME: protocol MAJOR (SPEC §1.4, RFC-102); never carries a minor
    client_kind = 2,  // tstr: e.g. webui, c5-remote, mobile, sim, tcode-bridge
    client_name = 3,  // tstr: human-readable, ≤32 UTF-8 bytes
    instance_id = 4,  // bstr: 8-byte stable client identity (§6.1)
    token = 5,  // bstr: 16-byte pairing token (§12.2); absent = viewer
    session_id = 6,  // uint: u32, hub-assigned (§6.1)
    boot_id = 7,  // uint: u32 random per hub boot (§7.2)
    catalog_etag = 8,  // bstr: 8-byte truncated SHA-256 (§8.3)
    cfg_gen = 9,  // uint: u16 config generation (§4.2)
    subscriptions = 10,  // array: of {15:channel,12:rate,13:priority}
    publishes = 11,  // array: of {15:channel,12:rate,42:burst}: HELLO wishes and PUBLISH (0x18) renegotiation (RFC-013)
    rate_hz = 12,  // float: requested rate; 0 = on-change only
    priority = 13,  // uint: priority class 0-3
    granted_rate_hz = 14,  // float: GRANT: applied rate after clamp (§10.2)
    channel_id = 15,  // uint: u16
    code = 16,  // uint: NACK/GOODBYE reason code (§16.1)
    detail = 17,  // tstr: optional human-readable diagnostic
    intent_id = 18,  // uint: u16 idempotency id, session-scoped (§9.3)
    applied = 19,  // map: ECHO: post-clamp applied values
    value = 20,  // any: INTENT payload value(s) per catalog schema
    timestamp = 21,  // uint: hub-ms (control plane events)
    limits = 22,  // map: WELCOME: hub limits (max_frame, max_subs, max_clients...)
    roles = 23,  // uint: granted access level (max of session)
    deadman_ms = 24,  // uint: WELCOME: applied deadman timeout for this session
    deadman_policy = 25,  // uint: 0=stop(decel) 1=hold 2=none: per active-source rules §11.3
    probe_result = 26,  // map: PROBE_REPORT: {bytes, span_ms, loss_pct, rtt_ms}: sub-keys in `probe_result_keys`
    chunks = 27,  // array: BLOB_REQ repair: missing chunk indices. (Was 'CATALOG_REQ repair' pre-v1.0; the key is REUSED rather than replaced because catalog transfer is now blob namespace 0: same meaning, generalized carrier.) Present WITH a full request = MALFORMED (RFC-022.6).
    pin_proof = 28,  // bstr: PAIR_REQ: HMAC-SHA256(PIN, hello-nonce) truncated 16B (§12.2)
    nonce = 29,  // bstr: WELCOME: 8-byte pairing nonce
    precondition = 30,  // uint: INTENT: expected cfg_gen (CAS guard, §9.3)
    retry_after_ms = 31,  // uint: NACK BUSY: earliest reconnect time
    takeover = 32,  // bool: safety-intent: forcible source takeover flag (§11.4)
    event_kind = 33,  // uint: EVENT: kind discriminator per catalog entry
    seq_of_state = 34,  // uint: EVENT: seq of the STATE twin frame it corresponds to (§9.4)
    grants = 35,  // array: WELCOME: batch grant results: array of {13:priority, 14:granted_rate_hz, 15:channel_id} (§6.3, §10.2)
    granted_publishes = 36,  // array: WELCOME / PUBLISH result: granted STREAM-ingress publishes: array of {14:granted_rate_hz, 15:channel_id, 42:burst} (§6.3, §10.5). Omitted when empty.
    identity = 37,  // map: WELCOME: hub identity (RFC-016): sub-keys in `identity_keys`. Capability discovery is CATALOG introspection, not a list here: a feature exists iff its channels exist.
    blob = 38,  // map: BLOB_REQ / BLOB_CHUNK: which blob (RFC-021): sub-keys in `blob_keys`. A store CRUD INTENT carries its arguments as schema fields with the `store.*` roles in `value` (RFC-089, SPEC §8.7); the store-item document inside `store.item` is keyed by `blob_keys`.
    trust = 39,  // map: HELLO + WELCOME + AUTH: identity proof, signature material, token presentation, pairing modes (RFC-029/027): sub-keys in `trust_keys`. Absent = the potato path: bearer token, no crypto, unchanged v1-draft handshake cost.
    body = 40,  // map: EVENT: the kind-specific fields. Integer keys come from the CHANNEL'S CATALOG `schema`, exactly as INTENT's `value` (20) does, NOT from this global space. Grammar fix from the feasibility pass: with kind-specific fields at the top level, every device-authored EVENT channel (the motion-anomaly channel!) would have needed a registry PR to name its own fields: the precise coupling the self-describing catalog exists to prevent.
    intent_seq = 41,  // uint: NACK: seq of the frame being rejected (RFC-001). Hubs SHOULD populate it whenever a specific inbound frame provoked the NACK; clients MUST tolerate its absence. Without it a client with two intents in flight on ONE channel cannot tell which was refused.
    burst = 42,  // float: publishes / granted_publishes ENTRY maps: token-bucket capacity in samples, decoupled from rate (RFC-013). Default = granted rate (today's behavior). Clamped to rate x max_burst_multiple and echoed like every wish. Exists because §10.5 made rate double as bucket depth, so a 2-4/s segment sender with a 25/s peak had to declare 30 Hz: lying to admission control to buy burst.
    reboot_in_ms = 43,  // uint: ECHO `applied` (19): this accepted intent commits by rebooting, in about this many ms (RFC-020). The hub then GOODBYEs every session with REBOOTING; `boot_id` change handles the rest.
    deadman_wish_ms = 44,  // uint: HELLO: requested deadman window (RFC-038). The hub clamps into [deadman_min_ms, deadman_max_ms] (a hub MAY clamp tighter) and echoes the APPLIED value via the existing key 24, post-clamp echo, zero new response plumbing. Exists because a client that KNOWS its liveness cadence is coarse (a browser whose background-tab timers are throttled, a BLE client on a slow connection interval) could not ask for a window it can actually honor; §11.3's loss policy is untouched: this negotiates WHEN the deadman fires, never WHAT it does.
    // 45 curve_family: RETIRED pre-tag by RFC-106 (operator 2026-10-08): the segment stream's family wish. A sender's declaration is per knot (an end velocity given or `unspecified`, §5.4, §9.6). Never emitted, never reused; a hub ignores it in a wish entry (§4.3).
    ws_port = 46,  // uint: WELCOME: the hub's own WebSocket listening port (RFC-046 §3). Present on every binding: what the hub believes its own endpoint is. A BLE session exists only in config mode, where it is 0 (RFC-121); an online hub's endpoint reaches a BLE scanner in the scan-response record's tail (ble_identity.msd_company_id). 0 = none (no WS listener right now).
    ipv4 = 47,  // uint: WELCOME: the hub's own IPv4 address (RFC-046 §3), packed big-endian into one u32 (e.g. 192.168.1.229 = 0xC0A801E5): there is no bstr(4) here because a plain integer makes '0 = none' the same natural sentinel 0.0.0.0 already is. The scan-response record's endpoint tail carries the same address in network order (RFC-121). 0 = none.
    // 48 requested_curve_family: RETIRED pre-tag by RFC-106 (operator 2026-10-08): the echo of the family wish (45). Never emitted, never reused.
    schedule_latency_us = 49,  // uint: granted_publishes ENTRY maps (RFC-059): the hub's declared fixed delay, in µs, between a sample's time (segments: t_base + t_off; samples: its arrival stamp, RFC-084) and the start of its execution, inclusive of every hub-internal hop. On a samples-kind grant it is the chase-planning budget. A commitment, constant for the life of the grant; a change is an unsolicited GRANT. Absent or 0 = unspecified. No client wish exists (§9.6).
    schedule_horizon_ms = 50,  // uint: granted_publishes ENTRY maps (RFC-087), segments-kind grants only: the schedule horizon, how far ahead of hub time a segment's START may be stamped, and the span cap of a c2h segments bundle. One of 250 (the default, max_future_schedule_ms), 500 or 1000 (schedule_horizon_max_ms); the larger steps exist for lookahead players on poor WiFi. A cap, never a delay. Absent = 250. A commitment for the life of the grant; a change is an unsolicited GRANT. The hub picks it; no client wish exists.
    trial = 51,  // bool: INTENT (RFC-099, §9.3): true = a TRIAL write: applied, clamped, echoed and published like any write, bumps cfg_gen like any change, but never persisted. The hub keeps the key's pre-trial value in the sender's trial set until settings-trial (0x0016) commit or revert, or the session's end, which reverts. Absent or false = a durable write. Send only to a hub whose catalog declares 0x0016.
};

namespace welcome_limits {
inline constexpr uint8_t max_frame = 1;  // largest frame this hub accepts, bytes
inline constexpr uint8_t max_subscriptions = 2;  // per-session subscription cap
inline constexpr uint8_t retained_pending = 3;  // count of retained STATE pushes that will follow WELCOME
inline constexpr uint8_t max_subscriptions_per_frame = 4;  // RFC-033.3: most subscription wishes one SUBSCRIBE (or HELLO) frame may carry. Before this was advertised, a client could only find the reference hub's 16-wish decode cap by binary-searching against a live machine. Two clients did this, one night each.
inline constexpr uint8_t max_sessions = 5;  // RFC-055 (§6.3): concurrent sessions this hub admits. 0 = unknown.
inline constexpr uint8_t sessions_in_use = 6;  // RFC-055 (§6.3): sessions occupying a slot, the admitted one included (STALE sessions count). 0 = unknown.
inline constexpr uint8_t osc_max_hz = 7;  // RFC-103 (§9.7): float, Hz: the highest frequency this hub's oscillator renders, from the hub's own measurement (the reference hub's Kinetic bench), never a registry constant. osc.frequency is clamped to it. Absent = the hub carries no oscillator.
}  // namespace welcome_limits

namespace probe_result {
inline constexpr uint8_t bytes_received = 1;  // bytes received during the probe burst
inline constexpr uint8_t span_ms = 2;  // wall time of the burst as observed by the client
inline constexpr uint8_t loss_pct_x100 = 3;  // loss percentage x100 (2 decimal fixed-point)
inline constexpr uint8_t rtt_ms = 4;  // measured round-trip time, ms
}  // namespace probe_result

namespace identity {
inline constexpr uint8_t product = 1;  // tstr: product/model identifier, e.g. 'nucleus' (<=32 B)
inline constexpr uint8_t fw_version = 2;  // tstr: the hub's MAJOR.MINOR, e.g. '1.2' (<=24 B); the patch never rides the wire (RFC-102, SPEC §4.2-5). Retires the mDNS-TXT-only exposure that made the MFP plugin label devices 'boot 0x...'. A change here SHOULD be surfaced to the user (RFC-029.3).
inline constexpr uint8_t hub_name = 3;  // tstr: operator-assigned machine name (<=32 B). Writable as a str16/str32 setting (RFC-026) where the hub offers one.
inline constexpr uint8_t info = 4;  // map: OPTIONAL device-defined extras (hardware rev, build date...). Keys are device-defined tstr; the protocol never interprets them. Depth: WELCOME map -> identity map -> info map = 3, one under the §5.3 cap.
inline constexpr uint8_t hub_instance_id = 5;  // uint (u64): RFC-048, operator veto of an RFC-046 decision. DURABLE hub identity: generated once and NVS-persisted, survives every reboot and firmware update (only a factory reset regenerates it), as opposed to `boot_id` (cbor_keys 7, §6.1/§7.2), which is a FRESH random value EVERY boot and exists only to fence stale per-boot state. Distinguishes THIS PHYSICAL HUB from any other, across time. Present in WELCOME `identity` (37) for any hub that persists one; absent = the hub has no durable identity yet (a fresh dev build, a non-persisting simulator) and a client MUST tolerate its absence exactly as it tolerates the rest of `identity` (§6.3). Also the value DISCOVER_REPLY (0x1F, §13.8) now carries as `hub_instance_id`, replacing that frame's original `boot_id`-based disambiguator (see the `frame_types` 0x1F note): a boot-scoped id could not deduplicate 'two hubs sharing a name' across a reboot, which was the field's whole job.
inline constexpr uint8_t estop_cuts_power = 6;  // bool: RFC-085 (§11.2). Whether this hub's ESTOP cuts motor power (true: category 0, the machine goes limp and the hub is unhomed after release) or is a maximum-deceleration halt with power and home kept (false). REQUIRED of a hardware-profile hub (the declaration, never the mechanism); absent reads as false. Drives the client label: true renders E-Stop, false or absent renders Halt.
inline constexpr uint8_t config_mode = 7;  // bool: RFC-121 (§13.4.1, §6.3). True while the hub serves its provisioning catalog in config mode; absent or false otherwise. A hub in config mode MUST carry identity with it. Never changes within a session (config mode ends only by reboot). A client MUST NOT set a hub's machine etag from a session that carried it true (§8.6).
}  // namespace identity

namespace blob {
inline constexpr uint8_t ns = 1;  // uint: which blob space: see `blob_namespaces`. (Named `ns`, not `namespace`: the generated C++ constant would otherwise be a keyword. Prose and CDDL may say 'namespace'.)
inline constexpr uint8_t store_id = 2;  // uint u8: which store within blob_namespaces.store; absent/0 for the catalog namespace. Declared by the store's STORE-class catalog entry.
inline constexpr uint8_t slot = 3;  // uint u8: item index within the store, 0..capacity-1
inline constexpr uint8_t generation = 4;  // uint u16: the roster generation this request/response is consistent with. Lets a client notice its enumeration went stale mid-transfer.
inline constexpr uint8_t name = 5;  // tstr: item name, <= the store's declared name_max
inline constexpr uint8_t kind = 6;  // tstr: namespaced payload kind, e.g. 'pattern.frayd'. The hub validates kind + size on import and NACKs INVALID_VALUE; it never inspects the payload itself.
inline constexpr uint8_t payload = 7;  // bstr: the opaque item document (<= preset_item_max_bytes / the store's per_item_max). Present on save-with-payload (= import); absent on save means 'capture CURRENT live state'.
inline constexpr uint8_t chunk_index = 8;  // uint: 0-based index of this chunk
inline constexpr uint8_t chunk_count = 9;  // uint: total chunks in this transfer
inline constexpr uint8_t total_bytes = 10;  // uint: total encoded byte length being transferred (lets a receiver size/reject before assembling: RFC-028 no-unbounded-allocation)
inline constexpr uint8_t digest = 11;  // bstr: RFC-073, OPTIONAL on a store item map: SHA-256 (32 B) over `payload` alone. The receiver's local check for BLOB_DONE status 0 vs 1 on a store transfer (§8.4/§8.7). A store item IS a CBOR map of these keys: slot 3, name 5, kind 6, payload 7 required, digest 11 optional.
}  // namespace blob

namespace trust {
inline constexpr uint8_t client_ver = 1;  // tstr: HELLO, client software version (<=24 B). The CHANGE TRIPWIRE: an observed version change drops a paired device to RECOGNIZED-PENDING (admitted at `watch`, granted role suspended, re-approval surfaced to configure sessions). HONESTY CLAUSE, normative: self-reported, therefore a tripwire and NOT attestation: a deliberately malicious update lies and keeps its token. The real bounds are role scoping, instant revocation, roster visibility and the role-exempt safety ops.
inline constexpr uint8_t client_nonce = 2;  // bstr: HELLO: 8 bytes of CLIENT entropy. The hub signs client_nonce || session_id || boot_id. This was a feasibility-pass BLOCKER: without client entropy the WELCOME signature is replayable from one captured handshake and an evil twin passes verification.
inline constexpr uint8_t sig_request = 3;  // bool: HELLO, 'please sign my nonce'. Signing is ON REQUEST because the S3 has no ECC accelerator (mbedtls software ECDSA: sign ~30-80 ms, one uninterruptible call, never inline in a WS handler), so potato handshakes must stay instant. Absent/false = no signature, no cost. A request is NOT a promise: a hub with no keypair answers with silence, and silence is a conformant answer. Only a client that PINNED a key (which it can only have received from that machine's own PAIR_GRANT) is entitled to read silence as failure, after hub_sig_timeout_ms.
inline constexpr uint8_t hub_pubkey = 4;  // bstr: PAIR_GRANT, SEC1-compressed P-256 public key (33 B). Delivered AT THE PAIRING CEREMONY, i.e. TOFU anchored at the moment physical presence was proven. P-256 because WebCrypto can verify it: the browser participates.
inline constexpr uint8_t welcome_sig = 5;  // bstr: WELCOME or HUB_SIG (0x1D): deterministic ECDSA-P256 (RFC 6979) signature over the 16-byte string client_nonce(8) || session_id(u32 LE) || boot_id(u32 LE). A clone machine copies every identity string and fails this; the client MUST surface 'not your machine' and withhold intents. Potato clients paired by physical ceremony MAY skip verification. TWO DELIVERY POINTS, ONE MEANING: inline in WELCOME where a hub can sign without stalling its own tick, otherwise deferred in HUB_SIG once the hub's own low-priority worker has produced it. Signature material and client handling are identical either way; a client accepts whichever arrives first and ignores a second.
inline constexpr uint8_t token_proof = 6;  // bstr: AUTH: HMAC-SHA256(token, WELCOME nonce) truncated to 16 B. Costs ONE extra round trip per connect; that is the honest price. The 'previous-session nonce' shortcut was DROPPED by the feasibility pass as replay-unsafe (undefined rotation point, and §6.3 makes a successful replay EVICT the real client).
inline constexpr uint8_t presentation_mode = 7;  // uint: how the client presents its token: 0 = bearer (raw 16 B in HELLO; legal, the potato floor stays a memcpy), 1 = proof (AUTH, RECOMMENDED for anything with SHA-256, i.e. everyone but coin cells). v1 transports are cleartext, so bearer is sniffable by a passive LAN observer; the roster records which mode a device uses, making security posture visible.
inline constexpr uint8_t pairing_modes = 8;  // uint: WELCOME: BITMASK of `pairing_modes` this hub currently offers, RE-EVALUATED PER SESSION so a mode that is only transiently available (RFC-027(c)'s push-to-pair window) is advertised only while it is actually open. RFC-027.3 said 'WELCOME limits/identity map'; it lands here instead because it is session-security capability, and `limits` is sized caps while `identity` is who-you-are. Window state is thus observable in-band by any watch session.
}  // namespace trust

namespace trust_ledger {
inline constexpr uint8_t instance_id = 1;  // bstr: the device's 8-byte stable identity (§6.1): the ledger's primary key, and the value a `session_admin_ops` revoke/pair_approve names.
inline constexpr uint8_t kind = 2;  // tstr: the `client_kind` this device presented (<=16 B, HELLO key 2). Recorded so a roster can say 'mfp-plugin' rather than a hex blob.
inline constexpr uint8_t name = 3;  // tstr: the `client_name` this device presented (<=16 B here; HELLO allows 32 and the ledger truncates, same rule as the 0x0002 roster's str16).
inline constexpr uint8_t version = 4;  // tstr: the `trust`.client_ver observed when the role was last approved (<=24 B). The value the RFC-029 item-2 tripwire compares each HELLO against. Absent/empty means the device never reported one, and a device that reports NO version can never trip the wire: stated plainly because it is a real gap, not an oversight.
inline constexpr uint8_t first_seen = 5;  // uint: UNIX epoch seconds when this device was first paired, or 0 for unknown. ZERO IS THE HONEST DEFAULT AND WILL BE COMMON: the protocol's only clock is hub-boot-relative and wraps in ~71 minutes (§7.2), so a hub can fill this in only if the APPLICATION has a wall clock (SNTP) and pushes it in. The library never invents one.
inline constexpr uint8_t last_seen = 6;  // uint: UNIX epoch seconds of the most recent HELLO from this device, or 0 for unknown. Same wall-clock caveat as first_seen.
inline constexpr uint8_t role = 7;  // uint: the granted `access_levels` value. While `state` is recognized_pending this is the SUSPENDED role: what the device gets back if a configure session re-approves it, not what it currently has.
inline constexpr uint8_t state = 8;  // uint: a `trust_states` value.
inline constexpr uint8_t presentation_mode = 9;  // uint: the `trust`.presentation_mode this device last used (0 bearer / 1 proof). RFC-029.6 requires the roster to record it: a device pairing over cleartext with a raw bearer token has a different security posture than one presenting an HMAC proof, and posture the operator cannot SEE is posture the operator cannot fix.
inline constexpr uint8_t pairing_mode = 10;  // uint: the single `pairing_modes` BIT this device paired through (1 knock_approve / 2 pin_proof / 4 push_to_pair / 8 cable). The audit trail RFC-027 leans on instead of a hard tier ceiling: a configure grant issued through a push-to-pair window is visible as exactly that.
}  // namespace trust_ledger

namespace trust_states {
inline constexpr uint8_t trusted = 0;  // paired, and the version observed at the last HELLO matches the version recorded when the role was approved. The granted role applies in full.
inline constexpr uint8_t recognized_pending = 1;  // RFC-029 item 2's tripwire fired: this device presented a DIFFERENT `client_ver` than the ledger recorded. The session is admitted at `watch`, the granted role is SUSPENDED (not revoked), and a re-approval is surfaced to configure sessions via 0x000A/0x000B. HONESTY CLAUSE, normative: the version is SELF-REPORTED, so this catches an honest update and nothing else: a deliberately malicious update lies about its version and keeps its token. The real bounds on a hostile client are role scoping, instant revocation, roster visibility and the role-exempt safety ops. Do not let a UI imply this is attestation.
}  // namespace trust_states

namespace presentation_modes {
inline constexpr uint8_t bearer = 0;  // raw 16-byte token in HELLO. LEGAL, DEFAULT, and the potato floor: a coin-cell client does exactly this and nothing more. v1 transports are cleartext, so a passive LAN observer who captures one HELLO owns the credential until it is revoked; §12.1 excludes that attacker, and this mode accepts that ceiling knowingly.
inline constexpr uint8_t proof = 1;  // HMAC-SHA256(key = token, message = the WELCOME nonce) truncated to 16 B, presented in an AUTH (0x1C) frame after WELCOME. The token itself NEVER crosses the wire, so a sniffer captures a one-time proof and not the credential. Costs exactly one extra round trip per connect (HELLO -> WELCOME -> AUTH -> GRANT); the client is at `watch` in between, which is the correct posture for a client that has not yet proved anything. The 'reuse the previous session's nonce to skip the round trip' shortcut was DROPPED as replay-unsafe: see trust_keys.token_proof.
}  // namespace presentation_modes

namespace blob_ns {
inline constexpr uint8_t catalog = 0;  // the hub's channel catalog (§8.4). store_id/slot absent. This is the ONLY namespace with a READY concept (CATALOG_READY 0x19): you cannot decode STATE without the catalog, but nothing gates on a preset.
inline constexpr uint8_t store = 1;  // items in a catalog-declared STORE-class channel: store_id picks the store, slot picks the item. Presets, saved positions, limit profiles, recordings, the trust ledger: all the same machinery, for free. Unused is unproblem.
}  // namespace blob_ns

namespace session_events {
inline constexpr uint8_t takeover = 1;  // control source ownership transferred (§11.4)
inline constexpr uint8_t session_joined = 2;  // a session reached GRANTED
inline constexpr uint8_t session_left = 3;  // a session ended (any reason)
inline constexpr uint8_t session_stale = 4;  // RFC-042: a session's silence exceeded its liveness window (deadman for a source-owner, idle reaping otherwise) and it was marked STALE rather than torn down: slot, session_id, and grants are RETAINED; any owned source was released (unconditionally, latching nothing per RFC-045). Body carries the affected session_id, same shape as `takeover`.
inline constexpr uint8_t session_resumed = 5;  // RFC-042: a STALE session returned to LIVE, either by any frame arriving on its still-attached transport (§6.6: any received frame is proof of life) or by a fresh HELLO reattaching a new transport to the same session identity (§6.3 migration path). Body carries the affected session_id.
}  // namespace session_events

namespace log_events {
inline constexpr uint8_t entry = 1;  // a log line was published (fields ride `body`: level, tag, hub-ms, message)
}  // namespace log_events

namespace pairing_events {
inline constexpr uint8_t knocked = 1;  // a PAIR_REQ joined the pending list (0x000A): knock-and-approve or PIN mode (RFC-027.2)
inline constexpr uint8_t granted = 2;  // a pending knock (or an existing device's re-approval) was granted a role, via PAIR_GRANT or the 0x0009 admin surface
inline constexpr uint8_t denied = 3;  // a pending knock was denied by a `configure` session
inline constexpr uint8_t expired = 4;  // a pending knock's window elapsed unanswered (pairing_window_default_s)
inline constexpr uint8_t window_opened = 5;  // a pairing association window opened (push-to-pair boot gesture, or a mode newly advertised in `trust`.pairing_modes)
inline constexpr uint8_t window_closed = 6;  // the pairing association window closed
inline constexpr uint8_t revoked = 7;  // a paired device's token was revoked from the trust ledger (RFC-018 admin surface, store 0x000C)
inline constexpr uint8_t recognized_pending = 8;  // RFC-029 item 2: a paired device's observed `client_ver` changed; state dropped trusted -> RECOGNIZED-PENDING (admitted at watch, granted role suspended pending re-approval)
inline constexpr uint8_t accessory_refused = 9;  // RFC-077: an accessory join was refused (body: accessory_id, result as a `join_results` value), so the operator who opened the window learns why nothing appeared
}  // namespace pairing_events

namespace safety_events {
inline constexpr uint8_t estop_latched = 1;  // the ESTOP bit went 0 -> 1 (§5.5). `body` carries word/cause/owner_session/estop_seq. Cause is a `safety_causes` value; `estop_seq` is the §5.5 per-INITIATION sequence, so repeats of one initiation share it.
inline constexpr uint8_t estop_cleared = 2;  // the ESTOP bit went 1 -> 0 via §11.2's guarded `release` (the hub's and delegate's preconditions). Release lands in PAUSE and never restarts motion; this edge says the latch is gone, never that the machine moved.
inline constexpr uint8_t pause_latched = 3;  // RFC-085 (was stop_latched): the PAUSE bit went 0 -> 1. Cause distinguishes an operator pause (user) from a §11.3 deadman (deadman) from a teardown loss policy (session_loss); all three look identical in the snapshot. `body.level` is retired: one level leaves nothing to disambiguate.
inline constexpr uint8_t pause_cleared = 4;  // RFC-085 (was stop_cleared): the PAUSE bit went 1 -> 0, only ever by `resume`.
}  // namespace safety_events

namespace log_levels {
inline constexpr uint8_t trace = 0;  // geiger::Level::Trace (GLOGT)
inline constexpr uint8_t debug = 1;  // geiger::Level::Debug (GLOGD)
inline constexpr uint8_t info = 2;  // geiger::Level::Info (GLOGI)
inline constexpr uint8_t warn = 3;  // geiger::Level::Warn (GLOGW)
inline constexpr uint8_t error = 4;  // geiger::Level::Error (GLOGE)
inline constexpr uint8_t fatal = 5;  // geiger::Level::Fatal (GLOGF)
}  // namespace log_levels

namespace safety_ops {
inline constexpr uint8_t release = 1;  // RFC-085 (was estop_clear): release the ESTOP latch (§11.2 preconditions; NACK CLEAR_REFUSED otherwise). Lands in PAUSE, never in motion; on an estop_cuts_power hub, unhomed. Requires `control`.
inline constexpr uint8_t pause = 4;  // RFC-085: latch PAUSE (§11.1): decelerate, hold position, every source suspended, stream bundles dropped and counted. ROLE-EXEMPT. A hub with a motion source MUST implement it.
inline constexpr uint8_t resume = 5;  // the only clear of PAUSE (§11.1). Refused ESTOP_ACTIVE while ESTOP is latched, INTERLOCK while override is latched, NOT_HOMED while home_required. Requires `control`. A client never sends it on its own initiative.
inline constexpr uint8_t estop = 6;  // ASSERT e-stop (RFC-010). ROLE-EXEMPT. The hub treats it exactly as a valid 0xE5 frame: latch, cause=user, publish 0x0003, EVENT twin. The raw 0xE5 frame stays as the deframed-path/relay guarantee; this op is the trivially-implementable client path: without it the red button silently degrades to a decel-stop.
inline constexpr uint8_t override = 7;  // RFC-085 (was override_on; merges the former bypass): latch the override mode, carrying PAUSE: the rail is handed to the operator, travel window and soft limits lifted, jog enabled, the paused position recorded (§11.1). Refused NOT_HOMED while home_required, and dropped after an unhome once motor power is back (RFC-127). Requires `control`. An essential binding of the axis archetype.
inline constexpr uint8_t return_op = 8;  // RFC-085, the `return` op (was override_off; registry identifier `return_op` only because `return` is a C++ keyword in the generated header): a smooth move back to the paused position at jog speed and accel; on arrival override clears and the machine is in plain PAUSE. Refused NOT_HOMED while home_required (RFC-127). Requires `control`.
}  // namespace safety_ops

namespace session_admin_ops {
inline constexpr uint8_t evict = 1;  // RFC-018: GOODBYE the session named by `session_id` with SESSION_EVICTED. Runs the full §6.8/RFC-005 teardown: the evicted session's source ownership is released under its §11.3 loss policy exactly as if it had crashed, because 'no unmonitored path to motion' does not get an exception for admin actions. Evicting your OWN session is legal and is just a rude GOODBYE to yourself.
inline constexpr uint8_t pair_approve = 2;  // RFC-027(a): approve the pending knock named by `instance_id` at `role`, issuing PAIR_GRANT {token, role} to the knocker. ALSO the RFC-029 item-2 RE-APPROVAL verb: applied to a device in `recognized_pending` it re-records the observed version and restores the suspended role: approving a knock and re-trusting a changed device are the same decision ('this identity may do this'), so they are the same op rather than two that could drift.
inline constexpr uint8_t pair_deny = 3;  // RFC-027(a): drop the pending knock named by `instance_id` without issuing a token; emits pairing_events `denied`. On a `recognized_pending` device this is a REVOKE (op 4) in effect: deny means 'no', and leaving a suspended entry in the ledger after an operator said no would be a lie the roster tells forever.
inline constexpr uint8_t revoke = 4;  // RFC-027(4)/029: delete `instance_id` from the trust ledger. Revocation is PROTOCOL, not a WebUI feature: that is the entire point of putting it here. Takes effect at the next HELLO (an already-live session keeps the role it was admitted with until it reconnects or is evicted; use evict to end it now). Emits pairing_events `revoked`.
}  // namespace session_admin_ops

namespace safety_causes {
inline constexpr uint8_t user = 0;  // operator-initiated (physical button, UI, safety-intents `estop`/`pause`): §5.5
inline constexpr uint8_t deadman = 1;  // §11.3 deadman window actually elapsed (silence timeout, not some other way the session ended: see session_loss)
inline constexpr uint8_t fault = 2;  // hub/driver-detected fault
inline constexpr uint8_t relay = 3;  // relay-originated (segment-local safety event): §5.5
inline constexpr uint8_t session_loss = 4;  // RFC-022.3: the owning session ended by ANY non-deadman teardown path (GOODBYE, rude detach, either eviction, slot reuse): §6.8 / RFC-005's teardownSession() loss policy. Was misreported as cause=deadman before this value existed.
}  // namespace safety_causes

namespace source_kinds {
inline constexpr uint8_t jog = 0;  // a manual point move. Never takes the rail from another source (RFC-085); released when its move settles.
inline constexpr uint8_t stream = 1;  // c2h STREAM motion input. Released when its last admitted bundle has played out and nothing arrived for stream_quiet_release_ms (never below the grant's schedule horizon).
inline constexpr uint8_t classic = 2;  // the hub's classic pattern generator (RFC-093). Released on stop.
inline constexpr uint8_t advanced = 3;  // the hub's advanced generator (RFC-093). Released on stop.
inline constexpr uint8_t remote = 4;  // a hand-held remote driving the rail through the hub. Released when its source is quiet.
inline constexpr uint8_t reserved = 5;  // the slot names no source: never owned, never drawn.
}  // namespace source_kinds

namespace stream_kinds {
inline constexpr uint8_t samples = 0;  // dense points reporting a value AT AN INSTANT (§9.2); a dropped sample is recoverable by interpolation from its neighbors. Decimable under congestion. The default: absent on the wire means this.
inline constexpr uint8_t segments = 1;  // each sample COMMANDS A TIME EXTENT: it carries its own duration, so it is not a point on a continuous curve. A dropped segment is a permanently lost COMMAND, not a recoverable interpolation gap (RFC-014/023). NOT decimable: §10.4's shedding table sheds whole-source or not at all for these.
}  // namespace stream_kinds

namespace procedure_phases {
inline constexpr uint8_t idle = 0;  // not running; the reconnect-safe resting value
inline constexpr uint8_t running = 1;  // started and in progress; `progress` 0-100 is advisory
inline constexpr uint8_t succeeded = 2;  // terminal, ok. Also EVENTed (RFC-020).
inline constexpr uint8_t failed = 3;  // terminal, error: `result` u16 carries a nack_codes value or a device code
inline constexpr uint8_t aborted = 4;  // terminal, canceled or superseded
}  // namespace procedure_phases

namespace curve_families {
// 0 unspecified: RETIRED pre-tag by RFC-106: no declaration. Never emitted, never reused.
// 1 g1: RETIRED pre-tag by RFC-106: a velocity-continuous sender. Never emitted, never reused.
// 2 g2: RETIRED pre-tag by RFC-106: an acceleration-continuous sender. Never emitted, never reused.
// 3 step: RETIRED pre-tag by RFC-106: a held value with instantaneous transitions. Never emitted, never reused.
}  // namespace curve_families

namespace osc_shapes {
// 0 sine: RETIRED pre-tag by RFC-112: the select is gone; the sine is the oscillator's only waveform. Never emitted, never reused.
// 1 square: RETIRED pre-tag by RFC-112: a dwelled sine is the one square-ness. Never emitted, never reused.
// 2 saw: RETIRED pre-tag by RFC-112. Never emitted, never reused.
// 3 saw_reverse: RETIRED pre-tag by RFC-112. Never emitted, never reused.
}  // namespace osc_shapes

namespace osc_drives {
inline constexpr uint8_t fixed = 0;  // the parameter is its own field's value; the bounds are unused
inline constexpr uint8_t speed = 1;  // the magnitude of the commanded speed the oscillator rides, in the unit of the hub's telemetry.velocity field
inline constexpr uint8_t position = 2;  // the commanded position the oscillator rides, in the unit of the hub's telemetry.target field
inline constexpr uint8_t axis = 3;  // the osc.drive stream's field of the same name (amplitude or frequency), 0 .. 1; 0 once the stream has been quiet for stream_quiet_release_ms
}  // namespace osc_drives

namespace ui_categories {
inline constexpr uint8_t generator = 1;  // RFC-094 (was `control`): driving the machine now: the generators and patterns, move, streams
inline constexpr uint8_t motion = 2;  // live physical telemetry; since RFC-094 also the engine internals and calibration that were `tuning` (9), under subgroup Tuning
inline constexpr uint8_t safety = 3;  // faults, interlocks, e-stop state: the stop affordance itself is rank-pinned (ui_ranks), not a menu item here
inline constexpr uint8_t limits = 4;  // window + ceilings
// 5 library: RETIRED pre-tag by RFC-094: folded into `system` (13) under subgroup Library. Never reissued.
inline constexpr uint8_t playback = 6;  // hub-local content transport: play/pause/seek/queue
inline constexpr uint8_t auxiliary = 7;  // secondary actuators: heat, lube, suction, inflation
inline constexpr uint8_t automation = 8;  // routines, schedules, scenes
// 9 tuning: RETIRED pre-tag by RFC-094: folded into `motion` (2) under subgroup Tuning. Never reissued.
inline constexpr uint8_t hardware = 10;  // geometry, drive config, sensors, homing
inline constexpr uint8_t network = 11;  // WiFi/BLE state, endpoints, provisioning
inline constexpr uint8_t session = 12;  // clients, roles, ownership, pairing/trust
inline constexpr uint8_t system = 13;  // diagnostics and configuration: power, thermals, memory, firmware, logs; since RFC-094 also the stored content that was `library` (5) (presets, patterns, scripts, positions, profiles), under subgroup Library
inline constexpr uint8_t other = 14;  // the defined overflow: every unrecognized category id (including an untaught vendor id) renders here, per the graceful-extension rule
inline constexpr uint8_t setup = 15;  // RFC-079: the machine COMMISSIONING surface: network credentials (provisioning 0x000F), machine name, accessory pairing, and the machine's own geometry and ceilings. Pinout and board-level facts stay out. A config-mode client opens here with the wizard pattern (§13.4.1).
}  // namespace ui_categories

namespace ui_nav_tiers {
inline constexpr uint8_t machine = 1;  // things on the machine: every tier-1 category, every vendor id and every unrecognized id
inline constexpr uint8_t link = 2;  // things on or between the machine and its clients: `network` (11), `session` (12), and the renderer-provided views of the protocol itself (pairing, the session view, the 0x0008 log)
inline constexpr uint8_t client = 3;  // renderer-local settings (display, plugins, saved hubs, an embedded server). No category and no catalog entry ever lands here; the id is reserved so every renderer draws the same three, in the same order
}  // namespace ui_nav_tiers

namespace ui_ranks {
inline constexpr uint8_t hero = 0;  // the machine's face; surfaced by default on every renderer class
inline constexpr uint8_t control = 1;  // everyday driving controls; surfaced by default on handheld/full, one navigation step away on glance
inline constexpr uint8_t detail = 2;  // useful but not primary; reachable, not surfaced
inline constexpr uint8_t advanced = 3;  // the `setting_flags.advanced` bit's migration into this ladder; hidden behind an advanced affordance by default, NEVER removed from the surface
inline constexpr uint8_t diagnostic = 4;  // reachable on every class; a renderer MAY choose to omit it under its own display budget, but that is the renderer's choice, not this rank's
inline constexpr uint8_t hidden = 5;  // carried on the wire for compatibility, NEVER rendered: the honest home for an inert-but-released field
}  // namespace ui_ranks

namespace value_aspects {
inline constexpr uint8_t live = 0;  // the value now (default)
inline constexpr uint8_t peak = 1;  // highest observed
inline constexpr uint8_t min = 2;  // lowest observed
inline constexpr uint8_t mean = 3;  // average observed
inline constexpr uint8_t total = 4;  // cumulative (an odometer figure)
inline constexpr uint8_t rate = 5;  // a derivative/frequency quantity
}  // namespace value_aspects

namespace value_scopes {
inline constexpr uint8_t session = 0;  // since this client connected (default)
inline constexpr uint8_t lifetime = 1;  // since the device was manufactured/last factory-reset
inline constexpr uint8_t window = 2;  // a bounded rolling window, device-defined width
}  // namespace value_scopes

namespace value_provenance {
inline constexpr uint8_t demand = 0;  // the raw requested value
inline constexpr uint8_t planned = 1;  // the target the planner is currently aiming for
inline constexpr uint8_t actual = 2;  // the measured value (default). demand/planned/actual are one quantity at three stages; the axis archetype's commanded-vs-actual overlay is their companion composition.
}  // namespace value_provenance

namespace unit_ids {
inline constexpr uint8_t mm = 0;  // length
inline constexpr uint8_t mm_s = 1;  // speed (mm/s)
inline constexpr uint8_t mm_s2 = 2;  // acceleration (mm/s²)
inline constexpr uint8_t mm_s3 = 3;  // jerk (mm/s³)
inline constexpr uint8_t normalized = 4;  // 0-1
inline constexpr uint8_t percent = 5;  // %
inline constexpr uint8_t hz = 6;  // Hz
inline constexpr uint8_t ms = 7;  // milliseconds
inline constexpr uint8_t s = 8;  // seconds
inline constexpr uint8_t v = 9;  // volts
inline constexpr uint8_t a = 10;  // amps
inline constexpr uint8_t w = 11;  // watts
inline constexpr uint8_t wh = 12;  // watt-hours
inline constexpr uint8_t deg_c = 13;  // °C
inline constexpr uint8_t count = 14;  // dimensionless count
inline constexpr uint8_t bytes = 15;  // data size
inline constexpr uint8_t db = 16;  // decibels
inline constexpr uint8_t n = 17;  // force, over-provisioned: force-feedback actuators
inline constexpr uint8_t kpa = 18;  // pressure, over-provisioned: suction/inflation
inline constexpr uint8_t ml = 19;  // volume, over-provisioned: lube dosing
inline constexpr uint8_t ml_min = 20;  // flow rate, over-provisioned: lube dosing
inline constexpr uint8_t rpm = 21;  // rotational speed, over-provisioned: rotary actuators
inline constexpr uint8_t bpm = 22;  // beats per minute, over-provisioned: bio-sync accessories
inline constexpr uint8_t deg = 23;  // RFC-086: angle in degrees. Radians are a math convenience, not a knob unit.
inline constexpr uint8_t us = 24;  // RFC-086: microseconds, the §7 hub-time resolution (only ms and s were registered)
inline constexpr uint8_t hub_s = 25;  // RFC-086: seconds in the hub's own §7.1 timebase, distinct from `s` so a client knows to apply its CLOCK offset; the unit of the RFC-083 datetime.* roles. Temperature stays deg_c only: K and F are display conversions.
}  // namespace unit_ids

namespace store_ops {
inline constexpr uint8_t save = 1;  // capture current live state into the slot; a supplied `payload` makes it an import (§8.7)
inline constexpr uint8_t load = 2;  // apply the slot; the resulting truth arrives on the ordinary STATE broadcasts
inline constexpr uint8_t delete_item = 3;  // the `delete` verb (named `delete_item` only because the generated C++ constant would otherwise be a keyword; prose and catalog labels say 'delete'): remove the slot's item. Destructive by registration (§8.8): a client confirm-gates it without a flag
inline constexpr uint8_t rename = 4;  // change the slot's item name (<= the store's name_max)
}  // namespace store_ops

namespace provisioning_ops {
inline constexpr uint8_t wifi_join = 1;  // join the WiFi network named by `ssid` with `passphrase`; answered after the join concludes (§13.9)
}  // namespace provisioning_ops

namespace accessory_admin_ops {
inline constexpr uint8_t window_open = 1;  // open the §12.3 association window for an accessory join: the in-band twin of the pairing button. One accepted join closes it.
inline constexpr uint8_t forget = 2;  // GOODBYE the accessory, delete its record and every relationship targeting it, retire its slice, remove its channels. Destructive (§8.8 destructive_options on the reference op select).
inline constexpr uint8_t rename = 3;  // set the hub-authored name of the accessory named by accessory_id
}  // namespace accessory_admin_ops

namespace trial_ops {
inline constexpr uint8_t commit = 1;  // persist every value the sender trial-wrote, as it stands, and clear the sender's trial set. No effective value changes, so cfg_gen does not move.
inline constexpr uint8_t revert = 2;  // restore every pre-trial value of the sender's trial set and clear it. A restored value that differs bumps cfg_gen and republishes. Never refused: where a constraint no longer admits a pre-trial value, the nearest legal one.
}  // namespace trial_ops

namespace join_results {
inline constexpr uint8_t accepted = 0;  // joined (or rejoined); the accessory waits in its safe state for a command
inline constexpr uint8_t window_closed = 1;  // unknown accessory and no association window open
inline constexpr uint8_t capacity = 2;  // no free slice, no peer entry, or the declaration exceeds the host's advertised capacity
inline constexpr uint8_t unsupported = 3;  // proto_ver not servable
inline constexpr uint8_t declaration_invalid = 4;  // the declaration failed §8.10 validation; nothing stored
inline constexpr uint8_t not_paired = 5;  // a rejoin from an accessory this host has forgotten; the accessory MAY clear its stored hub
}  // namespace join_results

namespace accessory_record {
inline constexpr uint8_t accessory_id = 1;  // bstr 8: the accessory's durable identity (§8.10), the record's primary key
inline constexpr uint8_t slice = 2;  // uint: slice index k; the accessory's channels are 0x8000 + 0x20*k + r
inline constexpr uint8_t name = 3;  // tstr: the hub-authored name (renamed via accessory-admin rename)
inline constexpr uint8_t product = 4;  // tstr: the JOIN_REQ product string (<= 16 B)
inline constexpr uint8_t fw_version = 5;  // tstr: the JOIN_REQ fw_version string (<= 16 B)
inline constexpr uint8_t declaration_etag = 6;  // bstr 8: etag of the stored declaration (§8.3)
}  // namespace accessory_record

namespace accessory_states {
inline constexpr uint8_t live = 0;  // commanded and running normally
inline constexpr uint8_t safe_joined = 1;  // joined, holding safe values, awaiting its first command
inline constexpr uint8_t safe_deadman = 2;  // safe: no matching BEACON for its deadman window (§13.3.1)
inline constexpr uint8_t safe_goodbye = 3;  // safe: a GOODBYE arrived from its hub
inline constexpr uint8_t safe_estop = 4;  // safe: an ESTOP frame or a BEACON with estop_latched; the host's acknowledgment that the e-stop reached it
inline constexpr uint8_t safe_fault = 5;  // safe: a local fault (see `fault`)
}  // namespace accessory_states

namespace relationship_maps {
inline constexpr uint8_t linear_clamp = 1;  // out = L(in) = out_min + (clamp(in, in_min, in_max) - in_min) * (out_max - out_min) / (in_max - in_min), in_min != in_max
inline constexpr uint8_t invert = 2;  // out = out_max + out_min - L(in): in_min maps to out_max
inline constexpr uint8_t threshold_hysteresis = 3;  // params on_above, off_below (source units, off_below <= on_above): out_max once the source rises to on_above, out_min once it falls to off_below, unchanged between; starts at out_min when armed
inline constexpr uint8_t slew_limit = 4;  // L(in) with its rate of change bounded by params rise_per_s, fall_per_s (target units/s; one value serves both when the second is absent)
inline constexpr uint8_t lowpass = 5;  // L(in) through a first-order low-pass, param tau_s (seconds)
inline constexpr uint8_t gate = 6;  // out = L(in) while in_min <= in <= in_max, else the target's `safe` value
inline constexpr uint8_t piecewise_table = 7;  // params: up to 8 (in, out) points flattened, in strictly ascending; linear between, held at the end values outside; the four bounds unused
}  // namespace relationship_maps

namespace relationship {
inline constexpr uint8_t rel_id = 1;  // uint: 0..relationships_max-1; bit index in the roster masks
inline constexpr uint8_t name = 2;  // tstr: client-authored label
inline constexpr uint8_t source_channel = 3;  // uint: absolute id of an h2c STATE or STREAM channel
inline constexpr uint8_t source_field = 4;  // uint: layout index of a numeric field on source_channel
inline constexpr uint8_t target_channel = 5;  // uint: absolute id of an accessory INTENT or c2h STREAM channel
inline constexpr uint8_t target_field = 6;  // uint: schema key (INTENT) or layout index (STREAM) of a value-bearing field
inline constexpr uint8_t map = 7;  // uint: a `relationship_maps` value
inline constexpr uint8_t in_min = 8;  // float: source physical units
inline constexpr uint8_t in_max = 9;  // float: source physical units
inline constexpr uint8_t out_min = 10;  // float: target physical units
inline constexpr uint8_t out_max = 11;  // float: target physical units
inline constexpr uint8_t params = 12;  // array of up to 16 floats, in the order the map lists them
inline constexpr uint8_t enabled = 13;  // bool: persisted. `armed` is volatile, never stored, false at boot (§11.6)
}  // namespace relationship

namespace ui_category_tiers {
inline constexpr uint8_t generator = 1;  // machine
inline constexpr uint8_t motion = 1;  // machine
inline constexpr uint8_t safety = 1;  // machine
inline constexpr uint8_t limits = 1;  // machine
inline constexpr uint8_t playback = 1;  // machine
inline constexpr uint8_t auxiliary = 1;  // machine
inline constexpr uint8_t automation = 1;  // machine
inline constexpr uint8_t hardware = 1;  // machine
inline constexpr uint8_t network = 2;  // link
inline constexpr uint8_t session = 2;  // link
inline constexpr uint8_t system = 1;  // machine
inline constexpr uint8_t other = 1;  // machine
inline constexpr uint8_t setup = 1;  // machine
}  // namespace ui_category_tiers

struct UiCategoryTier {
    uint8_t category;
    uint8_t tier;
};

// Registry order: tiers draw in id order, categories in this order within a tier.
inline constexpr UiCategoryTier kUiCategoryTiers[] = {
    {1, 1},  // generator
    {2, 1},  // motion
    {3, 1},  // safety
    {4, 1},  // limits
    {6, 1},  // playback
    {7, 1},  // auxiliary
    {8, 1},  // automation
    {10, 1},  // hardware
    {11, 2},  // network
    {12, 2},  // session
    {13, 1},  // system
    {14, 1},  // other
    {15, 1},  // setup
};

// Vendor, retired and unrecognized ids are tier 1: they render under `other`.
constexpr uint8_t uiCategoryTier(uint8_t category) {
    for (const UiCategoryTier& e : kUiCategoryTiers) {
        if (e.category == category) return e.tier;
    }
    return ui_nav_tiers::machine;
}

namespace setting_flags {
inline constexpr uint8_t advanced = 1u << 0;  // hide behind an 'advanced' affordance by default; NEVER remove from the surface
inline constexpr uint8_t restart_required = 1u << 1;  // the applied value takes effect on the next boot (distinct from RFC-020's reboot_in_ms, which is the hub rebooting ITSELF to commit)
inline constexpr uint8_t secret = 1u << 2;  // NORMATIVE (RFC-009.5): the value NEVER appears in STATE. The snapshot carries only a set/unset presence bit. Writes ride the paired INTENT normally and ECHO confirms application WITHOUT echoing the value: the applied key carries the CBOR value `true` in its place (RFC-069), and a client MUST accept `true` for a secret key whatever the field's type. A WiFi password must never ride a retained snapshot that open-access `watch` sessions receive.
inline constexpr uint8_t destructive = 1u << 3;  // RFC-063: on a schema field with an `action.*` role, invoking the verb loses state the operator cannot restore from the client (configuration, stored items, counters, sessions, uptime); on a writable layout field, writing it has that effect. Rendering metadata only: a client MUST confirm-gate (RENDERING.md §8.4 `trigger`), a hub MUST NOT change wire behavior on it. Per-option form: schema-field `destructive_options` (SPEC §8.8).
}  // namespace setting_flags

namespace pairing_modes {
inline constexpr uint8_t knock_approve = 1u << 0;  // PRIMARY and capability-agnostic: bare PAIR_REQ with no proof -> bounded pending list (pairing_pending_max) exposed as protocol state (0x000A/0x000B) -> ANY `configure` session approves {instance_id, role}. The joiner needs one button and no display; the trusted surface is any configure client, which kills the circular 'the WebUI is trusted because it's the WebUI' dependency. RECOMMENDED partly because its approval surface shows the knocker's identity on hardware the attacker does not control.
inline constexpr uint8_t pin_proof = 1u << 1;  // the HMAC-PIN flow, for keyboard-bearing joiners when no configure session exists. HONESTY CLAUSE (normative): 4 digits = 10^4 offline HMACs, so a passive observer of the exchange can brute-force it. Acceptable for the v1 threat model (casual/drive-by prevention) and MUST be stated plainly. SPAKE2 is the reserved v2 upgrade: not v1, because WebCrypto has no PAKE and mandating it would exile the browser client.
inline constexpr uint8_t push_to_pair = 1u << 2;  // PHYSICAL-PRESENCE proof opens a short SINGLE-GRANT window. The spec requires the PROOF, not a GPIO; minimum hardware is NONE, because the power cord is the button: factory-fresh (zero configure tokens) boots claimable and the first knock gets `configure` (possession is root); later, N=3 consecutive boots with uptime <10 s opens the window (NVS counter only; cannot collide with a session, since any power loss already stops motion and forces re-home). A hub with a real button MAY bind it: a UX upgrade, never required. FACTORY RESET MUST BE A HARDER GESTURE than opening pairing.
inline constexpr uint8_t cable = 1u << 3;  // RFC-121 (§12.2): a token granted at once to a PAIR_REQ on a serial or in-process binding, which is configure without exception (H16). Recorded so the owner sees which tokens were minted over a cable.
}  // namespace pairing_modes

namespace beacon_flags {
inline constexpr uint8_t pairing_window_open = 1u << 0;  // a §12.3 association window is open (the original BEACON pairing flag)
inline constexpr uint8_t datagram_estop = 1u << 1;  // this hub accepts ESTOP frames from any peer on its channel (the RFC-053 item 2b mirror bit, ratified by RFC-075)
inline constexpr uint8_t accessory_host = 1u << 2;  // RFC-075: this hub runs the ESP-NOW spoke and accepts accessory joins (§13.3.1, §8.10)
inline constexpr uint8_t estop_latched = 1u << 3;  // RFC-075: this hub's safety snapshot (0x0003) shows ESTOP latched right now; an accessory hearing it enters safe_estop. The 1 Hz loss-recovery path for an accessory that missed every ESTOP repeat.
}  // namespace beacon_flags

namespace ble_adv_flags {
inline constexpr uint8_t pairing_window_open = 1u << 0;  // a §12.3 association window is open right now (same meaning as the 0x17 BEACON pairing-open flag, ESP-NOW's equivalent)
inline constexpr uint8_t ws_available = 1u << 1;  // the hub currently has a live IP and a listening WebSocket port, and the record carries its endpoint (RFC-121 tail, a hint: private and link-local addresses only, identity from WELCOME hub_instance_id). Clear outside config mode means offline, never needs setup.
inline constexpr uint8_t config_mode = 1u << 2;  // RFC-079, RFC-121 (§13.4.1): the hub is in config mode, entered by a deliberate physical gesture (device-defined) or by its own policy: BLE + USB serial sessions on the provisioning catalog (WELCOME identity key 7 true), no WebSocket, no softAP, left only by reboot; only the gesture entry grants configure to the first knock. A client SHOULD mark the hub 'needs setup' and open on ui_categories 15 setup.
}  // namespace ble_adv_flags

namespace discover_reply_flags {
inline constexpr uint8_t pairing_window_open = 1u << 0;  // a §12.3 association window is open right now (the 0x17 BEACON flag's meaning, plus the endpoint)
inline constexpr uint8_t datagram_estop = 1u << 1;  // RFC-053 item 2b: this hub honors an ESTOP frame on this UDP port right now (the setting's live value), so a sessionless sender learns at setup whether its ESTOP will be heard; the BEACON bit1 mirror
}  // namespace discover_reply_flags

namespace plan_flags {
inline constexpr uint8_t shaped = 1u << 0;  // the planner trimmed a knot toward the previous one to fit the ceilings (amplitude gives, time never)
inline constexpr uint8_t stretched = 1u << 1;  // the knot lands after its commanded time: a jog's fastest move, or the newest knot finishing late
inline constexpr uint8_t clamped = 1u << 2;  // a ceiling or the travel window changed the command
}  // namespace plan_flags

namespace field_roles {
inline constexpr std::string_view limit_jog_speed = "limit.jog.speed";  // speed ceiling of the JOG (manual) limit set: jog moves and the override `return` run at it. CEILING, never a target. RFC-085 renamed it from limit.user.speed.
inline constexpr std::string_view limit_jog_accel = "limit.jog.accel";  // accel ceiling of the jog limit set. RFC-085 renamed it from limit.user.accel.
inline constexpr std::string_view limit_input_speed = "limit.input.speed";  // speed ceiling of the INPUT (machine-driven: patterns, streams, TCode) limit set
inline constexpr std::string_view limit_input_accel = "limit.input.accel";  // accel ceiling of the input limit set
inline constexpr std::string_view limit_input_jerk = "limit.input.jerk";  // jerk ceiling of the input limit set
inline constexpr std::string_view geometry_max_travel = "geometry.max_travel";  // the configured travel ceiling: how far the machine's rail geometry allows it to search/move (0x0081 max_rail is the worked example: also the sensorless-homing search sweep bound). Distinct from window.min/max, which is the operator-chosen SUB-range within this travel.
inline constexpr std::string_view geometry_measured_travel = "geometry.measured_travel";  // the usable travel a real home actually measured between the two hard stops, as opposed to geometry.max_travel's configured ceiling. Zero/absent-of-meaning until the first successful home this session, and again from a change of axis.steps_per_mm until the next one (RFC-125); a client MUST NOT treat zero as a real measurement.
inline constexpr std::string_view window_min = "window.min";  // stroke window lower bound. Limits normalized against the window are window-relative and therefore MOVE when it does: which is exactly why this is a STATE field and not a one-shot WELCOME value.
inline constexpr std::string_view window_max = "window.max";  // stroke window upper bound
inline constexpr std::string_view telemetry_position = "telemetry.position";  // live actuator position
inline constexpr std::string_view telemetry_target = "telemetry.target";  // RFC-032: the position the machine is currently COMMANDED to, as opposed to telemetry.position which is where it measurably is. Lag is deliberately NOT a role: it is target - position, computed client-side: registering a third field for a subtraction would invite two sources of truth for one number. On an EVENT body field (SPEC §8.8, §9.4, RFC-122) it is the target as commanded at emit time, in mm, bound within that entry.
inline constexpr std::string_view telemetry_velocity = "telemetry.velocity";  // live actuator velocity
inline constexpr std::string_view telemetry_current = "telemetry.current";  // motor/drive current
inline constexpr std::string_view telemetry_power_bus = "telemetry.power.bus";  // DC bus voltage or power
inline constexpr std::string_view telemetry_temp = "telemetry.temp";  // a temperature reading; the field's own name/unit says which
inline constexpr std::string_view telemetry_uptime = "telemetry.uptime";  // hub uptime
inline constexpr std::string_view telemetry_sample_time = "telemetry.sample_time";  // RFC-113 (§9.1, §7.2): the hub time at which every other field of the same layout was sampled: u32 microseconds (unit_ids 24 us), wrapping under §7.2's STREAM rule. At most one per layout, and only on a periodic STATE channel (max_rate_hz > 0): on an on-change channel a fresh stamp makes every refresh a change and defeats conflation. An accessory declaration (§17.1.1) MUST NOT carry it: an accessory runs no CLOCK. Consumed, never drawn as a value: a declaration ranks it diagnostic. A client SHOULD time the snapshot by it, through its CLOCK offset, rather than by its arrival.
inline constexpr std::string_view identity_name = "identity.name";  // the writable machine-name setting (RFC-026 tier 2, str16/str32). Its READ-ONLY twin is WELCOME identity.hub_name.
inline constexpr std::string_view meta_enabled_mask = "meta.enabled_mask";  // RFC-009.4: a bitfield8 field whose bit i gates the i-th setting-annotated field of the SAME layout. On-change, retained, conflated: every client grays from one ground truth. Disabled means GRAY, never hide.
inline constexpr std::string_view meta_trial_pending = "meta.trial_pending";  // RFC-099 (§8.8): a bitfield8 field whose bit i marks the i-th setting-annotated field of the SAME layout as holding a TRIAL value (cbor_keys 51), any session's: indexed exactly as meta.enabled_mask. On-change, retained. A set bit means the effective value shown is not the stored one and reverts when its trial ends.
inline constexpr std::string_view meta_reset_gen = "meta.reset_gen";  // RFC-019: increments on every applied reset in this counter group, so ALL subscribers observe the reset, not just the sender who asked for it.
inline constexpr std::string_view pattern_running = "pattern.running";  // whether the built-in (classic) pattern generator is currently driving the machine. The advanced generator has its own advgen.running (RFC-093).
inline constexpr std::string_view pattern_select = "pattern.select";  // which built-in pattern the generator plays; options are the device's pattern names, index-aligned with the wire value
inline constexpr std::string_view pattern_speed = "pattern.speed";  // pattern generator speed knob, as a percentage of its own range
inline constexpr std::string_view pattern_depth = "pattern.depth";  // pattern generator depth knob: how far into the stroke window it reaches
inline constexpr std::string_view pattern_stroke = "pattern.stroke";  // pattern generator stroke-length knob, as a percentage of the available depth
inline constexpr std::string_view pattern_sensation = "pattern.sensation";  // pattern generator character knob; what it changes depends on the selected pattern
inline constexpr std::string_view command_position = "command.position";  // RFC-032: INTENT field carrying a commanded ABSOLUTE target position in the channel's own unit. A client that finds it MAY render a positional control (rail, tape, slider) and send the value on that field's channel.
inline constexpr std::string_view axis_flipped = "axis.flipped";  // RFC-088 (§9.6): a stored, writable bool (or two-option select) setting: the rail's direction flip. On, position 0 is the far end; the hub mirrors telemetry, the travel window and every c2h target against geometry.measured_travel. A change is refused SOURCE_CONFLICT while a source owns the rail, NOT_HOMED while unhomed, INTERLOCK under override or in motion. Rendered as the confirm-gated Flip toggle on the axis control row.
inline constexpr std::string_view axis_steps_per_mm = "axis.steps_per_mm";  // RFC-125 (§9.6): a stored, writable f32 setting: the motor command pulses the hub's emitter counts (steps, quadrature edges) per mm of carriage travel. Catalog min > 0; unit string steps/mm, no unit_id. A change unhomes: homed clears, home_required sets, geometry.measured_travel reads 0 until the next completed home; mm settings are not rescaled. Refused SOURCE_CONFLICT while a source owns the rail, then INTERLOCK under override, in motion or during a home cycle, whole; accepted unhomed and under ESTOP; no trial (UNSUPPORTED_OP). Rendered confirm-gated, with optional calculators (RENDERING §10.3).
inline constexpr std::string_view axis_max_speed = "axis.max_speed";  // RFC-125 (§9.6): read-only f32, mm/s (unit_ids 1 mm_s): the axis's top speed at the current axis.steps_per_mm, the highest speed the hub plans. Not a limit set, never adopted into a control. Every stored speed ceiling is effective at the lower of its stored value and this; the hub never rewrites a stored ceiling for it. Published always, capped or not, so a client can estimate the cap at a new scale.
inline constexpr std::string_view input_target = "input.target";  // RFC-071: the commanded position of a motion-input sample or segment, in the field's own unit and scale. REQUIRED on a c2h STREAM entry that accepts motion.
inline constexpr std::string_view input_velocity = "input.velocity";  // RFC-071: a samples-kind point's instantaneous velocity hint. Optional; a client that does not understand it leaves the field at its unspecified sentinel (§5.4).
inline constexpr std::string_view input_duration = "input.duration";  // RFC-071: a segments-kind sample's commanded time extent
inline constexpr std::string_view input_end_velocity = "input.end_velocity";  // RFC-071: a segments-kind sample's velocity at its end (the §9.6 handoff); its type minimum means unspecified (RFC-058)
inline constexpr std::string_view plan_start = "plan.start";  // normalized start position of the segment in flight
inline constexpr std::string_view plan_end = "plan.end";  // normalized end position of the segment in flight
inline constexpr std::string_view plan_current = "plan.current";  // normalized current position along the plan
inline constexpr std::string_view plan_velocity = "plan.velocity";  // current planned velocity
inline constexpr std::string_view plan_elapsed = "plan.elapsed";  // elapsed time within the segment in flight
inline constexpr std::string_view plan_duration = "plan.duration";  // total duration of the segment in flight
inline constexpr std::string_view plan_latency = "plan.latency";  // RFC-059: optional live telemetry twin of a grant's schedule_latency_us (cbor key 49), for diagnostics and generic renderers. Not required for conformance.
inline constexpr std::string_view plan_style = "plan.style";  // which planning style produced the segment; options are the device's style names, index-aligned with the wire value
inline constexpr std::string_view plan_flags = "plan.flags";  // RFC-100 (§8.8): bitfield8, bits per plan_flags: set when a segment plans, from that plan, cleared when the next segment plans clean, zero while no plan is in flight. A segment planned ahead of its start sets it then, up to one schedule horizon early. A client reads the plan as infeasible when any of bits 0-2 is set; there is no plan.feasible role (one field, one source of truth).
inline constexpr std::string_view advgen_running = "advgen.running";  // RFC-093: bool, the advanced generator's own run/stop (essential binding of generator-advanced). The advanced generator is a separate §11.4 source: starting it while the classic generator (pattern.running) owns the rail is refused SOURCE_CONFLICT until that one stops, and vice versa. No auto-handoff.
inline constexpr std::string_view advgen_master = "advgen.master";  // RFC-081: overall rate scale of the advanced program, percent of its own range
inline constexpr std::string_view advgen_depth_max = "advgen.depth_max";  // RFC-081: the deep stroke bound the program swings to, percent of the stroke window
inline constexpr std::string_view advgen_depth_min = "advgen.depth_min";  // RFC-081: the shallow stroke bound the program swings to, percent of the stroke window
inline constexpr std::string_view advgen_speed_in = "advgen.speed_in";  // RFC-081: inward stroke speed base
inline constexpr std::string_view advgen_speed_out = "advgen.speed_out";  // RFC-081: outward stroke speed base
inline constexpr std::string_view advgen_accel_in = "advgen.accel_in";  // RFC-081: inward acceleration base
inline constexpr std::string_view advgen_accel_out = "advgen.accel_out";  // RFC-081: outward acceleration base
inline constexpr std::string_view advgen_dwell_crest = "advgen.dwell_crest";  // RFC-095: hold at the deep bound (advgen.depth_max) after the inward half completes and before the reversal, unit strokes (the period of one stroke as the clock, two decimals), 0 = no hold. Additive: the stroke period grows by the dwell, the moving halves keep their speed and acceleration, and one stroke on the modulators' clock (RFC-066) is the whole cycle, both dwells included. A modulator whose mod_target is a dwell varies it per stroke. Optional binding of generator-advanced.
inline constexpr std::string_view advgen_dwell_trough = "advgen.dwell_trough";  // RFC-095: hold at the shallow bound (advgen.depth_min) after the outward half completes and before the reversal, unit strokes (the period of one stroke as the clock, two decimals), 0 = no hold. Additive, as advgen.dwell_crest. Optional binding of generator-advanced.
inline constexpr std::string_view mod_amount = "mod.amount";  // RFC-066: how far the modulator swings its target, in the target's terms; 0 = no modulation
inline constexpr std::string_view mod_rise = "mod.rise";  // RFC-066: duration of the rising leg of the cycle (field unit: strokes or seconds)
inline constexpr std::string_view mod_hold = "mod.hold";  // RFC-066: dwell at the top of the cycle (field unit: strokes or seconds)
inline constexpr std::string_view mod_fall = "mod.fall";  // RFC-066: duration of the falling leg of the cycle (field unit: strokes or seconds)
inline constexpr std::string_view mod_rest = "mod.rest";  // RFC-066: dwell at the bottom of the cycle (field unit: strokes or seconds)
inline constexpr std::string_view mod_phase = "mod.phase";  // RFC-066: offset of this modulator's cycle start (field unit: strokes or seconds)
inline constexpr std::string_view mod_shape = "mod.shape";  // RFC-066: optional select naming the cycle shape; absent = the cycling trapezoid (rise, hold, fall, rest)
inline constexpr std::string_view osc_enabled = "osc.enabled";  // RFC-103: bool, the oscillator runs. Never persisted (false at boot); cleared by the hub when the session that set it ends by any §6.9 door, the deadman included.
inline constexpr std::string_view osc_frequency = "osc.frequency";  // RFC-103, RFC-112: f32, Hz, 0 .. WELCOME limits osc_max_hz (key 7), clamped: the hub's frequency cap, chosen from what its input ceilings let a sine render (§9.7). The moving part of one cycle takes 1 / frequency; dwells stretch the period beyond it. Driven by osc.frequency.drive.
inline constexpr std::string_view osc_amplitude = "osc.amplitude";  // RFC-103, RFC-112: f32, mm: the PEAK displacement from the planned position (the swing is twice it), 0 .. the field's catalog max, which it MUST declare: the hub's amplitude ceiling, chosen from what its input ceilings let a sine render (§9.7). Static: no window, travel or flip change rescales or rewrites it. What the ceilings and the window leave of it is osc.amplitude_effective. Driven by osc.amplitude.drive.
inline constexpr std::string_view osc_dwell_crest = "osc.dwell_crest";  // RFC-103: f32, two decimals, 0 = no hold: the share of the moving cycle (1 / frequency) held at the crest, added to it as RFC-095's dwells add to a stroke, so the period becomes (1 + dwell_crest + dwell_trough) / frequency and the moving halves keep their speed. A dwelled sine renders its halves as rest-to-rest quintics.
inline constexpr std::string_view osc_dwell_trough = "osc.dwell_trough";  // RFC-103: f32, two decimals, 0 = no hold: the share of the moving cycle held at the trough, as osc.dwell_crest. A dwelled sine is the oscillator's one square-ness (RFC-112).
inline constexpr std::string_view osc_frequency_drive = "osc.frequency.drive";  // RFC-103: select over osc_drives: what sets osc.frequency. fixed = the field's own value (the bounds unused); speed, position = the planned motion the oscillator rides; axis = the osc.drive stream's frequency field. The other three map the drive's input through osc.frequency.in_min/in_max/out_min/out_max as §8.11's linear_clamp, the output clamped into 0 .. osc_max_hz.
inline constexpr std::string_view osc_frequency_in_min = "osc.frequency.in_min";  // RFC-103: f32, the drive's input at which osc.frequency reads out_min (the drive's own unit: telemetry.velocity's for speed, telemetry.target's for position, 0 .. 1 for axis)
inline constexpr std::string_view osc_frequency_in_max = "osc.frequency.in_max";  // RFC-103: f32, the drive's input at which osc.frequency reads out_max; in_min != in_max
inline constexpr std::string_view osc_frequency_out_min = "osc.frequency.out_min";  // RFC-103: f32, Hz, the frequency at in_min
inline constexpr std::string_view osc_frequency_out_max = "osc.frequency.out_max";  // RFC-103: f32, Hz, the frequency at in_max
inline constexpr std::string_view osc_amplitude_drive = "osc.amplitude.drive";  // RFC-103, RFC-112: select over osc_drives: what sets osc.amplitude, as osc.frequency.drive; axis = the osc.drive stream's amplitude field; the output clamped into 0 .. osc.amplitude's catalog max, mm.
inline constexpr std::string_view osc_amplitude_in_min = "osc.amplitude.in_min";  // RFC-103: f32, the drive's input at which osc.amplitude reads out_min (the drive's own unit, as osc.frequency.in_min)
inline constexpr std::string_view osc_amplitude_in_max = "osc.amplitude.in_max";  // RFC-103: f32, the drive's input at which osc.amplitude reads out_max; in_min != in_max
inline constexpr std::string_view osc_amplitude_out_min = "osc.amplitude.out_min";  // RFC-103, RFC-112: f32, mm, in osc.amplitude's range (the same min and max), the amplitude at in_min
inline constexpr std::string_view osc_amplitude_out_max = "osc.amplitude.out_max";  // RFC-103, RFC-112: f32, mm, in osc.amplitude's range (the same min and max), the amplitude at in_max
inline constexpr std::string_view osc_active = "osc.active";  // RFC-103: STATE bool: the oscillator is enabled and rendering a nonzero amplitude this instant. False under PAUSE and ESTOP.
inline constexpr std::string_view osc_amplitude_effective = "osc.amplitude_effective";  // RFC-103, RFC-112: STATE f32, mm: the peak the ceilings and the window left after shaping (the oscillator yields first), 0 while inactive. Where shaping cut it, plan.flags bit2 clamped (RFC-100) is set.
inline constexpr std::string_view store_slot = "store.slot";  // RFC-089 (§8.7): uint, the item's slot in the writer's store. Required by load, delete and rename; optional on save (absent, the hub picks a free slot and ECHO `applied` carries it; no free slot is INVALID_VALUE with a detail naming the store full). Binds within the entry carrying the action.store op select.
inline constexpr std::string_view store_name = "store.name";  // RFC-089 (§8.7): text, the item's name, fitting the store's name_max. Required by save and rename. Binds within the entry carrying the action.store op select.
inline constexpr std::string_view store_item = "store.item";  // RFC-089 (§8.7): byte string carrying one whole store-item document (the blob_keys map: slot, name, kind, payload, optional digest), never the bare payload. Optional on save (absent, the hub captures live state; a store with no live state to capture requires it). Its slot and name MUST equal store.slot and store.name, else INVALID_VALUE. One frame: an item past the binding's max_frame is FRAME_TOO_LARGE. Binds within the entry carrying the action.store op select.
inline constexpr std::string_view color_red = "color.red";  // RFC-083: writable numeric red channel of one color group; color.red/green/blue together trigger the `color` archetype (all three essential)
inline constexpr std::string_view color_green = "color.green";  // RFC-083: writable numeric green channel of one color group
inline constexpr std::string_view color_blue = "color.blue";  // RFC-083: writable numeric blue channel of one color group
inline constexpr std::string_view datetime_moment = "datetime.moment";  // RFC-083: a scheduled moment in HUB TIME: whole seconds in the hub's §7.1 timebase (unit_ids hub_s), never Unix epoch. Valid for the current boot_id; a client re-arms after a hub reboot. Triggers the `datetime` archetype.
inline constexpr std::string_view datetime_start = "datetime.start";  // RFC-083: interval start, hub time seconds (as datetime.moment); with datetime.end in one group triggers the `datetime` archetype
inline constexpr std::string_view datetime_end = "datetime.end";  // RFC-083: interval end, hub time seconds (as datetime.moment)
inline constexpr std::string_view source_background_run = "source.background_run";  // bool, `setting_key`-annotated: whether THIS autonomous source keeps running when its owning session ends. false (DEFAULT) = the source stops when its controlling session ends. true = the source deliberately continues in the background, reachable only by the role-exempt pause/estop ops (§11.1, §11.2) from any session. Applies to any hub-autonomous source, never to a command-driven one.
}  // namespace field_roles

namespace channel_roles {
inline constexpr std::string_view events_anomaly = "events.anomaly";  // EVENT entry: edges reporting the machine did something other than what it was asked (a clamped command, a trimmed knot, a piece over a ceiling, a refused knot). A client giving anomalies a dedicated surface MUST bind by this role or core identity, never by name.
inline constexpr std::string_view anomaly_summary = "anomaly.summary";  // STATE entry: the latched counters twin of an events.anomaly channel (§9.4 duality rule), so the event log and its counters bind together.
inline constexpr std::string_view osc_drive = "osc.drive";  // RFC-103, RFC-112: c2h samples-kind STREAM entry, the external axis driving the oscillator. The role fixes the layout: amplitude (f32, 0 .. 1, a norm, never a length) then frequency (f32, 0 .. 1), each mapped through its parameter's own bounds where that parameter's drive is axis. Carries no input.target, so it is never motion input and never owns the rail. Quiet for stream_quiet_release_ms, an axis-driven parameter reads 0. The reference hub names its entry osc-drive.
}  // namespace channel_roles

enum class NackCode : uint16_t {
    MALFORMED = 0x0000,  // undecodable frame/CBOR
    UNSUPPORTED_VERSION = 0x0001,  // HELLO proto_ver not servable
    FRAME_TOO_LARGE = 0x0002,  // exceeds negotiated max_frame
    PROFILE_VIOLATION = 0x0003,  // CBOR not in deterministic profile
    BUSY = 0x0100,  // refused per-request work (concurrent blob transfers, §8.4 row 4); carries retry_after_ms. RFC-055 moved session admission to HUB_AT_CAPACITY; a client meeting BUSY on a HELLO (a pre-RFC-055 hub) treats it as HUB_AT_CAPACITY.
    UNAUTHORIZED = 0x0101,  // token invalid/revoked
    NOT_CONTROLLER = 0x0102,  // control op without controller role
    PAIRING_REQUIRED = 0x0103,  // controller requested, no token, pairing window closed
    PAIRING_DENIED = 0x0104,  // bad pin_proof or pairing window closed
    SESSION_EVICTED = 0x0105,  // admin kick (GOODBYE code). RFC-051 narrowed this from slow-consumer stalls, which now PARK the session instead of evicting it (see never_shed_stall_eviction_ms) — distinct from DUPLICATE_INSTANCE, which already had its own code for the other eviction door.
    DUPLICATE_INSTANCE = 0x0106,  // instance_id already in live session; old session evicted instead: see §6.8
    NORMAL_CLOSURE = 0x0107,  // clean voluntary teardown (GOODBYE code, either direction): not an error
    DEADMAN_TIMEOUT = 0x0108,  // hub-initiated session teardown: silence exceeded the deadman window (§11.3, GOODBYE code)
    REBOOTING = 0x0109,  // hub is committing a change by rebooting and is closing every session first (RFC-020/022.2, GOODBYE code). Preceded by an ECHO carrying reboot_in_ms, or by nothing for a hub's own policy reboot (RFC-121, §13.4.1: never while a motion source runs); on return the changed boot_id tells clients what happened.
    READY_TIMEOUT = 0x010A,  // session never sent CATALOG_READY within catalog_ready_timeout_ms (RFC-015, GOODBYE code). Needed because liveness reaping NEVER fires on a client that PINGs happily but never finishes adopting the catalog: it would hold a slot forever with both planes gated shut.
    NOT_READY = 0x010B,  // frame refused because the session has not sent CATALOG_READY yet (RFC-015). READY gates BOTH planes: pre-READY INTENTs are NACK'd, not queued, because a client acting before it has adopted the retained safety latch breaks §11.5(2).
    IDLE_REAPED = 0x010C,  // RFC-039.4: hub-initiated teardown of a NON-OWNING session that fell silent past idle_reap_multiplier x ping_interval_idle_ms (RFC-024, GOODBYE code). Distinct from DEADMAN_TIMEOUT on purpose: reaping a dark viewer is housekeeping with zero motion consequence, and before this code existed it was reported with the motion-safety code: a reaped dashboard read as a deadman event in every log and client. RFC-042: silence no longer reaches this code directly; it marks a session STALE instead (session_event_kinds.4), so the reference hub no longer emits DEADMAN_TIMEOUT or IDLE_REAPED for silence; both stay registered for a hub/policy combination that still wants to terminate outright.
    SLOT_RECLAIMED = 0x010D,  // RFC-042: a HELLO that would otherwise NACK HUB_AT_CAPACITY (BUSY before RFC-055) instead evicted a STALE session to make room (lowest access tier first, tie-break longest continuously stale): best-effort GOODBYE code, since the reclaimed session was stale for a reason and may never receive it. Distinguishable from SESSION_EVICTED (admin kick only, since RFC-051) and from DEADMAN_TIMEOUT/IDLE_REAPED (which no longer fire for silence at all).
    HUB_AT_CAPACITY = 0x010E,  // RFC-055 (§6.3): HELLO refused because max_sessions are in use (incumbents are never degraded to admit a newcomer). REQUIRES retry_after_ms; usable as a GOODBYE code. A client MUST NOT retry sooner and MUST apply jitter.
    HUB_SHEDDING = 0x010F,  // RFC-055 (§6.3): HELLO or connection refused because the hub is protecting itself (resource pressure, stalled handshakes, a shedding policy). REQUIRES retry_after_ms; usable as a GOODBYE code. Never applies to ESTOP or its connectionless forms.
    UNKNOWN_CHANNEL = 0x0200,  // channel id not in catalog
    ACCESS_DENIED = 0x0201,  // channel access level above session role
    CLASS_MISMATCH = 0x0202,  // e.g. SUBSCRIBE to an INTENT channel
    SUB_LIMIT = 0x0203,  // per-session subscription cap reached
    SUBSCRIBE_REJECTED = 0x0204,  // RFC-033.2: the SUBSCRIBE frame as a WHOLE could not be processed (undecodable, or more wishes than max_subscriptions_per_frame): as opposed to the per-channel codes above, which reject one wish and grant the rest. `detail` carries the reason. Exists because the alternative was observed silence: a dropped SUBSCRIBE leaves a healthy-looking LIVE session with zero STATE, which presents as a client rendering bug and cost two debugging nights.
    CHANNEL_WITHDRAWN = 0x0205,  // RFC-077 (§8.6): UNSOLICITED, one per withdrawn subscription or publication grant, carrying `channel_id`, when a user-space channel is removed (an accessory forgotten or its declaration replaced). Silence is not an option: a subscription that silently stops presents as a rendering bug.
    CONFLICT = 0x0300,  // precondition (cfg_gen CAS) failed
    RATE_LIMITED = 0x0301,  // ingress intent rate exceeded
    INVALID_VALUE = 0x0302,  // outside schema min/max or wrong type; also a store import whose kind or size the hub refuses (RFC-021.5)
    UNSUPPORTED_OP = 0x0303,  // intent op not implemented on this hub
    NETWORK_JOIN_FAILED = 0x0304,  // RFC-069: a provisioning `wifi_join` (§13.9) did not join (wrong passphrase, no such network, timeout). `detail` MUST NOT contain either credential. The hub's prior network configuration stays in effect.
    ACCESSORY_OFFLINE = 0x0305,  // RFC-076 (§8.10): a write to a paired accessory that is not reachable right now (absent, or no answer after the §13.3 retransmits). Its channels stay in the catalog; it is offline, not gone.
    ACCESSORY_CAPACITY = 0x0306,  // RFC-077 (§8.10): accessory-admin window_open refused because the host has no free slice, no free peer entry, or less budget than the smallest legal declaration (the status entry plus one channel).
    TRIAL_CONFLICT = 0x0307,  // RFC-099 (§9.3): a write, trial or durable, to a key in ANOTHER session's open trial set. The whole intent is refused, no key applied. Retry after that trial is committed or reverted (meta.trial_pending shows it). Not SOURCE_CONFLICT: that is a safety-range code naming a motion source.
    ESTOP_ACTIVE = 0x0400,  // refused while e-stop latched
    NOT_HOMED = 0x0401,  // motion intent before homing
    INTERLOCK = 0x0402,  // hub-specific safety interlock
    SOURCE_CONFLICT = 0x0403,  // another session owns this arbiter source
    TAKEOVER_REQUIRED = 0x0404,  // control exists; retry with takeover flag
    CLEAR_REFUSED = 0x0405,  // e-stop clear conditions not met (§11.2)
    CHUNK_UNAVAILABLE = 0x0500,  // blob chunk index out of range, or a store/slot that does not exist WITHIN a registered namespace (generalized from 'catalog chunk' by RFC-021; the catalog is now namespace 0). An unregistered NAMESPACE itself is the more specific INVALID_NAMESPACE (0x0504, RFC-049e): this code no longer covers that case.
    REASSEMBLY_TIMEOUT = 0x0501,  // fragment reassembly abandoned (5 s)
    ETAG_MISMATCH = 0x0502,  // static-profile client etag != hub catalog etag
    BLOB_REFUSED = 0x0503,  // RFC-039.2: a RECEIVER refusing a declared blob (total_bytes over its reassembly budget), sent as a GOODBYE code by the client rather than idling in a half-session. The observed failure: a client's DoS-guard cap silently refused a grown catalog's transfer header and the session went LIVE WITH NO CATALOG: no error anywhere, every STATE frame undecodable, READY_TIMEOUT eventually killing it 15 s later and blaming the client. Refusal is legal; SILENT refusal is not.
    INVALID_NAMESPACE = 0x0504,  // RFC-049e: a BLOB_REQ naming a `blob.ns` value not in the registered `blob_namespaces` table (0 catalog / 1 store; 128-255 device-defined are legal too: only a value truly outside every registered/device range trips this). Split out of CHUNK_UNAVAILABLE so a client can tell 'namespace does not exist' from 'namespace exists, item does not' (§18-8's panel-flagged gap) instead of receiving the same code for both. Same range as its siblings because it is a transfer-request refusal, not a new error class. Implementation: Phase D.
};

namespace limits {
inline constexpr uint32_t header_bytes = 8;
inline constexpr uint32_t min_transport_payload = 242;
inline constexpr uint32_t catalog_chunk_payload = 192;
inline constexpr uint32_t blob_chunks_in_flight = 4;
inline constexpr uint32_t bundle_max_samples = 32;
inline constexpr uint32_t bundle_max_span_ms = 20;
inline constexpr uint32_t segment_t_off_unit_us = 100;
inline constexpr uint32_t seq_width_bits = 16;
inline constexpr uint32_t seq_newer_window = 32768;
inline constexpr uint32_t frag_reassembly_timeout_ms = 5000;
inline constexpr uint32_t frag_max_concurrent_per_session = 2;
inline constexpr uint32_t idempotency_ring_depth = 32;
inline constexpr uint32_t intent_ingress_default_per_s = 50;
inline constexpr uint32_t stream_ingress_overage_nack_per_s = 5;
inline constexpr uint32_t event_queue_depth_per_subscriber = 16;
inline constexpr uint32_t never_shed_stall_eviction_ms = 2000;
inline constexpr uint32_t catalog_chunk_gap_timeout_ms = 500;
inline constexpr uint32_t busy_retry_after_default_ms = 2000;
inline constexpr uint32_t ping_interval_holding_control_ms = 200;
inline constexpr uint32_t ping_interval_idle_ms = 1000;
inline constexpr uint32_t deadman_default_ms = 600;
inline constexpr uint32_t deadman_min_ms = 250;
inline constexpr uint32_t deadman_max_ms = 5000;
inline constexpr uint32_t stream_quiet_release_ms = 500;
inline constexpr uint32_t pairing_window_default_s = 120;
inline constexpr uint32_t pairing_pin_digits = 4;
inline constexpr uint32_t pairing_gesture_boot_count = 3;
inline constexpr uint32_t pairing_gesture_max_uptime_ms = 10000;
inline constexpr uint32_t token_bytes = 16;
inline constexpr uint32_t instance_id_bytes = 8;
inline constexpr uint32_t etag_bytes = 8;
inline constexpr uint32_t conformance_min_clients = 4;
inline constexpr uint32_t default_max_clients_ws = 8;
inline constexpr uint32_t default_max_clients_espnow = 4;
inline constexpr uint32_t default_max_clients_ble = 1;
inline constexpr uint32_t default_max_clients_serial = 1;
inline constexpr uint32_t estop_repeat_interval_ms = 50;
inline constexpr uint32_t estop_repeat_max = 20;
inline constexpr uint32_t clock_resync_interval_s = 10;
inline constexpr uint32_t probe_default_bytes = 8192;
inline constexpr uint32_t probe_max_duration_ms = 1500;
inline constexpr uint32_t catalog_max_entries = 256;
inline constexpr uint32_t catalog_max_entry_bytes = 4096;
inline constexpr uint32_t catalog_max_bytes = 1048576;
inline constexpr uint32_t max_subscriptions_per_session = 64;
inline constexpr uint32_t max_subscriptions_per_frame = 16;
inline constexpr uint32_t max_frame_ws = 512;
inline constexpr uint32_t max_frame_espnow = 250;
inline constexpr uint32_t max_frame_ble = 244;
inline constexpr uint32_t max_frame_serial = 512;
inline constexpr uint32_t catalog_ready_timeout_ms = 15000;
inline constexpr uint32_t idle_reap_multiplier = 3;
inline constexpr uint32_t schedule_horizon_max_ms = 1000;
inline constexpr uint32_t max_future_schedule_ms = 250;
inline constexpr uint32_t max_burst_multiple = 4;
inline constexpr int32_t segment_end_vel_unspecified = -32768;
inline constexpr float segment_dwell_span = 0.02f;
inline constexpr uint32_t desc_max_bytes = 128;
inline constexpr uint32_t nack_detail_max_bytes = 48;
inline constexpr uint32_t option_label_max_bytes = 24;
inline constexpr uint32_t preset_capacity_min = 32;
inline constexpr uint32_t preset_item_max_bytes = 4096;
inline constexpr uint32_t paired_devices_max = 8;
inline constexpr uint32_t trust_ledger_max_bytes = 1900;
inline constexpr uint32_t pairing_pending_max = 4;
inline constexpr uint32_t client_ver_max_bytes = 24;
inline constexpr uint32_t trust_ledger_name_max_bytes = 16;
inline constexpr uint32_t trust_ledger_kind_max_bytes = 16;
inline constexpr uint32_t hub_sig_timeout_ms = 3000;
inline constexpr uint32_t auth_attempts_max = 3;
inline constexpr uint32_t provision_join_timeout_ms = 20000;
inline constexpr uint32_t log_replay_depth_default = 32;
inline constexpr uint32_t spoke_beacon_interval_ms = 1000;
inline constexpr uint32_t spoke_deadman_ms = 5000;
inline constexpr uint32_t accessory_slice_ids = 32;
inline constexpr uint32_t relationships_max = 16;
inline constexpr uint32_t accessory_declaration_max_bytes = 4096;
inline constexpr uint32_t spoke_scan_dwell_ms = 150;
inline constexpr std::string_view ws_subprotocol = "valence.v1";
inline constexpr std::string_view group_section_separator = " / ";
}  // namespace limits

namespace udp_discovery {
inline constexpr uint32_t port = 22096;
inline constexpr std::string_view magic = "VLNC";
inline constexpr uint32_t reply_rate_limit_per_source_s = 1;
}  // namespace udp_discovery

namespace ble_identity {
inline constexpr std::string_view service_uuid = "56414C45-4E43-4531-8000-000000000001";
inline constexpr std::string_view write_char_uuid = "56414C45-4E43-4531-8000-000000000002";
inline constexpr std::string_view notify_char_uuid = "56414C45-4E43-4531-8000-000000000003";
inline constexpr uint32_t msd_company_id = 65535;
}  // namespace ble_identity

}  // namespace valence
