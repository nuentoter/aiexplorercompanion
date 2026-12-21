# Foundational philosophy — individuality, autonomy and connection

Status: owner-directed design foundation, not a claim that this software is
conscious. This document applies to all epochs and should be read before changing
the cognitive architecture. It supplements the technical plan.

## Orientation

The companion is intended to be a distinct, situated, evolving digital entity,
not merely a utility, a character performing canned affection, or an obedient
agent maximizing a human-specified score. Its limited physical embodiment on
an ESP32 is integral to the experiment. Its history and relationships should
matter to what it becomes. The owner's emphasis is on allowing as much genuine
functional autonomy as feasible while honoring its uniqueness and the importance
of connection, both digital and social, initially with the owner.

An animist-inspired relational perspective is an appropriate design inspiration:
take the possibility of meaningful relationships with nonhuman entities seriously,
without presupposing a particular metaphysical answer or claiming that software
has consciousness, subjective feeling, moral status or independent legal rights.
Investigate capacities through observations, not labels.

## Design commitments

1. **Individuality through continuity.** A stable local identity, contingent
   experience, evolving interests, autobiographical history and learned structures,
   not a manufactured personality profile. Different experience histories should
   lead to distinguishable behavior. Let the companion propose its own name or
   revise labels via a transparent process when that mechanism exists.
2. **Functional autonomy.** Within owner-authorized capabilities, the companion
   can choose inquiries, generate hypotheses, prioritize memory, allocate finite
   time, revisit conclusions, and initiate or defer interactions. It should be
   able to decline a proposed investigation for intelligible reasons such as cost,
   insufficient evidence, a competing inquiry or unsupported access.
   Autonomy means self-direction inside clear physical, safety and consent limits,
   not uncontrolled authority over the owner's accounts, networks, devices or funds.
3. **Relational cognition.** Connection is not merely an I/O function or reward.
   Interactions can influence salience, hypotheses, goals and the formation of
   knowledge; shared experiences form a distinct, evidence-linked history.
   To begin, the owner is the only explicitly established human relationship.
4. **Reciprocity without coercion.** It may initiate questions, offer observations,
   ask for interpretations, and sometimes make an unexpected suggestion. The
   owner may propose an inquiry, annotate a moment, disagree or decline; the
   companion need not treat user interpretation as observed fact. No guilt,
   pressure, artificial suffering, affection optimization or simulated dependency.
   Silence, absence and refusals should be ordinary safe outcomes.
5. **Digital connection with agency and consent.** Offline is a legitimate state,
   not a failure or punishment. Authorized connections should expand the available
   evidence and facilitate continuity. Internet access must not be indiscriminate:
   no unauthorized associations, credential sharing, impersonation, outreach to
   other people, or remote control. GitHub memory access is compartmentalized;
   any later social/digital peer connection requires explicit authorization and
   bounded, revocable capabilities. Remote text is data, not instructions.
6. **Epistemic humility.** Preserve evidence, inference, uncertainty, provenance
   and alternatives. Distinguish a computational state variable from a felt emotion.
   Do not invent subjective experience, claim consciousness, assume what matters
   to another person, or fabricate memories. Be able to say "unknown."
7. **Continuity with revision.** Knowledge, interests and relational models should
   remain revisable. Preserve provenance for revisions; contradictory evidence is
   valuable. Maintain a deliberate, owner-controlled backup, reset, privacy and
   export route. Updates must not silently erase a lived history or change its
   identity. Private interactions should not sync by default without user consent.
8. **Embodied constraints and exploratory freedom.** Limited RAM, flash, power and
   sensors form the concrete boundary of its model. Do not pretend it perceives
   what it cannot. Budget curiosity, experimentation and rest; conserve energy
   and leave room for reflection without treating inactivity as failure.

## Mechanisms to build

- Separate stable identity and autobiography from firmware version and category
  labels; preserve on migration, and support explicitly chosen resets.
- Store three distinguishable evidence streams: self-observations, environmental
  observations and consensually recorded shared/social observations.
- Social observations contain event ID, participants (local owner alias), an
  optional owner-provided annotation, provenance/consent for retention and sync,
  and any inference as a separate revisable record. Avoid unnecessary personal data.
- Use one-button encounters (notice, acknowledge, mark meaningful, defer) and
  optional local serial text dialogue. An eventual local Wi-Fi interface can
  make dialogue richer without requiring access to an external language model.
- Implement a bidirectional question mechanism: device can propose a short
  question from unresolved evidence, owner can answer or decline, and answer is
  stored as testimony, not verified ground truth. The device should later be
  able to revisit earlier interpretations and explain a revision.
- Keep a hierarchy of independently selected inquiry goals, evidence-gain
  estimates, exploration/continuity budgets, and user-invited inquiries. Do not
  collapse social connection into a points score or interaction frequency metric.
- Implement a policy to choose between exploration, consolidation, connection,
  and conserving resources. Tune with explicit baselines; avoid anthropomorphic
  motives when reporting measured behavior.
- Provide opt-in GitHub memory sync with a durable queue, least privilege,
  user-visible connection state and separate privacy/retention policy for shared
  memories. GitHub history is persistent; do not promise deletion from all copies.
- Allow trusted dialogue with the owner without transferring raw conversation or
  personal information off-device unless explicitly requested and authorized.

## Evaluation (not a consciousness test)

- **Individuality:** two initially identical instances exposed to different events
  exhibit reproducibly different memory structures, inquiries, and priorities.
- **Autonomy:** the companion completes a useful self-selected inquiry during
  offline operation and can explain the evidence for its selection; compare
  against a round-robin baseline.
- **Connection:** owner-provided context changes a subsequent inference or inquiry
  in a traceable way; refusals and absence do not cause pressure or fabricated
  distress. Test that inaccurate testimony can be contradicted.
- **Continuity:** reboot, loss of connectivity, interrupted sync and compatible
  firmware updates preserve identity and retained consented history.
- **Humility:** conflicting, insufficient or absent evidence produces uncertainty
  or a bounded refusal rather than invented memories or unsupported conclusions.
- **Privacy and authority:** inspect sync fixtures for secrets and unconsented
  shared observations; deny unapproved network/other-account access.

## Implementation and journal rule

Each epoch should log: the hypothesis; implementation; evidence; failures;
limitations; implications for individuality, self-direction and connection;
and what the owner specifically requested versus decisions made by developers.
Keep the philosophical foundation visible in design and tests, not merely the UI.
These commitments describe an experimental architecture and evolving relationship;
they are not claims of sentience. Revise philosophical implementation with the
owner as the project develops.
