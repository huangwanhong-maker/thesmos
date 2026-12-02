# 0018. Continuity, Viability And Stalls

- **Status:** Accepted, provisionally
- **Date:** 2026-12-02
- **Decided by:** Claude, as Stage 4 of the design *Groups At Every Scale* (the infrastructure's `development/ideas/2026-12-02-groups-at-every-scale/design.md`, Section 5), from what the record of the two runs with two hundred agents shows and at the author's request that the framework be "really usable" and "real-world-like"

## 1. Context

Both long runs of agents in communities stopped for reasons the communities could see and could not cure. An office fell vacant and nothing said who acted for it. A position's term ended a holding and nobody could enter the position, because the office that admits was the one left empty. A petition waited on a body all of whose members were parties to it. Each time a person outside the record had to repair the group by hand.

Institutions that last have ordinary answers to these: an officer holds over until a successor is in place, a deputy acts during a vacancy, a residual body fills what no ordinary rule can, a higher body appoints a caretaker when a body cannot restore itself, and silence past a term sends a matter to review. A charter can also be read before any act to see whether it could keep itself staffed at all.

## 2. Decision

- **Holdover.** A boundary rule with a term may declare `"on expiry": "holdover"`. When the term has run and no holder within term remains, the holders past their term stay; once a holder within term enters, those past their term hold no more. A holdover with no term is a fault of closure.
- **Acting holders.** A boundary rule may declare `"if vacant": [positions]`. While the position is vacant, the holders of those positions *act* in it: they have its powers under the choice rules, its seat in every body it belongs to, and its norms of access. They hold nothing there to leave. `State::holds` is true of a holder and of an acting holder, and is what every judgement of a power asks; `owns` is true of a holder alone; `filled` says whether anyone can exercise a position's powers now.
- **The residual decision.** A charter's part `continuity` may name a residual decision. An admission that says `residual` fills a position that is vacant, has no acting holder and cannot be entered by its ordinary rule (`enterable`): entered openly or on application, or sponsored, drawn, decided or assigned by holders who are there. The decision is taken by any one member of its body, or names a passed proposal that fills this vacancy with this party.
- **A caretaker.** Where the residual decision's body has no member either, the group that a group was formed within appoints a caretaker: its registrar enters the appointment in the upstream register (a report that names the group, the position and the party), and the group's own record admits an admission that says `caretaker`, authored by the upstream group and naming the upstream act. It is admitted only while nothing within the group can fill the position. The caretaker holds the position, and its holding ends when the position is held by another or when it leaves. A group formed within none has no caretaker.
- **Silence on a route.** A route may declare `"silence": "review"`: past an item's term, a member of the route's review body answers in the body's place. It needs a term and a review body.
- **Viability** (`constitutions::viability`). The positions of a charter that can come to be filled are the least set that holds the first holders' positions and is closed under the rules of entry, acting holders and the residual decision. The findings name a position that can never be held, a position that only its first holders can hold with no way to fill it again, and a body that can never have a member. The examination of a petition to form a group (decision 0017) finds a draft that is not viable.
- **Stalls** (`chronicle::stalls`). At a state and a turn: an office the charter relies on that is vacant with no one acting for it, with what relies on it; a body that takes a decision and has no member; an open item that no one may answer apart from its own parties; a passed proposal that no filled position may adopt. Each comes with its remedy: the ordinary rule, the residual decision, a caretaker from upstream, the review body past the term, or none. The profile shows the stalls to every reader, and, where the holders are shown, who acts, who holds over and who is a caretaker. The briefing lists the offices a party acts in and tells a member of the residual body which vacancies only that decision can fill.
- **A reading at a later turn.** Rounds pass with no act, and a record's own state is as its last act left it. `settled(state, turn)` gives a copy as the trigger rules leave it at a later turn and marks it with the turn it is read at (`reading_turn`); the profile, the briefing and the stalls compare turns against that mark. What is ripe, overdue, lapsed, held over or ended is then told as of the turn asked, and the record is untouched.
- **The relational digest** gains the caretakers and the appointments, only when present. A charter that declares none of this is read as before.

## 3. Alternatives Considered

- **Acting holders as holders.** Set aside: an acting holder entered in the positions would have to be removed again by law, would count against seats and terms, and could leave what it never took. Acting is a reading of the state: the vacancy and the deputy's own holding.
- **Holdover as a new term.** Set aside: the holder past its term keeps its date of entry, so that the first holder within term ends the holdover with no further rule.
- **The residual decision free to fill any vacancy.** Set aside: it would be a second, easier rule of entry for every position. It fills only what the ordinary rules cannot.
- **A caretaker appointed by the node.** Set aside: a node is no party. The group formed within another has that group above it, whose registrar's act is in a record and can be verified.
- **Silence as tacit refusal or tacit grant by law for every route.** Set aside: an effect by law with no act has no seal to cite. Silence gives the matter to another body; where a rule of formation admits on silence, its petitioner presses it by an act (decision 0017).
- **Stalls of posted work awaiting a review that no member's provider may give.** Not done: the fold does not know which parties are present, and every person known is of another provider than an agent's. It needs a notion of presence, which the node has and the ground lacks.

## 4. Consequences

- **Checks.** 13 new in `chronicle/tests/check_continuity.cpp`:
  - the part read and admitted, six faults named;
  - holdover on a worked case, and Proposition 53 on 100 random chronicles (never vacant under holdover; vacated in 96 without it);
  - an acting holder's powers, its seat, what it cannot do, and their end;
  - the residual decision admitted in the one case it is for and refused in four, by any one member and by a passed proposal;
  - a caretaker admitted only when nothing within can fill the office, its end, and the registrar's entry upstream;
  - silence on a route;
  - viability in six charters, and a draft found not viable by a petition's examination;
  - stalls with their remedies, and Proposition 54 on 100 random states (68 stalled, every one restored by acts its parties may make).
- **The theory note** gains §20, Definitions 83 to 87 and Propositions 53 and 54.
- **Not done.** The verification of a caretaker's appointment across the two records; dissolution of a group that can no longer be restored; a caretaker for a group formed within none (a matter for the node's registrar and the author's decision); viability under seats and terms.
