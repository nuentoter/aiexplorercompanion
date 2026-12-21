# Roadmap to Beta — AI Explorer Companion

Owner direction: implement the recently agreed autonomy, individuality,
relational cognition, self-directed inquiry, autonomous memory categories,
GitHub-backed memory, digital connectivity, and two-way text communication
with the owner. A dedicated Android app should communicate via Bluetooth.
Two-way speech is the next milestone *after* the text beta.
Read [Foundational Philosophy](FOUNDATIONAL_PHILOSOPHY.md) and
[Distributed Memory](EPOCH_01_DISTRIBUTED_MEMORY.md) first. Neither document
is superseded by this schedule.

## Target and boundaries
- Ideaspark ESP32, 1.9-inch ST7789 170x320, BOOT button, CH340, no SD.
- Physical firmware and NVS persistence verified by owner at Epoch 0. Device
  reported 16 MiB flash; current PlatformIO board definition uses 4 MiB.
  Confirm physical size and map, backup, and test migration before changing
  partitions. Beta must work under the current profile unless migration succeeds.
- Android-first companion app (native Kotlin, local data, BLE GATT central);
  ESP32 is the peripheral and source of cognitive decisions. App needs no
  internet for conversation. GitHub is external memory, not cognition.
- This is not a locally hosted general-purpose LLM. Beta text is a bounded,
  evidence-grounded dialogue system using structured inputs and natural-language
  rendering. Open-ended human-like comprehension and speech are not beta claims.
- Beta is feature-complete against the checklist below, not proof of consciousness,
  unrestricted autonomy, perfect security or unlimited memory.

## Milestone sequence

### B0 — v0.2: verified base (complete for core; radio remains unverified)
Build/upload, display, button, introspection, experiment results, persisted
NVS checked by owner. Document initial logs, build size, actual running
memory and power later; record remaining radio verification.
Establish baseline: current build 45,584 bytes static RAM and 748,565 bytes
application flash (not peak runtime heap); known physical flash report.

### B1 — v0.3: identity, observation and continuity
Deliver stable per-device identity independent of firmware; typed observation IDs,
boot/time provenance, observed/inferred/owner-reported/unknown distinction,
versioned schemas, migrations and preserved history. Separate self, environment
and consensually recorded social observation streams, immutable event identity,
bounded journals and explicit overflow/refusal. Snapshot and restore path.
Tests: schema compatibility, non-corrupting upgrade from v0.2, brownout/write
failure injection, two devices receive distinct identities, no invented timestamps.
Acceptance: reboot/upgrade retains identity and current memory; old observations
stay auditable and failed migration does not destroy recoverable data.

### B2 — v0.4: autonomous memory and evolving taxonomy
Deliver derived features, importance selection, bounded outbox, confidence and
evidence relations; create candidate categories on novelty; learn profiles,
generate descriptive labels from salient features; reassignment, merge, split,
rename and retirement with recorded reasons and stable IDs. Keep raw evidence
unchanged and sparse graph indexes. Set thresholds and hysteresis, version
revisions, budget computation, allow negative findings and refusal.
Tests: deterministic fixtures for novelty/same-cluster, contradictory testimony,
merge/split/relabel, bounded memory, recovery after power loss, importance
selection and no loss of unacknowledged high-priority records without explicit
overflow reporting. Divergent histories lead to different categories and interests.
Acceptance: demonstrate at least three emergent categories and a genuine revision
on evidence without predefined final labels; compare with fixed-rule baseline.

### B3 — v0.5: reciprocal text dialogue on-device
Deliver message envelope IDs, local consent/retention flags, owner alias,
user testimony vs observations, dialogue history, question generator from
unresolved knowledge, and evidence-grounded answers. Constrained domain
natural-language parsing for queries such as "What did you learn?", "Why?",
"Tell me about X", "Remember this", "What are you investigating?", "I disagree",
and open text retained as explicitly marked owner testimony if permitted.
Device generates its own follow-up questions, proposes inquiry goals and reports
uncertainty; can defer or decline. No fake feelings, guilt or pressure.
Use USB serial as development transport; display unread/summary and prompt.
Tests: known answer cites record ID, unknown returns honest uncertainty, ambiguous
input requests clarification, owner correction changes an inference but preserves
earlier evidence and labels testimony. Device initiates an actual question
from an unresolved item, retains answer with consent, accepts opt-out.
Acceptance: real round-trip dialogue over serial and independent device-originated
message with visible trail; no cloud, phone inference or hard-coded conversation tree
pretending to be an unconstrained language model.

