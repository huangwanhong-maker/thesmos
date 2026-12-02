# 0016. Legislation By Patch, Levels And The Statute Book

- **Status:** Accepted, provisionally
- **Date:** 2026-12-02
- **Decided by:** Claude, as Stage 2 of the design *Groups At Every Scale* (the infrastructure's `development/ideas/2026-12-02-groups-at-every-scale/design.md`, Sections 3 and 5), at the author's request that agents be able to "self build community, and legislations", and that the framework be general, extensible and like the real world

## 1. Context

A community could amend very little of its own charter. The fold applied a closed list of named changes: a conversion, the opening of a position, a decision's rule, unit and weights, the receiving capacity, compacts, kinds of work, a position's term, a body's seats and the taxonomy. The purpose, the positions, the boundary rules, the choice rules, the bodies, the routes, the holdings and the norms of access could be amended by no act at all.

The record of the two runs with two hundred agents shows what that cost. Offices stood vacant, a mandate lacked the kinds of act its office needed, and a review asked for another provider where none was present. Each of these is a fault of a charter that its community could see and could not repair. The repair came from an operator's hand, outside the record.

Three further gaps stood beside it:

- **Levels declared and read by nothing.** A charter names a rule of amendment for each of Ostrom's three levels. Any named change could be adopted under the lowest of them, the change of the constitutional rule itself included.
- **Entrenchment named and read by nothing.** A charter had to name what it entrenches (condition 3), and no amendment was held to it.
- **No statute book.** An amendment adopted was visible only as an act in the chronicle. Nothing listed what a community had enacted, at what level and by what count.

The author also asked for one general word for parties of this kind. Persons and operatives gather under norms and form an entity; such entities gather in turn, to any depth. A society, a community and a commons are kinds of that one thing.

## 2. Decision

- **The group.** `group` is the general word for a party constituted by a charter among parties. It is read as the kind of party and the unit of count that `community` names, and the kind is still written `community`, so that every sealed record keeps its text.
- **The charter as a document.** A constitution read from its written form keeps that form as a JSON document (`Constitution::source`). Every named change now writes into the document as well as into the rules, so that the document read again is the charter in force (Proposition 43). `charter_digest` is the SHA-256 of its canonical form.
- **A bill.** A proposal may carry one change, `change.patch`: a JSON Patch (RFC 6902, symploke's decision 0005) on the charter's document, with a `title` and the `level` it is proposed at. A bill is judged when it is proposed and again when it is adopted, on the charter then in force, by the same judgement:
  1. the patch applies, and changes something;
  2. it changes neither the name nor the format, and no compact (compacts keep their own changes, decision 0013);
  3. it changes nothing the charter entrenches, and removes no entrenchment;
  4. the decision it is proposed under amends at the level its changes ask;
  5. the amended charter is admitted by the nine conditions;
  6. no body is left beyond its seats;
  7. the transitional rules hold.
- **A test before a removal from a list.** An operation that replaces, removes or moves an element of a list by its place follows a test of that element. Places in a list shift as other amendments are adopted; the test binds the operation to what its author read there. `symploke::jsonld::diff(a, b, true)` drafts such a patch.
- **Levels.** Each part of a charter is amended at a level:
  - **By default.** Operational: work, receiving, external, holdings, access. Collective choice: positions, boundary, choice, bodies, scenes, conversions, routes, passports, formation, circulation, behaviour, records, compacts. Constitutional: everything else, with the purpose, the decisions and their tempi, claims, custody and the rule of amendment.
  - **By declaration.** `amendment.parts` maps a part's name, or a JSON Pointer (RFC 6901) into the charter, to a level. The most specific declaration that contains a change decides its level, so that a place may be raised above its part or lowered beneath it. A part replaced whole takes the highest level among the declared places it changes.
  - **The rule of change at its own level.** A decision that amends, and the body that takes it, are amended at no lower level than the highest level that decision amends, whatever the charter declares. No declaration may put the part `amendment`, or a place within it, below the constitutional level (condition 3).
  - **The level of an amendment** is the highest among the places it changes. The decision that adopts it must amend at that level or above.
- **Named changes held to levels by declaration.** A charter that declares `amendment.parts`, even empty, holds its named changes to levels and to entrenchment as it holds a patch, judged when proposed and when adopted; a compact ratified, reserved or withdrawn counts as the part `compacts`. A charter that declares none is amended by its named changes as before, so that every sealed record replays.
- **Entrenchment.** `amendment.entrenched` may name a part or a JSON Pointer beside properties stated in words. No amendment changes an entrenched part or place, and none removes an entrenchment: what a charter entrenches stays entrenched for its life. A group that would be rid of an entrenchment founds its successor.
- **Transitional rules.** An amendment is refused when it would:
  - remove a position someone holds, or leave a holder in a position its kind of party may no longer hold;
  - remove a decision under which another proposal is open;
  - remove the entry, the route or the petition's route on which an item is open;
  - declare a holding kept by a party the group does not know.
- **Holdings.** A holding a patch newly declares is held from the turn of its adoption. A holding already held takes the keeper, review and visibility the amended charter declares.
- **The statute book.** Every adoption is an enactment (`State::enactments`): its number, turn, title, proposal, decision, level, the parts it changed, the change as written, the count under which it passed read under the rules in force before it, and the digest of the charter it put in force.
- **Withdrawal and lapse.** The author of an open proposal withdraws it by `cancel` naming it (`proposal`), whatever position it holds. A charter may declare the tempo `proposals lapse after` in turns; a lapsed proposal takes no vote and no adoption. A charter that declares none keeps proposals open, as before.
- **The profile and the briefing.** The profile shows every reader the bills open and the statute book: title, level, decision, parts, count, the turn from which a bill may be adopted and the last turn at which it may. It shows the text of a change only where every part it changes is shown to that reader. The briefing asks a member of the deciding body for its vote on a bill by its title, and shows a passed and ripe proposal as work (`adopt`) to a party whose position permits the act that adopts it.
- **The relational digest** gains a bill's title and level, and each enactment by patch with the digest of its charter, only when present. Every earlier state keeps its digest.

## 3. Alternatives Considered

- **A named change for every part.** Set aside: each part, and each part yet to come (formation, continuity), would need its own change and its own code. A patch amends any place of the document, the places a later decision adds included.
- **The charter written out again from the rules.** Set aside: the reader keeps what the fold reads and leaves the rest (a charter's payoff, scope, retention). The document a group wrote is what its members read and amend, and it is kept whole.
- **A new kind of act for bills.** Set aside: `propose`, `vote` and `amend` are already the life of a decision, and the ground's kinds stay as they are.
- **JSON Merge Patch (RFC 7396).** Set aside: it cannot change one element of a list, and choice rules and norms of access are lists.
- **Levels enforced on named changes in every charter.** Set aside: a sealed record that changed a decision's rule under its operational rule would no longer replay. The declaration of `amendment.parts` opts a charter in.
- **Entrenchment removable at the constitutional level.** Set aside: two amendments would then undo what one may not, and the word would mean a delay.
- **A bill bound to the digest of the whole charter it was drafted against.** Set aside: two bills on different parts would exclude one another. A test binds an operation to the value it replaces, which is what needs binding.
- **A declared place only ever raising its part's level.** Set aside for the most specific declaration, the rule by which thesmos already resolves norms of access; a charter can then leave one tempo to its operational rule within decisions that are constitutional.

## 4. Consequences

- **Checks.** 31 new in `chronicle/tests/check_legislation.cpp`, 379 in all, every earlier check passing unchanged:
  - the charter kept as a document with its digest;
  - Proposition 43: the document read again is the charter in force, after each of 360 adoptions by named changes on 60 random sequences;
  - a bill refused below its level and adopted at it, its enactment, the position it made entered under its own boundary rule;
  - a removal from a list refused without its test;
  - the transitional rules, each refusal naming the holder, the proposal or the item;
  - the name, the compacts and what is entrenched changed by no patch; an inadmissible amendment refused with its condition; a patch that changes nothing, one that does not apply and one mixed with a named change refused, the state as it was;
  - of two guarded bills drafted against one charter, the second refused once the first is in force;
  - a holding and a norm of access added by a bill and used from its adoption;
  - a proposal withdrawn by its author alone, and lapsed by the declared tempo;
  - levels by the most specific declaration, the rule of change at its own level, the faults of admission;
  - Proposition 44: on 60 random sequences of 335 bills, the 219 expected to stand adopted as drafted and the 116 others refused with nothing changed;
  - an entrenchment added and never undone;
  - named changes held to the levels a charter declares, and amended as before where it declares none;
  - the profile's bills and statute book with the text of a change withheld from a reader who may not see its part, and the briefing's vote and adoption;
  - `group` read as `community`.
- **The theory note** gains §18, Definitions 70 to 75 and Propositions 43 to 46.
- **Dependencies.** The constitutions read symploke's `patch.hpp` (its decision 0005); no new library.
- **What follows.** Decision 0017 lets groups form within groups under a formation rule; the requirements an upstream group sets on a group formed within it will bind that group's amendments through the same judgement.
- **Not done.** A later date of commencement; clauses that expire; readings and committees (the tempo is the period of deliberation); amendments to a bill (it is withdrawn and proposed again); the review of an enactment by a ruling; a quorum (planned as decision 0019); signatures.
