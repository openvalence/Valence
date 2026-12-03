# Valence Rendering — the UI Constitution

**Protocol:** `valence/1`
**Document version:** v1.0 (public)
**Status:** Normative. Every enumerable vocabulary in this document is frozen at the v1.0 tag (§14).
**Registry of record:** [`registry/registry.yaml`](registry/registry.yaml) — every numeric id in this document is a *view* of a registry section named in its heading. **On any conflict between this document and the registry, the registry wins**, exactly as [`SPEC.md`](SPEC.md) §5.7 rules for the wire protocol.
**Normative parent:** [`SPEC.md`](SPEC.md) §19 establishes this document as the client-rendering conformance companion. Read that section first if you have not.
**Origin:** [RFC-048](RFC-QUEUE.md#rfc-048--the-rendering-constitution-catalog-vocabulary-capability-interfaces-renderer-law) (operator direction 2026-07-27), landed in full at the v1.0 tag. See [`RFC-QUEUE.md`](RFC-QUEUE.md) for problem statement, rationale, and compatibility notes.

---

## 0. Reading this document

Clause numbering is `§<section>.<subsection>`, independent of SPEC.md's own numbering. RFC 2119 keywords (MUST/SHOULD/MAY) carry their normal force. Tables are normative unless a section says otherwise. Where the staging RFC used "operator ruling" or "REQUIRED" language, this document renders it as MUST; general design description renders as SHOULD or descriptive prose.

**This document describes rendering, never wire behavior.** Every fact about what a byte *means* lives in SPEC.md and the registry; this document is exclusively about what a conformant client *does with* what it has already decoded — which controls it builds, where they go, and how they behave across screen classes. A client that never reads a word of this document still interoperates correctly (SPEC §8.9's generic-rendering checklist is the floor); a client that reads all of it renders *consistently* with every other conformant client, on every hub either has ever met.

---

## 1. Scope and the derivation chain *(normative)*

A conformant renderer builds its whole surface from one catalog by walking a single derivation chain, left to right, no step skippable and no step app-specific:

**catalog entry → category (§3) → rank (§4) → archetype (§8) → widget pattern (§10) → region (§9) → page (§11)**

Every arrow is a *rule* stated in this document, not a per-app choice. Two conformant clients fed the same catalog and told the same renderer class (§12) produce the same page tree, differing only in the class's own projection behavior (glance vs. handheld vs. full). This is the single invariant the rest of the document exists to guarantee, and it is why "Valence describes what things **are**, never how they **look**" (SPEC §1-7) survives having a rendering constitution at all: nothing here is a pixel, a color, a margin, or a font. Everything here is a *binding* — which archetype, which region, which state — expressed **behaviorally**.

```mermaid
flowchart LR
    Entry([catalog entry]):::start
    Entry -->|"§3 WHERE"| Cat[category]
    Cat -->|"§4 HOW MUCH"| Rank[rank]
    Rank -->|"§8 derivation table"| Arch[archetype]
    Arch -->|"§10 recipe lookup"| Widget[widget pattern]
    Widget -->|"§9 placement"| Region[region]
    Region -->|"§11 composition rules"| Page[page tree]

    classDef start fill:#2b6cb0,stroke:#1a365d,color:#fff,stroke-width:2px
```

*No step is skippable and none is app-specific — the same catalog fed through this
chain on any conformant renderer produces the same page tree (§11's consistency
invariant). The chain runs once per catalog/etag; it does not loop.*

> DEMO-CANDIDATE: paste a real catalog entry and watch it walk the chain live
> — category, rank, archetype, widget pattern, region — ending in the
> actual rendered control.

---

## 2. Channel taxonomy and capability interfaces *(normative)*

### 2.1 Three tiers

Every channel a hub declares is exactly one of:

| Tier | Range / test | Meaning |
|---|---|---|
| **CORE** | `0x0001`–`0x007F` | Machine-unspecific protocol machinery. A channel that assumes a motor, an actuator, or any physical capability MUST NOT be CORE — CORE is the protocol talking about itself (sessions, safety framing, pairing, discovery). |
| **STANDARD** | device-defined id, well-known shape (§2.2) | Machine-agnostic **capability** channels. Declared per capability the hub actually has, not per machine kind: a hub with a current sensor exposes `power`; one without does not. |
| **DEVICE** | everything else | Wholly catalog-described. No client should expect to recognize it by shape; the settings metamodel (SPEC §8.8) and generic rendering (SPEC §8.9) are the whole story. |

The three tiers are a **classification of intent**, not a new wire mechanism — no frame changes, no new core-channel ids. A hub is conformant at the DEVICE tier alone; STANDARD is what turns "a client that renders any hub correctly" into "a client that renders an unmet hub **well**."

### 2.2 Well-known standard channels and capability interfaces

A hub SHOULD expose the well-known channel for any capability it has, carrying at minimum the field set below (extras are legal, append-only). This is SHOULD-level for existing hubs and MUST-level for hardware-hub-profile conformance from the v1.0 tag forward.

| Capability | Well-known surface | Minimal field set | Note |
|---|---|---|---|
| Linear axis | `motion` | `{position, target, speed}` | The guaranteed minimum a client builds "a very good UI for a machine it has never met" from. Extras append-only. |
| Power metering | `power` | `{watts, …}` | |
| Usage totals | `odometer` | totals, `aspect: total` (§5.1) | |
| **Pattern generator** (capability interface) | device-named STATE/INTENT pair | `{running, select(+options), speed?, depth?, stroke?, sensation?}` | The standard role set for a hub with a built-in generator. Optional roles render only when present. |
| **Advanced generator** — the fray-d shape (capability interface) | device-named STATE/INTENT pair | master state (the `advgen.*` roles, its own run/stop `advgen.running` among them, RFC-081/RFC-093) + modulators (RFC-066: entries carrying the `mod.*` roles, each attached by `mod_target` to the base control it rides) + preset store/roster | fray-d's design is the community gold standard; standardizing its *shape* means every advanced generator in the ecosystem speaks it and every client renders it, the same way VMotion is the standard planner. |
| Thermal | `thermal` | `{temp_actual, temp_setpoint?}` | Heaters are coming. |
| Battery | `battery` | `{percent, charging}` | Portable devices. |
| **Identify** (capability interface) | `action.identify`-tagged trigger | none — blink-to-find | Every device ecosystem needs a find-me op. |

**Parked, deliberately (not part of this landing):** per-axis instancing (a multi-axis question; the `0xCDSS` channel grid has runway for it either per-domain or per-slot, both additive) and actuator-type vocabulary (vibrators etc. — the self-describing catalog already carries them generically; a well-known `vibe` capability channel is a future small RFC when a real device exists). Neither absence blocks anything in this document.

---

## 3. Categories — the WHERE axis *(normative)*

`category` (registry `ui_categories`) answers **where a catalog entry lives** in the navigation tree. It is a stable numeric id, never a display string — labels are the renderer's business and are localizable. The set is designed complete and is **frozen at the v1.0 tag**: adding a category later was ruled out ("adding categories later makes things awful") in favor of a wide-open overflow bucket (`other`) and a vendor range. RFC-094, landed before the tag, is the last change to the set before it: it renamed 1 and retired 5 and 9.

| Id | Category | Tier | Contains |
|---|---|---|---|
| 1 | `generator` | 1 `machine` | Driving the machine now: the generators and patterns, move, streams (RFC-094; was `control`) |
| 2 | `motion` | 1 `machine` | Live physical telemetry; engine internals and calibration under subgroup Tuning (RFC-094) |
| 3 | `safety` | 1 `machine` | Faults, interlocks, e-stop state (the **stop affordance itself is rank-pinned**, §4 — not a menu item here) |
| 4 | `limits` | 1 `machine` | Window + ceilings |
| 5 | *retired* | | `library`, retired pre-tag by RFC-094: folded into `system` (13), subgroup Library. Never reissued |
| 6 | `playback` | 1 `machine` | Hub-local content transport: play/pause/seek/queue |
| 7 | `auxiliary` | 1 `machine` | Secondary actuators: heat, lube, suction, inflation |
| 8 | `automation` | 1 `machine` | Routines, schedules, scenes |
| 9 | *retired* | | `tuning`, retired pre-tag by RFC-094: folded into `motion` (2), subgroup Tuning. Never reissued |
| 10 | `hardware` | 1 `machine` | Geometry, drive config, sensors, homing |
| 11 | `network` | 2 `link` | WiFi/BLE state, endpoints, provisioning |
| 12 | `session` | 2 `link` | Clients, roles, ownership, pairing/trust |
| 13 | `system` | 1 `machine` | Diagnostics and configuration: power, thermals, memory, firmware, logs; stored content (presets, patterns, scripts, positions, profiles) under subgroup Library (RFC-094) |
| 14 | `other` | 1 `machine` | The defined overflow |
| 15 | `setup` | 1 `machine` | The machine's **commissioning** surface (RFC-079): every writable configuration a person needs to make the machine usable. Network credentials (the SPEC §13.9 `provisioning` channel), machine name (the settings channel carrying `identity.name`, split out if it shares a channel with unrelated settings, since `category` is entry-level), accessory pairing (the accessory-admin channel), and the machine's own geometry and ceilings (rail length, travel window, speed/accel/jerk ceilings, degree-to-mm ratio and the like). Pinout and board-level facts stay out of the catalog. How motor motion becomes machine motion is the owner's configuration, entered here, never firmware knowledge. A client that has not been taught id 15 renders it under `other` |

**Vendor range:** `0x40`–`0x7E` is reserved for vendor/device-defined categories, mirroring the retired `setting_categories`' device-defined tail — a hub declaring one MUST supply a label.

**Graceful-extension rule (MUST):** a client MUST render any category id it does not recognize — including a retired id (5, 9), a gap between `15` and the vendor range, and any vendor id it has not been taught — under `other`, using the catalog-provided label. **Never dropped.** This structural valve is what makes freezing the set safe (fifteen ids since RFC-079 added `setup`, thirteen live since RFC-094 retired 5 and 9, both before the tag): every future category, foreseen or not, is navigable on every client ever shipped.

A category MAY carry a free-text `subgroup` beneath it (today's `.group` strings become subgroups, SPEC §8.8). The category tree, in registry order, IS the navigation skeleton every renderer shares.

**Sections inside a category (RFC-096, informative).** The first ` / ` (space, solidus, space; registry `limits.group_section_separator`) in a `group` string separates a **section** from the card heading: `Tuning / Planner` is the card Planner in section Tuning, and a `group` without one is a card with no section. Only the first separator splits; a later one belongs to the card heading. A renderer MAY draw a section's cards together under one section heading, in catalog order within the section (§11), keying each card on the whole string; where a page puts sections among cards with none is the renderer's craft. A renderer that does not draw sections draws the whole string as the card heading, which still reads correctly — that graceful path is why this is a convention and not a field. It states membership, as `group` does, never layout (SPEC §1.2 item 7). The spelling lives in the registry so every hub, client and lint splits on one string; a hub that folds a category into a subgroup writes `<subgroup> / <card>` (AUTHORING.md §2).

**Navigation tiers (RFC-094, MUST).** Above the categories sit three tiers, registry `ui_nav_tiers`, and every `ui_categories` row names its tier:

| Id | Tier | Holds |
|---|---|---|
| 1 | `machine` | Things on the machine: every tier-1 category above, every vendor id, and every unrecognized id (it renders under `other`) |
| 2 | `link` | Things on or between the machine and its clients: `network` (11), `session` (12), and the renderer-provided views of the protocol itself (pairing, the session view, the `0x0008` log channel) |
| 3 | `client` | Renderer-local settings: display, plugins, saved hubs, an embedded server. No category and no catalog entry ever lands here |

A renderer orders its navigation as tiers in registry order, then categories in registry order within a tier, then subgroups within a category. The tier is not on the wire: it is the category's registry row, so a hub cannot move a category between tiers. The tier-2 views that are not catalog entries are placed by membership only; the spec names them and does not emit them. Tier labels, like category labels, are the renderer's and are localizable.

**Relationship to `setting_categories` (informative; corrected 2026-07-29):** retired. Phase C2 wired `ui_categories` onto catalog entries: entry key 10 now carries a `ui_categories` id — same wire key, new value vocabulary, a pre-tag restructuring the registry header permits. The five-value `setting_categories` is tombstoned in the registry (see the tombstone in [`registry/registry.yaml`](registry/registry.yaml)) and no consumer reads it; the shipped reference catalog emits `ui_categories` uniformly, and SPEC §18 item 23 records the wiring. An earlier revision of this paragraph deferred that wiring to "a later catalog-evolution RFC" — stale from the moment Phase C2 landed. [C-3 correction per operator ruling, 2026-07-29: ledger + shipped catalog win]

---

## 4. Ranks — the HOW MUCH axis *(normative)*

`rank` (registry `ui_ranks`) answers **how much a catalog entry matters by default**, per entry and per field. **Frozen at six values, v1.0.**

| Id | Rank | Meaning |
|---|---|---|
| 0 | `hero` | The machine's face. Surfaced by default on every class. |
| 1 | `control` | Everyday driving controls. Surfaced by default on handheld/full; one navigation step away on glance. |
| 2 | `detail` | Useful but not primary. Reachable, not surfaced. |
| 3 | `advanced` | The `advanced` bit's migration (SPEC §8.8 `setting_flags.advanced`) folded into this ladder. Hidden behind an advanced affordance by default; **never removed from the surface**. |
| 4 | `diagnostic` | Reachable on glance/handheld/full; not reachable at all only on a budget-constrained renderer that has explicitly chosen to omit it (§12). |
| 5 | `hidden` | Carried on the wire for compatibility. **Never rendered.** The honest home for an inert-but-released field. |

**Unknown-rank rule (MUST):** an unrecognized rank value renders as `detail`. A field with no rank annotation at all is likewise `detail` (undecorated legacy behavior, unchanged).

---

## 5. Value axes — aspect, scope, provenance *(normative)*

Three small, orthogonal vocabularies tag **what statistic a field is**, frozen at v1.0. Default when absent: `live` / `session` / `actual`.

### 5.1 `aspect` (registry `value_aspects`)

| Id | Aspect | Meaning |
|---|---|---|
| 0 | `live` | The value now. Default. |
| 1 | `peak` | Highest observed. |
| 2 | `min` | Lowest observed. |
| 3 | `mean` | Average observed. |
| 4 | `total` | Cumulative (an odometer figure). |
| 5 | `rate` | A derivative/frequency quantity. |

### 5.2 `scope` (registry `value_scopes`)

| Id | Scope | Meaning |
|---|---|---|
| 0 | `session` | Since this client connected. Default. |
| 1 | `lifetime` | Since the device was manufactured/last factory-reset. |
| 2 | `window` | A bounded rolling window (device-defined width). |

### 5.3 `provenance` (registry `value_provenance`)

| Id | Provenance | Meaning |
|---|---|---|
| 0 | `demand` | The raw requested value. |
| 1 | `planned` | The target the planner is currently aiming for. |
| 2 | `actual` | The measured value. Default. |

Provenance is already real on this machine's wire: demand (raw), planned (target), actual (position) are one quantity at three stages, and the motion overlay (`axis`, §8) is their companion composition.

### 5.4 Rules governing all three axes (MUST)

- **Companion composition (SHOULD).** Fields sharing a role/unit but differing in `aspect` are companions — a client SHOULD render them as one instrument (the peak-hold idiom: a live gauge with a peak marker; odometer totals grouped as one card). *That* they belong together is not the developer's choice; *how* it looks is.
- **Reset linkage.** An intent MAY declare itself the RESET for an aspect group (`meta.reset_gen`, SPEC §8.8, is the worked example). A client MUST place the reset affordance **with** the group it resets, and MUST confirm-gate it per the destructive-trigger contract (§8.4 `trigger`).
- **Honesty (MUST).** A client MUST NOT present a `live` value as a `peak` or vice versa. `scope` (session/lifetime/window) MUST always be displayed or unambiguously implied — a total with no visible scope is a value the reader cannot trust.

---

## 6. Units *(normative)*

`unit` (registry `unit_ids`) is a **frozen numeric companion** to the existing free-string `unit` field (SPEC §8.2). Both exist today; the numeric table is deliberately over-provisioned so that a foreseeable future actuator never needs a v1.1 vocabulary addition. Wiring `unit_ids` onto real catalog fields is next-phase work (§3's relationship note applies identically here) — this landing freezes the **table**.

| Id | Unit | Quantity |
|---|---|---|
| 0 | `mm` | length |
| 1 | `mm/s` | speed |
| 2 | `mm/s²` | acceleration |
| 3 | `mm/s³` | jerk |
| 4 | `0-1` | normalized |
| 5 | `%` | percent |
| 6 | `Hz` | frequency |
| 7 | `ms` | time (milliseconds) |
| 8 | `s` | time (seconds) |
| 9 | `V` | volts |
| 10 | `A` | amps |
| 11 | `W` | watts |
| 12 | `Wh` | watt-hours |
| 13 | `°C` | temperature |
| 14 | `count` | dimensionless count |
| 15 | `bytes` | data size |
| 16 | `dB` | decibels |
| 17 | `N` | force *(over-provisioned: force-feedback actuators)* |
| 18 | `kPa` | pressure *(over-provisioned: suction/inflation)* |
| 19 | `mL` | volume *(over-provisioned: lube dosing)* |
| 20 | `mL/min` | flow rate *(over-provisioned: lube dosing)* |
| 21 | `rpm` | rotational speed *(over-provisioned: rotary actuators)* |
| 22 | `bpm` | beats per minute *(over-provisioned: bio-sync accessories)* |
| 23 | `°` | angle in degrees (RFC-086; radians are a math convenience, not a knob unit) |
| 24 | `µs` | time (microseconds, the SPEC §7 hub-time resolution; RFC-086) |
| 25 | `hub s` | hub-time stamp: seconds in the hub's own SPEC §7.1 timebase, distinct from `s` so a client knows to apply its CLOCK offset; the unit the `datetime.*` roles carry (RFC-086) |

Temperature stays `°C` only: kelvin and Fahrenheit are display conversions, not wire units.

**Formatting (SHOULD):** a client SHOULD render a value with its unit's conventional suffix and a precision appropriate to the unit's own resolution (whole `count`/`bytes`, 0-2 decimals for physical quantities, percent-scaled display for `0-1` where the field's role calls for it). This is styling guidance, not a wire rule — no formatting choice here changes a byte.

**Autoranging (RFC-086):** a client MAY autorange SI prefixes for display (85 mV for a `V` field reading 0.085) and MUST NOT alter the wire unit or scale. Magnitude lives in the field's `scale`, never in a prefix, so no prefix or range vocabulary exists.

**Unknown-unit rule (MUST):** a client meeting an unrecognized unit id MUST render the catalog's own label string verbatim, never a blank or a guess.

---

## 7. Action tags *(normative)*

`action_tags` names the specific verbs a client can recognize under the existing `action.<name>` field-role convention (SPEC §8.8) to upgrade a generic `trigger` (§8) into a purpose-specific rendering (icon, placement, confirm posture). An unregistered `action.<name>` suffix remains legal (SPEC §8.8's "nothing hardcoded as a requirement" doctrine is unchanged) — these are the ones a conformant client MAY special-case. **Frozen set, fourteen tags, v1.0** (RFC-067 replaced `preset_save`/`preset_recall` with `store` before the tag; RFC-069 added `provision`, RFC-076 `accessory`)**:**

| Tag | Typical rendering |
|---|---|
| `move` | The primary positional command (usually already the `axis` archetype's own binding, not a separate trigger) |
| `safety` | A safety-adjacent action outside the law-bound `stop` archetype and the three safety pairs, which bind by op identity (RFC-085) |
| `home` | A homing-cycle trigger; SHOULD render with a distinct homing glyph |
| `calibrate` | A calibration-cycle trigger; commonly the entry point to a `wizard` pattern (§10) |
| `reset` | Aspect-group reset linkage (§5.4); co-located with the group it clears |
| `save` | Persist current state (settings, not a preset item) |
| `persist` | Commit a value past a reboot (distinct from `restart_required`, SPEC §8.8, which is about *when* a change takes effect, not whether it survives one) |
| `pair` | Enters a pairing ceremony affordance |
| `identify` | Blink-to-find (§2.2) — every device ecosystem needs one |
| `admin` | A generic administrative action not covered by a more specific tag |
| `reboot` | Firmware reboot; SHOULD always confirm (SPEC §9.3 `reboot_in_ms`) |
| `accessory` | The accessory-admin op select on core channel `0x0012` (SPEC §8.10, RFC-076), index-aligned with `accessory_admin_ops`; `forget` is destructive |
| `provision` | The network-provisioning op select on core channel `0x000F` (SPEC §13.9, RFC-069), index-aligned with `provisioning_ops`; commonly the step a provisioning `wizard` (§10) drives |
| `store` | The store CRUD op select (SPEC §8.7, RFC-067): one field whose `options` are index-aligned with `store_ops` (`save` 1, `load` 2, `delete` 3, `rename` 4; index 0 is op-select filler). It MUST NOT declare options beyond the registered ops; a device-specific store verb rides a separate `action.*` field. `delete` is destructive by registration (SPEC §8.8). The store's `kind`, not the tag, says what it holds |

**Unknown-tag rule (MUST):** an unrecognized `action.<name>` suffix renders as a generic `trigger`/`control` per the derivation table (§8.2) — exactly the fallback an `action.*` field already gets today.

---

## 8. Archetypes *(normative)*

An archetype is the **control style and interaction contract** a catalog field or channel is rendered with — never pixels, margins, or a specific widget library's component. Archetypes are **derived**, never carried on the wire: there is no archetype hint (SPEC §8.9 item 3, RFC-083).

### 8.1 Universal interaction contract (MUST, binds every archetype)

- **Pending → echo-confirmed visualization is REQUIRED** for every archetype that writes. The four-state write-lifecycle ladder — `pending` / `overdue` / `fault` / `settled` — is **one** visual vocabulary reused by every control (§13), never color alone (a paired text reason is mandatory).
- **Role-gated or degraded controls gray, never hide**, with a stated reason — feature-mask, no-link, and unauthorized are three honestly distinct reasons, never interchangeable (SPEC §8.9 restated at the archetype level).
- **Units format per §6.**
- **Ground truth only:** an archetype MUST NOT render a value the wire never sent — no placeholder ceilings, no invented zeros.

### 8.2 Archetype derivation table (normative decision table)

Evaluated top-to-bottom; the first matching row wins.

| # | Trigger | → Archetype |
|---|---|---|
| 1 | *(struck by RFC-083: no archetype hint exists; the row number is kept)* | — |
| 2 | Safety-intents `pause`/`estop` op identity (RFC-085) | `stop` — **bound by identity, never derived from any other row** |
| 3 | Schema field, role `command.position` | `axis` |
| 4 | Two `command.position` fields on one INTENT entry | `pad2d` |
| 5 | STORE-class entry whose `store_id` (store-descriptor key 1) is named by a STATE entry's entry-level `store_id` (SPEC §8.1, §8.7; RFC-070) | `list`, sited in the store's card beside the `action.store` op select naming the same `store_id`; a roster-shaped STATE without a resolving `store_id` renders as a plain, unlinked list. The writer's arguments bind by the `store.*` roles alone (SPEC §8.7, RFC-089): `store.slot` from the list's selected item, `store.name` from a `text` input, `store.item` from the client's import path, never typed by a person; a writer with `action.store` and none of the three renders its ops as plain `trigger`s, never guessed into arguments by field type |
| 6 | Schema field, role `action.<name>`, no value payload | `trigger` (destructive invocation, SPEC §8.8 ⇒ mandatory confirm, every class) |
| 7 | Writable (`setting_key` present) `bool` field | `toggle` |
| 8 | Writable u8 field + `options` | `select` |
| 9 | Writable numeric field + `min`/`max`, range wide enough for a drag gesture | `slider` |
| 10 | Writable numeric field, narrow/discrete range or `step`-dominant | `stepper` |
| 11 | Writable `str<N>` field | `text` |
| 12 | Read-only numeric field + `min`/`max` | `readout` (bar/gauge projection) |
| 13 | Read-only numeric field, no bounds | `readout` (plain numeral) |
| 14 | Read-only bool/bitfield status field | `indicator` |
| 15 | STREAM/`plan.*` time-series, or `aspect: rate` telemetry | `chart` |
| 16 | Three writable numeric fields in one `group` carrying roles `color.red`, `color.green` and `color.blue` | `color` |
| 17 | A writable field carrying role `datetime.moment`, or two fields in one `group` carrying `datetime.start` and `datetime.end` (an interval) | `datetime` |

Rows 4, 16 and 17 trigger on registered roles, never on a hint; SPEC §8.9 item 3 holds for every row. All three `color.*` roles are essential (law 7): a group carrying fewer falls through to the fallback composition `slider` + `slider` + `slider` (§8.4). A field without a `datetime.*` role renders as its type says (rows 9-13), never as a date. `datetime.*` values are **hub time**: whole seconds in the hub's own SPEC §7.1 timebase, never Unix epoch, so a hub needs no RTC and no network time source. A client converts to and from wall time with the CLOCK offset it already holds; a stored moment is valid for the hub's current `boot_id`, and a client re-arms it after a hub reboot. `color.*` and `datetime.*` repeat by construction (two lights, two schedules): each MUST appear at most once per `group` (SPEC §8.8).

### 8.3 Interaction primitives by primary pointer (behavioral, no pixels)

The input columns below follow the client's **primary pointer**, not its class (§12.1, RFC-062): `none` gets the `glance` row, `coarse` (touch) the `handheld` row and `fine` (mouse, stylus) the `full` row, at any class. The class selects projection and default surfacing only.

| Class | Input model | Numeric (slider/stepper/axis/pad2d) | Choice (toggle/select) | Action (trigger/stop) | Text |
|---|---|---|---|---|---|
| `glance` | rotary encoder + button | turn to adjust, press to commit | turn to scroll, press to choose | press (long-press for destructive confirm) | digit/char wheel |
| `handheld` | touch | drag, commit on release | tap | tap (modal confirm for destructive) | on-screen keyboard |
| `full` | pointer + keyboard | click-drag, commit on release | click | click (modal confirm for destructive) | keyboard-typeable field |

### 8.4 Archetype directory (frozen, fifteen, v1.0)

| # | Archetype | Semantic | Fallback composition | Notes |
|---|---|---|---|---|
| 0 | `readout` | Display of a value | *(primitive)* | Bounds present ⇒ bar/gauge; a `peak`-aspect companion (§5.4) renders as a marker on the same instrument. |
| 1 | `indicator` | Status lamp | *(primitive)* | Never the sole carrier of a safety fact — color alone is never a safety story (§13). |
| 2 | `slider` | Bounded numeric intent | *(primitive)* | Commit-on-release; pre-echo value renders as a ghost/ghost-outline, never as truth. |
| 3 | `stepper` | Precision numeric | *(primitive)* | Increments in `step`-sized ticks; typeable value on handheld/full. |
| 4 | `toggle` | Boolean | *(primitive)* | |
| 5 | `select` | Enum + options | *(primitive)* | Index-aligned. On an op select (SPEC §8.9) index 0 is filler and MUST NOT render as actionable; on every other select index 0 is a real value (RFC-064). |
| 6 | `trigger` | Payload-less intent (button) | *(primitive)* | A destructive invocation (SPEC §8.8: the `destructive` flag, the invoked option's `destructive_options` bit, role `action.reboot`/`action.reset`, or op `delete` of `action.store`) ⇒ mandatory confirm, every class, no exception: the §8.3 primitive (long-press on `glance`, modal confirm otherwise) in the `overlay` region (§9), naming the op by its catalog label. Destructiveness is never inferred from labels, names or `desc`. |
| 7 | `axis` | 1-D positional hero control | *(primitive)* | Commanded-vs-actual overlay is MANDATORY (`command.position` + `telemetry.target`/`telemetry.position`, never one alone); domain is the *reported* window. Its control row carries the override/return pair (SPEC §11.1, RFC-085) as one control: press is `override`, a second press is `return`, no gate; a client with no rail control declines the pair (law 7). Where a field carries `axis.flipped` (SPEC §9.6, RFC-088), the row also carries one **Flip** toggle beside home and override/return, an essential binding of the archetype when the role is present (absent role, no control), confirm-gated on every class with the §8.3 destructive primitive: reversing a rail under a person is a real act. While the safety snapshot's `home_required` is set (SPEC §11.1, RFC-127) the client SHOULD disable the jog input, every manual point-move control and `override`, and say why in one fragment (the reference client: "Home first"); it reads the modes bit, never a device name. |
| 8 | `chart` | Time-series | *(primitive)* | Glance degrades to sparkline/value; missing samples render as GAPS, never zeros. |
| 9 | `list` | Roster/store items + item actions | *(primitive)* | Pending is a THIRD state, distinct from success/failure; locked-by-role is honestly distinct from empty. |
| 10 | `text` | Constrained string | *(primitive)* | Glance projects a digit/char wheel — the pairing-PIN path. |
| 11 | `stop` | The safety stop affordances: the e-stop and pause controls (RFC-085) | *(primitive, by law)* | Reachable at every rank on every class; never role-gated; visually distinct; never hidden, even mid-confirm-flow of another control. Each is ONE control with two states (law 14). **E-stop:** press latches; the latched state reads **Halted**; release is the same control held, press-and-hold, RECOMMENDED 3 s on every class and on a physical remote button (the duration is client vocabulary), so two panic taps can never latch-then-release; the hub's SPEC §11.2 preconditions still decide. The label follows the declaration (law 15). **Pause:** press latches PAUSE; a second press is `resume`, no gate, never sent unprompted. |
| 12 | `pad2d` | Two-axis control | `slider` + `slider` | The multi-axis runway; each axis keeps its own commanded-vs-actual overlay. |
| 13 | `color` | Chromatic actuator setpoint | `slider` + `slider` + `slider` | Lighting/glow accessories; a client with no color-picker affordance renders the three-slider fallback and is fully conformant. |
| 14 | `datetime` | Moment/interval input | `text` | Automation schedules; a client with no date-picker renders the ISO-8601 text fallback and is fully conformant. |

Authoring note *(informative, RFC-064)*: a settings select that wants a
"none" choice declares it at index 0 as a real, selectable option.

> DEMO-CANDIDATE: a living gallery, one tile per archetype, each showing its
> real interaction (drag, tap, confirm-gate) across all three renderer
> classes side by side.

### 8.5 User-authored surfaces and presentation choice *(normative, RFC-080)*

The **catalog-built UI** is the derived page tree of §11 with the region assignment of §9, unchanged and REQUIRED of every client claiming conformance; it is what a hardware remote or an embedded screen renders, where nobody authors anything. A client MAY **additionally** offer **user-authored surfaces**: saved layouts the user composes from placements, each placement one catalog field with a chosen presentation. A user-authored surface never replaces the derived UI, and every field MUST stay reachable through the derived pages.

1. **What a user-authored surface may never do.** Remove, cover or displace the `persistent` region or the `stop` archetype: a surface always carries a stop affordance the user cannot remove (law 1; the Phosphor top strip is the reference form). Change what a placement binds to: the user chooses how a field looks, never which field it is (laws 6, 7). Suspend §8.1: every writing presentation shows the four-state ladder (law 5), grays with a reason rather than hiding, and renders only values the wire sent. Place a composite without all its essential bindings (law 7).
2. **Archetype fixed, presentation chosen.** The archetype is the §8.2 first match and is not user-editable. Within it the user picks a **presentation** by read/write class: a **writable** field (§8.2 rows 3 and 6 to 11) may take any writable presentation (knob, slider, stepper, segmented, toggle and the like); a **read-only** field any read-only presentation (number, bar, bulb, graph, hero numeral and the like). A writable field MAY also be placed with a read-only presentation as a **display-only instance**: it writes nothing, shows the applied value, and shows the pending ladder for writes made elsewhere, never only the settled value (law 5). Presentations are client vocabulary, not registered, and stay client craft: there is no portable layout format until a second client exists. The `stop` archetype is bound by identity and takes no presentation choice beyond the client's own rendering of it. Single fields are placeable anywhere on a surface.
3. **Per-placement range parameters.** A placement with a range presentation MAY set `min`, `max`, `step` and `default`, each inside the catalog's own bounds: a placement may **narrow, never widen**; `step` MUST be a whole multiple of the catalog `step` where one is declared; `default` (the placement's return value) MUST lie inside the placement's own range. The narrowing is a UI constraint only; the hub stays the referee (SPEC §8.8). **Ground truth wins over the narrowing:** when the applied value lies outside a placement's range, the placement MUST show the true value and mark it out of range, never pin it silently to its own edge.
4. **Toggle placements.** A toggle placement on any writable field (not only a `bool`) is two-valued: each press writes the other of values A and B, both inside the field's range. There is no client-side momentary (press-and-restore) mode, because a client-side restore depends on the client surviving the press; a hub-side hold-to-run, if an accessory ever needs one, is its own future RFC.
5. **Saved layout keys.** A saved layout keys each placement on stable identity: the hub by `hub_instance_id` (SPEC §6.1) where present; the field by its registered `role` where that role binds catalog-wide (SPEC §8.8); otherwise, including a role that binds within its entry (RFC-122), by **channel id plus field name** (law 10's scoped exception). A key that no longer resolves after a firmware update leaves the placement **orphaned and shown as missing**; it MUST NOT be rebound to a different field by guess. User-space channels (SPEC §8.10) are keyed by their absolute id, which stays stable while the accessory stays paired.
6. **Layouts live on the client.** Named layouts are stored per user per client, locally. Nothing about them reaches the hub or the wire.

---

## 9. Regions *(normative)*

Four abstract placement zones plus one modal layer, **frozen at five, v1.0**. Geometry, position, size, and style within a region are entirely the renderer author's craft; **what lives in each region is normative.**

| # | Region | Contents |
|---|---|---|
| 0 | `primary` | Hero-rank patterns (`axis-hero` and peers, §10). The machine's face — exactly one per axis/capability instance. |
| 1 | `persistent` | The `safety-strip` (§10): latch state, ownership, the `stop` archetype (the e-stop and pause controls, the strip's mandatory pair). |
| 2 | `content` | The category tree's territory: cards/panes/menu screens, canonical category order; diagnostic-rank material last or collapsed by default. |
| 3 | `utility` | Connection/session status, identity, theme — chrome about the *client*, kept out of the machine's way. |
| 4 | `overlay` | The modal layer: confirms, pairing knocks, alerts. Only ceremony/confirmation content may use it; nothing persistent lives here. |

**Placement invariants (MUST):**

- No `content` may ever obscure or displace `persistent`.
- Pending/degraded state visualization MUST NOT be suppressed by layout, on any region.
- A pattern's region assignment (§10) is part of its spec definition, never a per-app choice. A user-authored surface (§8.5) is a separate surface, not a reassignment: it never removes, covers or displaces `persistent` (RFC-080).
- `persistent` MUST remain visible in every navigation state of every class — on `glance` it MAY compress to the stop affordance + latch glyph, never to nothing.

---

## 10. Widget patterns *(normative)*

Proven compositions extracted from the reference client. Each recipe names its archetype composition, region, extra states beyond §8.1's universal ladder, and per-class projection. **Frozen at thirteen, v1.0**; three are REQUIRED.

| Pattern | Required? | Composition | Region | Extra states | Projection |
|---|---|---|---|---|---|
| `axis-hero` | **MUST** (handheld/full; glance: reachable via category tree) | rail + window band + command tape + live position/velocity numerals + nested `plan-view` | `primary` | commanded-vs-actual overlay always live | Command-tape domain is the *reported* window — commanding outside it is geometrically impossible. Physical-extent derivation prefers measured travel > configured max > catalog window bound. |
| `plan-view` | no | in-flight plan lane (`plan.*` roles) | nested inside `axis-hero` | visibility gated by data freshness | Collapses to zero height when idle. The segment marker takes the warn tone when any of `plan.flags` bits 0-2 is set (RFC-100), else when the plan is stale or past `plan.duration`; the readback names the set bits in words. A client that draws the hub's curve ahead of the plan (a preview, a twin) renders it by SPEC §9.6's free-knot rendering rules (RFC-106). |
| `link-strip` | no | connection phase, rx liveness, catalog state | `utility` | safety-relevant chips pinned | Rest of the strip may scroll. |
| `safety-strip` | no (its contents are, via `stop`) | the e-stop and pause controls (role-exempt, one control per pair, law 14); no separate clear, release or resume button; override/return lives on the rail, not here | `persistent` | sticky-visible within any overflow | |
| `settings-card` | no | a subgroup's fields via the archetype table (§8.2) | `content` | every disabled control shows WHICH gate disabled it | feature-mask / no-link / unauthorized are not interchangeable. |
| `scope` | no | multi-lane strip chart | `content` | missing samples = gaps, never zeros | Series colors stable by declaration order across reconnects; catalog bounds else honest autoscale. |
| `event-stream` | no | bounded rings of events | `content` | unknown body fields render generically as `key=value`, never dropped; a body field with a field role MAY render as its role's quantity in its own unit (SPEC §9.4, RFC-122) | Auto-scroll with user-scroll override. |
| `roster` | no | `list` + item actions | `content` | pending is a THIRD state | Locked-by-role honestly distinct from empty. |
| `protocol-pane` | no | the one deliberately device-aware diagnostic surface | `content`, `diagnostic` rank | | Wire ids visible **by design**. |
| `pattern-panel` | **MUST** (handheld/full; glance: reachable) | run/stop with live state + pattern `select` (exclusive-choice group) + knob sliders for whichever optional roles exist (§2.2) + `source.background_run` toggle co-located with the run/stop control (§10.1) | `content` (or `primary` on a generator-only device) | | The standard-generator surface. |
| `generator-advanced` | **MUST** (handheld/full; glance: reachable) | master controls (the `advgen.*` roles, run/stop `advgen.running`, RFC-081/RFC-093) + whatever modulators target those controls (§2.2, RFC-066) + preset save/recall via `action.store` (§7) + `source.background_run` toggle co-located with the master run/stop control (§10.1) | `content` (or `primary` on an advanced-generator-only device) | | The fray-d surface. |
| `transport` | no | play/pause/seek/queue cluster | `content` | | For hubs that play content (§2.2 `playback` category). |
| `wizard` | no | stepped ceremony flow (pairing, calibration, provisioning) | `overlay` | | Glance projects it as sequential menu screens. A provisioning wizard in config mode SHOULD also subscribe to the catalog's `log` (SPEC §13.4.1, RFC-126) and show its newest Warn-or-above line beside a latched safety state. |

How a developer *builds* each one — visuals, arrangement within its region, style — is entirely theirs; the bindings, interactions, and states are not.

**`generator-advanced` bindings (RFC-081, RFC-093, law 7).** The master run/stop binds `advgen.running`, the advanced generator's own; `pattern.running` stays the classic generator's (`pattern-panel`). The pattern binds only when `advgen.running`, `advgen.master` and the six base roles (`advgen.depth_max`, `advgen.depth_min`, `advgen.speed_in`, `advgen.speed_out`, `advgen.accel_in`, `advgen.accel_out`) are all present. Anything less falls through to `settings-card`, which is conformant. **Classic and Advanced are two sources, never one generator with a mode** (SPEC §11.4): a client renders `pattern-panel` and `generator-advanced` as two panels or tabs, each with its own start/stop, never a mode switch between them, and when one is started while the other owns the rail it shows the hub's `SOURCE_CONFLICT` refusal; there is no automatic handoff. Each `advgen.*` role appears once per catalog (SPEC §8.8 cardinality applies as written). The modulators targeting those controls are optional extras: no minimum count exists.

**`generator-advanced` dwells (RFC-095).** `advgen.dwell_crest` and `advgen.dwell_trough` (registry `field_roles`) are optional bindings: the hold at the deep bound and at the shallow bound, in strokes. A client that finds them renders them with the base controls (a plugin may draw them as handles on the stroke curve and mark a long hold as a truncated flat). When they are absent there is nothing to draw and the pattern does not decline; the binding test above is unchanged.

**Modulators (RFC-066).** A *modulator* is one catalog entry whose fields carry `mod.amount`, `mod.rise`, `mod.hold`, `mod.fall`, `mod.rest` and `mod.phase` (plus, optionally, `mod.shape`), and whose entry-level `mod_target` (SPEC §8.1) names the field it rides. A complete modulator renders as a group attached under its target field **wherever that field is placed** (any pattern, any card, any user-authored surface), labeled by its fields' `group`; a client MUST draw every complete modulator, ascending by channel id, and MUST NOT cap the count. A modulator missing any of the six roles, or whose `mod_target` names no field in the catalog, renders through `settings-card`. Time-like modulator fields carry their clock in the field's own unit (strokes or seconds); the roles bake in no time base.

### 10.1 Shared safety-relevant control: `source.background_run`

`source.background_run` (registry `field_roles`, [RFC-045](RFC-QUEUE.md#rfc-045--retire-deadman-as-safety-session-liveness-is-bookkeeping-not-motion-control)/[RFC-048](RFC-QUEUE.md#rfc-048--the-rendering-constitution-catalog-vocabulary-capability-interfaces-renderer-law) — see SPEC §11.3 and §18-21) is a bool field role marking whether an autonomous source (a pattern generator today; on-hub script/scene playback tomorrow) continues running when its owning session ends. Because it changes what "nobody is attached" means for a moving machine, it is rendered under three specific, MUST-level rules wherever it appears — which today means both REQUIRED generator patterns above:

1. **Placement (MUST).** The toggle MUST be co-located with its source's run/start control — in `pattern-panel`, next to `running`; in `generator-advanced`, next to the master run/stop. It is never a buried setting-card checkbox; the operator flips it in the same glance as starting the thing it governs.
2. **Confirm-gated enable (MUST).** Transitioning the toggle false→true is consequential and MUST be confirm-gated exactly as a `destructive`-flagged `trigger` (§8.4) — the client is asking the operator to confirm "this may keep moving after you leave."
3. **Distinct unattended indicator (SHOULD).** While a source's `background_run` reads true **and** its owning session is gone, a client SHOULD surface a distinct, unmissable indicator (an "unattended — moving" chip, not a color alone) rather than relying on the operator to infer it from generic ownership/session chrome. This state — the machine is moving with nobody attached — MUST be visible, never merely inferable.

```mermaid
flowchart TD
    Start([session owns the source, running]):::start
    Start -->|"owning session ends<br/>(RFC-042 STALE or teardown)"| Check{background_run?}
    Check -->|"false (default)"| Stops["source stops<br/>(ordinary state — no chip needed)"]
    Check -->|"true"| Unattended["still running, nobody attached"]
    Unattended -->|"MUST render"| Chip["distinct 'unattended — moving' indicator"]
    Chip -->|"a session takes ownership again"| Start

    classDef start fill:#2b6cb0,stroke:#1a365d,color:#fff,stroke-width:2px
```

*The loop closes only when a session actively takes ownership again (§11.4)
— the indicator does not clear on a timer, because nothing about the
machine's physical state changed on its own.*

**Rationale (informative):** a dead *stream* leaves the machine still (SPEC §11.3's SETTLE) — no switch exists for streams and none is wanted. A dead *controller* with a running generator does not leave the machine still, so continuation must be an explicit, visible choice rather than an implicit one, on both the setting itself and the state it produces.

### 10.2 Substituted widgets *(normative, RFC-068)*

The *host* is the conformant client; a *substituted widget* is any rendering component, not authored as part of the host, that the host renders in place of a whole §10 pattern or a single §8 archetype instance. Substitution of part of a pattern is not allowed: the unit is the whole pattern or one archetype instance. Nothing about substitution reaches the wire; a hub cannot tell a substituted widget's intent from the host's.

1. **Inherited contract (MUST).** A substituted widget inherits, from the pattern or archetype it replaces, every essential binding, every extra state, its region and every §13 law. The host MUST NOT mount a substitute whose declared bindings do not cover the replaced pattern's essential bindings; it renders the pattern itself instead (law 7: decline, never partial).
2. **Host-owned regions (MUST).** The `persistent` and `overlay` regions (§9) belong to the host. A substituted widget MUST NOT render into them, over them, or in any way that obscures or displaces them, and the host MUST enforce this structurally: the widget is given a bounded surface inside `primary` or `content`, never the page. Confirms are host-rendered: a widget requests an invocation, and the host applies the destructive rule (SPEC §8.8) and its own confirm.
3. **Safety bindings stay the host's (MUST).** The `stop` archetype and the `safety-strip` pattern cannot be substituted; law 2 binds them to core identity.
4. **One intent path (MUST).** A substituted widget sends intents and stream input only through the host's intent path, which applies access gating, the destructive confirm, the §8.1 write lifecycle and rate limiting exactly as for host-rendered controls. It MUST NOT hold a transport, a socket, or any channel to the hub of its own. It reads state only from the host's shadow of the catalog and STATE (law 4), never from a private copy.
5. **Failure is a fallback (MUST).** If a substituted widget fails (throws, fails to mount, or stops rendering), the host unmounts it and renders the replaced pattern or archetype itself. In-flight intents keep their lifecycle state, as across a class switch (§12.1).
6. **Conformance claim.** A host that enforces items 1 to 5 structurally keeps its conformance claim with any set of substituted widgets loaded. A host that cannot enforce them for some component (for example, one given unrestricted page access) MUST NOT claim conformance while that component is loaded.

### 10.3 The drive-train scale: `axis.steps_per_mm` *(normative, RFC-125)*

`axis.steps_per_mm` (registry `field_roles`, SPEC §9.6) is the stored scale a pulse-driven hub converts mm to motor pulses with; a change unhomes the machine. `axis.max_speed` is the axis's top speed at the current scale.

1. **Rendering.** The field renders by the §8.2 table; fallback stays mandatory (§14). A client SHOULD show the value to its `step` precision: the reference's 208.608 needs three decimals, more than §6's 0 to 2.
2. **Confirm (MUST).** A write that changes an `axis.steps_per_mm` field is confirm-gated on every class with the §8.3 primitive, as the Flip toggle is (§8.4 `axis`), and the confirm states that the machine unhomes and needs a home cycle. It is bound by role, not by the `destructive` flag: homing restores what the change loses, so the flag's definition (SPEC §8.8) does not fit, and a role binding means no hub can forget it.
3. **Helpers (MAY).** Beside the field a client MAY offer two calculators. *From parts:* scale = the motor's pulses per revolution / the carriage travel per revolution in mm (a belt: pulley teeth x belt pitch in mm; a screw: its lead in mm). *Measure and correct:* new = current x commanded distance / measured distance, where current is the field's live value when the move ran and the move ran at that scale. Helper inputs are client-local and never go on the wire. The client shows the computed value and its inputs, and writes it only after the operator confirms that value (item 2's confirm covers it). A computed value outside the field's `min`/`max` is shown as out of range, never clamped silently.
4. **Speed warning (MAY).** Beside a helper, a client MAY warn when the computed scale would cap speed, using only the hub's published `axis.max_speed`, never a client-side constant: the estimate is `axis.max_speed` x current / computed, compared with the highest stored speed ceiling the client shows, and the warning names the estimated top speed and the remedy (lower the motor's pulses per revolution, then set the new scale; SPEC §9.6). The estimate is conservative when the hub's own fixed top speed, not its emitter, binds today; after the write the hub's published value is the truth. With no `axis.max_speed` published there is no warning (§8.1, ground truth only).

---

## 11. Page composition rules *(normative)*

Pages are **derived from the catalog**, never designed per app.

- **One category = one page root** (§3).
- **Subgroups** (the settings metamodel's `group`, SPEC §8.8) are sections within their category's page, promoted to their own page when the class's density budget is exceeded:
  - `glance`: every subgroup is its own menu screen.
  - `handheld`: a subgroup is a card, promoted to a drill-in page past roughly eight controls.
  - `full`: a subgroup is a section; panes flow.
- **Within a section:** catalog declaration order.
- **A setpoint and its reported readout are co-located as one composite** — the echo pair (a `command.*` field and its `telemetry.*` counterpart, or a `setting_key` field and its live twin) is never split across pages or sections.
- **Tagged min/max pairs render as a single range control**, not two independent sliders.
- `glance`-class auto-paginates long sections, preserving order.

**Consistency invariant (MUST):** the same catalog yields the same page tree on every conformant client, differing only by class projection (§12). The invariant binds the derived tree; a client MAY additionally offer user-authored surfaces (§8.5, RFC-080), which never replace it: every field stays reachable through the derived pages whatever any layout contains or omits.

---

## 12. Renderer classes *(normative)*

All classes render **one** category tree; they differ in *projection* and *default surfacing*, never in reachable content — an OLED remote is a full controller, not a badge. **Frozen at three, v1.0.**

| Class | Reference form | Home screen | Reachability |
|---|---|---|---|
| `glance` | OLED remote | Hero-rank content | Categories are a menu stack; everything except `diagnostic` reachable by navigation; the `stop` affordance reachable from every screen. |
| `handheld` | Phone | Hero + control surfaced | Categories as sections/tabs; `detail` one tap away. |
| `full` | Desktop | Everything visible | Categories as panes. |

**Ordering (all classes):** canonical tier, then category, order from the registry (§3); within a category, catalog declaration order.

Class is selected, and re-selected while the client runs, by §12.1. There is no fourth class.

### 12.1 Class selection *(normative, RFC-062)*

1. **Inputs.** Class is a function of two inputs: the *usable viewport* (the area the client may draw in after host chrome, in the host's device-independent length units, never device pixels) and the *primary pointer*: `none` (rotary encoder, keys), `coarse` (touch) or `fine` (mouse, stylus). A hub never needs a client's class; it never crosses the wire.
2. **Selection.** Primary pointer `none` selects `glance`. Otherwise the client compares the usable viewport against two client-chosen boundaries, glance/handheld and handheld/full. *Informative:* this document RECOMMENDS the handheld/full boundary near 600 to 960 CSS px, the client stating its choice; prior art is Material's 600/840 dp, Windows' 640/1008 epx and Apple's size classes. A client SHOULD choose its boundaries so every control of the selected class meets law 12's touch-target floor at that size.
3. **The floor (MUST).** The floor is defined by derivation: the usable width at which the `persistent` region (§9) still holds its mandatory controls at law 12's 40 px targets. Below the floor no client degrades further. A desktop client MUST enforce the floor as its OS minimum window size (the reference client: 320 px today); phones sit above it by construction.
4. **Input primitives follow the pointer, not the class** (§8.3).
5. **Continuous re-derivation (MUST).** A client whose usable viewport or primary pointer can change at runtime MUST re-derive its class whenever either changes. A client whose inputs never change derives once.
6. **Hysteresis (MUST).** Each boundary has a band: the class moves up only when the viewport exceeds the boundary plus the band, and down only when it falls below the boundary minus the band. The band SHOULD be at least 10 percent of its boundary. A class change MUST be deferred while a gesture is in progress (an uncommitted drag, a held encoder press) and applied when the gesture ends.
7. **Invariants across a switch (MUST).** Reachable content does not change (§12). The active category stays the active root (on `glance` the menu stack is rebuilt to that category's root). Every in-flight intent keeps its §8.1 lifecycle state and the control rendering it after the switch shows that state; a switch MUST NOT send, resend or cancel an intent, and MUST NOT commit a gesture that was not released. An open `overlay` confirm either survives with its content or is dismissed as canceled, never resolved as accepted. The `stop` affordance stays reachable throughout, including during the rebuild (law 1).
8. **Persisted layout is per class (MUST)** (law 10).

---

## 13. Renderer conformance laws *(normative, consolidated)*

Each earned by a documented field regression in the reference client. A client claiming conformance to this document MUST:

1. Keep the e-stop and pause controls (the `stop` archetype) reachable at every rank on every class.
2. Bind safety-op discovery to spec-core channel identity — **never** to optional annotations. A hub missing a role tag MUST NOT lose its e-stop button.
3. Follow SPEC §8.9's degraded-graying rule.
4. Adopt ground truth on connect (SPEC §1.2) — never render optimistic state.
5. Use the four-state write-lifecycle ladder (`pending` / `overdue` / `fault` / `settled`, §8.1) as **one** visual vocabulary, reused by every control, never color alone (a paired text reason is mandatory), with presentation chosen to avoid layout shift.
6. Bind semantically by **role/identity only** — a conformant client never pattern-matches a channel or field *name*. Heuristics teach the guessing the registry exists to end. A store writer's slot, name and item bind by the `store.*` roles (SPEC §8.7, RFC-089), never by field type: the one unroled uint beside an op select is a guess, not a binding.
7. Require **all** of a composite widget's essential bindings, or decline entirely. A partial instrument lies.
8. Visibly dim stale telemetry — freshness is part of truth.
9. Never fabricate a value the wire did not send: no placeholder ceilings, no invented zeros.
10. Key persisted client layout on stable ids, never on indices or wire vocabulary — layouts survive firmware updates. **For user-authored surfaces only** (§8.5), a field with no role, or whose role binds within its entry (SPEC §8.8, RFC-122), MAY be keyed on channel id plus field name: a storage key for re-finding a placement the user made, never semantic binding, so law 6 still holds (RFC-080). A client that persists layout keys it on the pair (class, stable id): a layout saved under one class MUST NOT be applied under another, and returning to a class restores that class's own layout (§12.1, RFC-062).
11. Never scroll pinned chrome (safety facts) out of view.
12. Meet a minimum touch-target size (40 CSS px, the figure §12.1's floor derives from) and support reduced motion, as conformance floors, not nice-to-haves.
13. Never make a safety color themeable.
14. Render each safety pair as ONE control with two states (RFC-085): pause/resume, override/return, estop/release. There is no separate clear, release or resume button anywhere. Release is a press-and-hold of the e-stop control (SHOULD, 3 s recommended); resume and return take no gate.
15. Label the e-stop control from the hub's declaration (RFC-085, SPEC §11.2): `estop_cuts_power` true renders **E-Stop**; false or absent renders **Halt**. A client MUST NOT render "E-Stop" on a hub that declared false or declared nothing (H1 made testable).

A client SHOULD time a snapshot carrying a `telemetry.sample_time` field by that field through its CLOCK offset (SPEC §7.1); without the field, before a CLOCK reply, or at an implausible age, arrival time is the fallback (RFC-113).

A host that loads substituted widgets keeps these laws only under §10.2's containment rules.

**The Phosphor Tier-0 renderer is the REFERENCE renderer for this section** — every law above was earned there first.

---

## 14. The Vocabulary Completeness Doctrine *(normative)*

Operator ruling, 2026-07-27: *"I want all these thought of beforehand — better to add things we don't use than need things once it's public; asking a hardware controller firmware to support one new widget type is not something I wish to do."*

Every enumerable vocabulary in this document is:

**(a) Enumerated exhaustively, pre-tag, with deliberate over-provision.** Categories (§3), ranks (§4), value axes (§5), units (§6), action tags (§7), archetypes (§8), regions (§9), widget patterns (§10), and renderer classes (§12) are each a complete, closed set as of this landing — not a starter set expected to grow piecemeal.

**(b) Frozen at the v1.0 tag.** No entry in any table above is added, removed, or renumbered without the same discipline SPEC §5.7 applies to the wire registry: released numbers are never reused or renumbered.

**(c) Armed with a defined unknown-value degradation rule.** Every section above states one explicitly (unrecognized category → `other`; unrecognized rank → `detail`; unrecognized unit → the catalog's label string; unrecognized action tag → generic trigger; archetypes are derived, never carried, so no unknown value can arrive).

**(d) The firmware-immortality rule.** Any *post-tag* vocabulary addition MUST declare its rendering as a **composition of frozen primitives** — its fallback (§8.4 already carries this for every archetype, as data, machine-checkable) — so that a client shipped at v1.0 renders every future catalog forever, merely less richly. **UI vocabulary never obligates a firmware or client update.**

This doctrine is why a fifteenth archetype, a sixth rank, and three new capability interfaces could all land in the *same* batch as the original twelve/five/five without breaking anything already shipped: every addition arrived already wearing its fallback.

---

## See also

- [SPEC.md](SPEC.md) §19 — the normative parent that makes this document a
  conformance companion, and §8.8/§8.9 for the settings metamodel this
  document's derivation chain (§1) consumes.
- Valence Drive's CHANNEL-MAP.md — the concrete device channels a real
  renderer walks through this chain (lives in the machine repo, not here;
  see this repo's CHANNEL-GRID.md for the grid convention itself).
- [RFC-QUEUE.md](RFC-QUEUE.md#rfc-048--the-rendering-constitution-catalog-vocabulary-capability-interfaces-renderer-law) — RFC-048, this document's origin, and
  RFC-049's follow-on fixes.
