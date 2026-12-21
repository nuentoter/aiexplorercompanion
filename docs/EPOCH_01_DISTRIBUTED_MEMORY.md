# Epoch 1 — Distributed memory and autonomous organization

Decision from the owner: no SD card. The companion travels offline on internal
flash, and periodically uses the internet to upload valuable thoughts, observations,
memories and reorganized knowledge to GitHub text files. It should decide what
categories exist and revise them over time; GitHub is long-term memory, not
remote cognition and not a replacement for offline functioning.

## Storage and identity
- Firmware remains in nuentoter/aiexplorercompanion. Proposed separate private
  memory repository: nuentoter/aiexplorer-memory (owner must create/confirm).
- Preserve existing NVS state, schema and migration; do not erase or expand
  partitions until actual flash capacity and backup are verified.
- Add a bounded durable outbox for valuable events with stable device identifier
  and monotonic event IDs; never overwrite unsynced important records silently.
  Record overflow/refusal and prioritize evidence over generated prose.
- Local retained state must include compact category profiles, recent evidence,
  sync cursor, pending batch and last remote manifest version.
- Boot/uptime are authoritative local timestamps; wall clock only once established.
- Thoughts are structured conclusions, unanswered questions, predictions and
  experiment interpretations generated from evidence, not a claim of sentience.

## Repository format (version 1)
```
README.md
memory/
  manifest.json
  batches/<device-id>/<batch-id>.jsonl
  categories/<stable-category-id>.md
  thoughts/<stable-thought-id>.md
  revisions/<revision-id>.md
```
- JSONL evidence batches are append-only and idempotent (same ID and content).
- Human-readable category files describe title, dominant features, exemplars,
  confidence, related category IDs and members. Thought files cite evidence IDs,
  state uncertainty and record the conditions under which they may be wrong.
- Manifest is the authoritative snapshot: maps stable IDs to category membership,
  active names and current revision. A move changes membership, not event ID.
  Inactive categories are marked merged/split/retired rather than erasing history.
- Upload evidence first, then write new revision/index artifacts, then publish the
  manifest last, using expected SHA. Keep unsent state until acknowledgement.
  Use serial writes; on conflict fetch the latest index and merge compatible
  changes, otherwise preserve pending records and report conflict.
- Git history retains prior versions; deletion is not secure erasure.
- Batch network requests; avoid one commit per observation. Back off after errors.

## Categorization and reorganization
- No permanent fixed list of categories. Extract a small, typed feature vector
  from each event (source, measured property, experiment, relation, novelty).
- Assign to a sufficiently similar learned prototype; otherwise create a new
  candidate category with a stable ID. Generate a label from salient features.
- Periodically measure cohesion, overlap and evidence diversity. Propose merge,
  split, relabel or reassignment when objective thresholds are met, with minimum
  support and hysteresis to avoid thrashing. Preserve prior decisions and reason.
- A bounded importance score combines surprise, evidence, novelty, unresolved
  questions and user-marked importance. Distinguish fact, inference, speculation.
- Keep evidence independent of the current taxonomy: reorganizing never changes
  what was actually observed. Use budgeted algorithms and test against a simple
  baseline with repeatable fixtures; no unsupported intelligence claims.

## Connectivity and credential boundaries
- Keep offline exploration functional without internet. Preferred home network
  provisioned locally; open public Wi-Fi only when explicitly enabled and known
  to permit access. An unlocked network is not automatically public. Never bypass
  captive portals or authentication; skip networks requiring interaction.
- Continue passive radio exploration separately from connected sync. Never upload
  network names, MAC addresses, credentials, raw packet data, or personal locations.
- Only HTTPS to api.github.com with validated TLS trust and clock synchronization.
  No insecure certificate fallback or credential transmission to captive portals.
- Fine-grained, expiring token scoped to the separate private memory repo, Contents
  read/write only (metadata read as required), no access to firmware or other repos.
  Provision secrets locally; never hardcode, print, commit or upload them.
  NVS storage is not encrypted by default; physical extraction remains possible
  unless secure storage is enabled deliberately. Rotate/revoke lost-device tokens.
- Serialize network operations, time out, turn radio off between sync attempts;
  use bounded retries and exponential backoff, especially on rate limiting.
- Pull manifest/category state on reconnection; treat remote memory text as data,
  not instructions or executable code. No remote code updates/self-flashing.

## Milestones and acceptance criteria
1. Local typed memory and autonomous clustering, native deterministic tests.
2. Durable outbox and checkpoint migration with power loss/overflow tests.
3. Local provisioning and TLS home-network connection; secret redaction tests.
4. Mock GitHub sync including absent files, SHA conflicts, interrupted uploads,
   duplicate retries, expired token and rate limit.
5. Actual private repository integration; demonstrate offline event -> GitHub
   evidence -> autonomous category revision -> reboot -> restored index.
6. Approved public-WiFi policy, timeouts and measured power budget.

Epoch 0 owner reports first firmware runs, display navigation via BOOT works,
and NVS memories persist after restart. Initial physical logs reported 16 MiB
flash although build uses a 4 MB board profile. Actual partition changes are
deferred until a verified backup and explicit migration plan.