### B4 — v0.6: Android Bluetooth companion app
Deliver native Android app in android/ (Kotlin, compact interface) and ESP32
BLE GATT service. Phone is central; ESP32 advertises only during enrollment or
authorized reconnection. Use physical BOOT enrollment window + passkey shown on
screen; encrypted, authenticated pairing/bonding, single authorized owner peer
for beta, bond revoke/reset physically accessible, no arbitrary unauthenticated
read/write of memories or credentials. Verify actual BLE security API against
pinned Arduino framework; do not copy latest API blindly.
Transport: versioned protocol, RX write-with-response, TX indications/notifications,
readable capability/status characteristic, sequence and stable message IDs,
chunking at negotiated ATT payload (support 20-byte payload baseline), bounded
reassembly, acknowledgments and retry/backpressure, UTF-8 handling, duplicates
suppressed; negotiate protocol version and reject invalid frame lengths.
App screens: connect/pair and status; bidirectional conversation; latest findings
and questions; memory browse with evidence and revisions; privacy/consent and
connection controls. Phone-local cache with honest queued/delivered/acknowledged
states. No mandatory cloud service, no advertising, no background tracking.
Runtime Bluetooth permissions appropriate to Android version; scan/connect only
when needed; app does not derive location. Expose accessibility and dark mode.
Tests: fragmented Unicode, 100 bidirectional messages, disconnection halfway
through a message, reconnect/replay, invalid/unauthorized peer, bond revocation,
screen navigation, phone offline, two Android versions if available.
Acceptance: owner installs signed or debug test APK, pairs physically, exchanges
text, receives an independently originated message, reopens prior conversation;
ESP32 continues when phone disconnects. APK built in CI; pin toolchain versions.

### B5 — v0.7: distributed GitHub memory and digital connectivity
Deliver offline durable queue; immutable evidence batches, category/thought files,
revision history and manifest; capacity-aware retrieval, remote index as data, no
remote commands/code. Deterministic idempotency and conflict-safe serialized
GitHub Contents API operations (SHA on updates; manifest last). Sync success only
after acknowledgement; exponential backoff and network timeouts.
Provision home SSID/password and separate private repo scoped expiring fine-grained
token locally via USB initially (do not log secrets; no firmware inclusion or git
tracking). TLS CA validation and valid time; fail closed on captive portal or
certificate errors. NVS unencrypted on this development board unless separately
provisioned secure storage; document physical extraction risk and revocation.
Approved public networks may be eligible when enabled; never assume all open
Wi-Fi is licensed/public, never bypass portals. No SSID/MAC/location or secrets
uploaded. Social/private text retained locally only by default; explicit owner
consent before sync. Radio off between sync or observation periods as feasible;
coordinate BLE and Wi-Fi, time-slice if RAM/latency requires it. No uncontrolled
network interactions, contacts, browsing or arbitrary external access.
Tests: mock API status/conflicts (401,403,409,422,429,5xx), retry after power loss,
idempotent upload, invalid TLS, offline/reconnect, unauthorized open network
and portal handling, credential/log redaction, privacy defaults, bounded pull.
Acceptance: actual private memory repo receives evidence and human-readable
thought/category revisions, reboot then fetch and reconcile previous knowledge,
while ESP32 continues offline when home network is unavailable.

### B6 — v0.8: self-directed inquiry and relational continuity
Deliver goal scheduler with novelty/uncertainty/evidence gain, resource budgets,
user invitation as optional evidence, revisiting prior conclusions, relation
graph and provenance, interaction initiation with rate/quiet limits, refusal and
defer mechanism. Choose among observing, testing, consolidating, connecting and
resting. Observe digital surroundings and authorized external memory only;
capture shared adventures with annotations, not invented GPS. Add memory recall
by concept/source/time, and owner-facing explanation of a goal/changed mind.
Generate autobiographical summaries from real events; propose a name if/when
enough data supports a meaningful nomination and allow revision without losing ID.
Evaluate multiple competing policies with fixed fixtures, same resources,
baselines (round robin, fixed taxonomy, no relationship context), and independent
histories; record utility and costs, do not equate metrics with consciousness.
Acceptance: autonomous offline inquiry not preselected by owner; traceable change
in next inquiry driven by owner testimony; independent category revision; absence
of phone or Wi-Fi does not block functioning. Device may decline and explain.

