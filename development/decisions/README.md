# Decision Log

Each record captures one decision that shapes the structure, interfaces or tooling of thesmos.

- Records are numbered and never rewritten.
- When a decision changes, a new record supersedes the old one, and the old record's status is updated to point to it.

## 1. Index

| No. | Decision | Status |
|---|---|---|
| [0001](0001-record-architecture-decisions.md) | Record architecture decisions | Accepted |
| [0002](0002-scope-boundaries-and-dependencies.md) | Scope, boundaries and dependencies: institutions computed with, on archeion, symploke, morphe, apodeixis, calx and kategoria | Accepted, provisionally |
| [0003](0003-the-first-modules.md) | The first modules: kernel, mandates, acts, commitments, procedures, constitutions, chronicle, norms, and the schema of the ground | Accepted, provisionally |
| [0004](0004-crossings-and-votes-borne.md) | Crossings: acts that pass between chronicles with receipts, heads witnessed by notaries, exit with the record; votes counted for the party that answers for them; compacts ratified by amendment | Accepted, provisionally |
| [0005](0005-institutional-statements.md) | Institutional statements: rules in words read by a grammar in BNF, a constitution's choice rules as statements, duties and prohibitions measured as norms over a chronicle | Accepted, provisionally |
| [0006](0006-holdings-and-the-norms-of-access.md) | Holdings and the norms of access: what a community holds, norms in the grammar of institutions resolved by declared specificity, access admitted by the fold and charged along chains, visibility and transmission, the briefing and the profile read from the record | Accepted, provisionally |
| [0007](0007-passports.md) | Passports: mandates that name their communities, their holder's credential by digest, a reservation and a term in instants; splits; the passport issued by a home and verified anywhere from the document, through notaries' witnesses | Accepted, provisionally |
| [0008](0008-a-taxonomy-of-behaviour.md) | A taxonomy of behaviour: five categories, normative acts kept apart from conduct; declared kinds, categories of conduct, counts-as and trigger rules, standards of recognition; the base taxonomy as data on kategoria's ontologies; the behaviour journal joined to the chronicle; invariant G9 | Accepted, provisionally |
| [0009](0009-presentation-and-recognition.md) | Presentation and recognition: the passport as a document beneath the chronicle; parties declared by acts; `recognise` in levels; the office of status and its reports; `present` verified against the host's own record; foreign links with their status and their window | Accepted, provisionally |
| [0010](0010-levels-of-description-and-epistemic-behaviour-by-agreement.md) | Levels of description and epistemic behaviour by agreement: the base taxonomy's second version as a revision of the first (levels E, O, M, S and N, facets, bridges, practices; descriptions of occurrences at several levels); invariant G10; disclosure agreements, ratified by each side under its own rule, their records held under norms of access, denounced after notice; epistemic episodes recorded only under an agreement that covers them | Accepted, provisionally |
| [0011](0011-items-routes-and-rulings.md) | Items, routes and rulings: typed requests open items on routes; apply, question and petition declared in the base's third version; applications decided by the boundary rule (by rule, open, by a body, by an office, by lot, after a conversion), assignment and its end by an office; questions, rulings as precedent and their review; petitions met, adopted or carried; recusal and the overdue mark; invariant G8' for constitutions that declare routes | Accepted, provisionally |
| [0013](0013-transmission-counts-and-compacts.md) | Transmission, counts and compacts: an operative's reading counted as a transmission to its provider where a constitution declares it, in the base's fifth version, counts-as rules under a declaration; counts by provider and by declared weight, thresholds at exact fractions, double majorities of members and weight; compacts ratified, reserved and withdrawn by each party's own amendment, their standing read across the parties' records, each party kept apart; the disclosure agreement as the compact of its two sides | Accepted, provisionally |
| [0012](0012-posted-work.md) | Posted work: kinds of work as data (posting, taking by commitment or award, eligibility, terms, checks, review by another origin, another provider or a position, acceptance, redelivery, what comes first); the life of an item read from its record, with lapse and reopening by law and the life it was posted under; the base's fourth version with items as an effect primitive; holdings reviewed by another provider with verdicts; conditions on application that read posted work | Accepted, provisionally |
| [0014](0014-orders-terms-and-seats.md) | Orders, terms and seats: a community's order, a label the profile shows and registries read and the fold never reads; the registries it is listed in and its envoys as objects, data of the part external; a position's term, shorthand for the trigger rule that ends a position held too long; a body's seats, the fold refusing every act that would pass them; a step that settles without copying the state | Accepted, provisionally |
| [0015](0015-a-notarys-own-record-of-a-witness.md) | Verification of a notary's own witnessed passport against its admitted journal prefix | Implemented. |
| [0016](0016-legislation-by-patch-levels-and-the-statute-book.md) | Legislation by patch, levels and the statute book: the group as the general word for a party constituted by a charter; the charter kept as a document that follows every change; a bill, a JSON Patch judged when proposed and when adopted; levels of the parts by default and by the most specific declaration, the rule of change at its own level; entrenchment that no amendment undoes; transitional rules; the statute book with each enactment's count; withdrawal and lapse of proposals | Accepted, provisionally |
| [0017](0017-the-formation-of-groups-within-groups.md) | The formation of groups within groups: the part formation with a rule for each kind (founders, members, how decided, requirements, limit, term, how far it binds); the language of requirements on morphe's BNF; the petition with its draft charter, the founders' consents, the examination, the decision by rule, by an office or by a body with recusal, return, revision, review and silence; the register and the certificate; the birth verified across records; upstream law on amendments and on descendants; mandates that name every group within a group; the end of a group at its term or by its own decision; the base's sixth version | Accepted, provisionally |
| [0018](0018-continuity-viability-and-stalls.md) | Continuity, viability and stalls: holdover past a term; acting holders of a vacant office, with its powers and no holding; the residual decision for what no ordinary rule can fill; a caretaker appointed by the group a group was formed within; silence on a route sent to review; the viability of a charter with its first holders; the stalls of a state, each with its remedy | Accepted, provisionally |
| [0019](0019-abstention-quorum-attested-decisions-and-delegates.md) | Abstention, quorum, attested decisions and delegates: an abstention counted toward the quorum and in no share; a quorum as a share of the body in the decision's unit; decisions whose ballots are of any form and whose outcome an office attests by a named method, a teller recounting from the record; mandates issued in a group's name by an office empowered to delegate, their passports verified, a delegate's vote counted for its group | Accepted, provisionally |

## 2. Template

```markdown
# NNNN. Title

- **Status:** Proposed | Accepted | Superseded by NNNN
- **Date:** YYYY-MM-DD
- **Decided by:** …

## 1. Context
## 2. Decision
## 3. Alternatives Considered
## 4. Consequences
```
