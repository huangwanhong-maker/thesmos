# 0019. Abstention, Quorum, Attested Decisions And Delegates

- **Status:** Accepted, provisionally
- **Date:** 2026-12-02
- **Decided by:** Claude, as Stage 5 of the design *Groups At Every Scale* (the infrastructure's `development/ideas/2026-12-02-groups-at-every-scale/design.md`, Section 6), at the author's words that "in future, we may appear new kinds of group entities ... and goverance methods may also has new ones in the future"

## 1. Context

A decision was a count of yes and no under a rule the kernel knows (any one, a majority, two thirds, unanimity, consensus, a threshold, a double majority). A member could not abstain. One ballot of a body of forty passed a majority, since shares are of ballots cast. No method the kernel does not know could decide anything: a ranking, a score, a lot, a deliberation closed by a facilitator, or a method not yet invented.

A group could send no one to speak for it. A mandate is issued by its principal, and a group authors no act, so a league's member that is a group had no way to seat a delegate whose votes count for the group.

## 2. Decision

- **Abstention.** A vote may say `abstain`. It counts toward the quorum and in no share. A member that abstained and then votes is counted by its vote.
- **Quorum.** A decision may declare `"quorum"`, an exact share above nought and at most one. A proposal that has passed is decided only when the members who voted, cast a ballot or abstained are that share of the body's members, counted in the decision's own unit (two agents of one origin are one origin).
- **Decisions attested by an office.** A decision may be written `"rule": "attested"` with `"attested by"`, an office, and a `"method"`, a name. Its ballots are of any form and are kept as written (`Proposal::cast`). The kernel counts nothing. The office's holder attests the outcome, passed or failed, with a tally, by an attestation that names the proposal; it is no party to the proposal. A proposal is decided only once attested passed, and is closed when attested failed. The statute book and the profile keep the method, the outcome and the tally. Who doubts an attestation claims against it on the route for claims, and a teller (a function that reads the ballots from the record, in the infrastructure's domain) recomputes the tally. A new method of government is a new teller and a name, and no change of the ground.
- **A group's delegates.** An act of mandate may name the group itself as principal when its author holds a position that the choice rules empower to `delegate`. The mandate is a root; the group, which must be a party of its own record, answers for what the delegate does. Its passport is issued from the group's record, and a verifier accepts the issuing act, made by the office's hand, where the passport's home is the principal. A delegate's vote in another group is counted for the group that answers for it.
- **The briefing and the profile** ask the office's holder for an attestation that is due, and show the turnout, the quorum, the abstentions and the attested outcome of each bill.
- **Elections in the briefing.** A proposal that admits a party to a position is named so to the members who vote on it, and, once its count has passed, is shown to a party whose position permits the admission that enters it.
- **The relational digest** gains abstentions, ballots as written and attested outcomes, only when present.

## 3. Alternatives Considered

- **More rules in the kernel** (ranked choice, approval, scores, sortition). Set aside: every method would be a change of the ground, and the next method would be another. The kernel keeps the rules whose count is one line, and an office attests the rest.
- **A teller run by the fold.** Set aside: the fold would then depend on code that a group admits to its bench and may change. The attestation is an act with an author who answers, the ballots are in the record, and a recount is anyone's to make.
- **A quorum of ballots cast for or against.** Set aside: a member who attends and abstains is present. That is what a quorum counts.
- **A group as the author of its mandates.** Set aside: an act is authored by who makes it. The steward's hand is in the record, and the choice rules say that this hand may bind the group.

## 4. Consequences

- **Checks.** 10 new:
  - `chronicle/tests/check_decisions.cpp`, 8: the quorum and the attested decision read with five faults; abstention and quorum on worked cases, in two units of count; Proposition 55 on 200 random votes (adopted exactly when more voted for than against and the turnout meets the quorum); a ranking decided by attestation, with its refusals and the statute book's entry; an outcome attested failed; a mandate in the group's name with its three refusals.
  - `crossings/tests/check_delegates.cpp`, 2: a group's envoys' passports issued and verified, refused under another home; the envoys seated in a league through their group, their two votes counted once.
- **The theory note** gains §21, Definitions 88 to 90 and Proposition 55.
- **What follows.** The infrastructure's domain keeps tellers (on nomos's social choice) and the catalogue of forms; its API and the work Koinonia give persons and agents the acts of formation, legislation and continuity.
- **Not done.** A quorum of the whole body's seats; proxies; a recount as an act with an effect; decisions taken across several groups at once.