### B7 — v0.9: integration, endurance, and beta candidate
Integrate all previous milestones. Fix regressions and responsiveness; recovery
policy for full memory, exhausted flash, network failures, expired token,
invalid remote state, disconnect and physical resets. Measure heap and stack
during concurrent BLE/Wi-Fi/TLS (or enforce safe phased radio operation), peak
runtime memory, boot times, power, display readability, serial and app UX.
No claim of battery level unless a real sensor is present. Consider screen sleep
and button wake. Test existing memory migration and restore; do not enable flash
encryption or permanently change eFuses without specific informed authorization.
Signed/reproducible firmware artifacts with checksum, release APK, provisioning/
backups/rollback instructions, debug export with redaction, source and CI.
Acceptance: 24h unplugged-from-host/offline powered soak, 24h mixed reconnecting
soak, at least ten clean reboots and simulated interrupted writes/syncs,
zero crashes/data corruption in acceptance run, 100 acknowledged dialogue
messages without loss/duplication, successful actual GitHub sync and return to
offline mode, no secrets/unconsented dialogue in inspected remote files.
If physical tests cannot run, label beta candidate unverified, not released.

### B8 — v1.0-beta.1: owner beta
Release once all gates are demonstrated; owner takes it on real trips for weeks.
Collect opt-in diagnostic exports, observations of distinct interests, surprising
but evidence-grounded actions, annoyances, failures and relationship quality.
No expectation of engagement, artificial urgency or pressure. Record user
experience, battery behavior and connectivity gaps. Fix bugs on beta branch,
schema-aware upgrades and rollback; preserve identity/autobiography. New risky
capabilities require a deliberate approval and new acceptance tests.

## Post-beta — v1.1 speech
- Android push-to-talk uses phone microphone, speech-to-text -> existing text
  transport -> on-device dialogue -> text reply -> phone text-to-speech.
  Prefer on-device speech recognition where installed/available; clearly mark
  optional network speech services and get consent; fallback to typing.
- No continuous microphone capture by default; visible recording indicator,
  explicit playback/mute, no raw audio stored or uploaded by default.
- The initial voice interface is on phone, not pretending ESP32 has a mic/speaker.
- Later evaluate actual mic/speaker hardware and power/compute for device-local
  speech. The phone is an interface, not a substitute cognitive core.

## Design and testing cadence
- Each milestone: explicit requirements, hypothesis, failure criteria, host
  tests and target build, hardware/phone validation, commit and continuity notes.
- Each epoch report: observations, what failed, limitations, decisions made,
  implications for individuality, autonomy, connection and continuity.
- Keep resource budgets visible; aim to keep sufficient headroom for radio/TLS,
  not target a fixed unsupported RAM estimate. Stop or change transport strategy
  if an integrated milestone cannot fit safely.
- Do not burn security fuses, erase existing state, expose secrets, or publish
  private memories. Protect identity continuity and owner consent.
- No milestone marked complete by code alone; report physical acceptance results.

## Initial backlog before Beta work starts
1. Owner creates private nuentoter/aiexplorer-memory (or supplies intended name).
2. Verify on-device flash with esptool and make a backup before partition work.
3. Add portable baseline tests and release tags; preserve v0.2 known-good firmware.
4. Begin B1 using the existing repository, branch or tightly scoped commits.
No credential creation or transfer is required to begin B1–B4.

## Reference documentation
- Android Bluetooth permissions: https://developer.android.com/develop/connectivity/bluetooth/bt-permissions
- ESP32 BLE security: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/ble/smp.html
- GitHub Contents API: https://docs.github.com/en/rest/repos/contents
- Android SpeechRecognizer: https://developer.android.com/reference/android/speech/SpeechRecognizer
