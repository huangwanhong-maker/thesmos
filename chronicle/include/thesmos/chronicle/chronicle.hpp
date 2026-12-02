// The chronicle: the sealed sequence of a community's acts, and the fold that gives its relational state.
//
// Each community keeps the sequence of the acts it admitted, each sealed to the one before in archeion's hash-chained journal
// (the act's envelope as what the entry is about, its body as the entry's note). The standing relations among its parties
// (positions held, mandates and their revocations, commitments, grants, claims, proposals, assessments and what each mandate
// has been charged) are computed from that sequence by `step`, which reads the constitution in force and an act's envelope
// and never its body. A refused act changes nothing and is not entered.
//
// Proposition 1 (the design record of 2026-11-25, as corrected): given the declared parties with their relation of control, the
// constitution in force at the founding, and a chronicle that seals, the relational state is determined; two chronicles that
// differ only in bodies give the same relational state and different seals.
//
// Choice rules are read where they speak: a kind of act that some choice rule names may be made only by a holder of a position
// that the rules empower (by the author, or by the party that answers for it), and never by a holder whom a rule forbids; a kind
// no rule names is governed by its own conditions (a join by the boundary rule, a revocation by the chain, an acceptance by the
// commitment). Admissions, votes, amendments and conversions are decided by the constitution's own bodies, rules, units of count
// and tempi; an amendment that would leave the constitution inadmissible is refused.
//
// A community's holdings (decision 0006) are declared by its constitution and held from its founding. An act that consults, uses,
// deposits, modifies, lends or withdraws a holding is admitted only when the norms of access permit it under their declared
// resolution (holdings.hpp), and is refused with the norm that forbids it, the conditions it failed, or the absence of any norm.
// What it draws from a metered holding is taken from what is available and, when it is made under a mandate, charged along the
// whole chain in that holding's own unit (invariant G4, Proposition 9). Every access admitted is recorded: who, which holding, what
// was done, how much, for what purpose, and the norm that permitted it. What is deposited within a holding that declares review
// stands checked when a party of another origin than the depositor's attests it.
//
// A home issues the mandates its passports carry (decision 0007). A mandate that names its holder's credential names it by its digest;
// one whose term is stated in instants is out of its term for an act whose instant lies outside it; one that reserves has its ceilings
// charged, when it is issued, against the links a charge under its parent reaches, and what is later charged under it is charged from
// it down (Proposition 12). A record with no reserving mandate is charged along whole chains, as before.
//
// Under the taxonomy of behaviour (decision 0008), an act of a declared kind is read as an act of the kind of the ground it counts as:
// the reduct must be admitted, the declared kind's conditions hold, and the effect is the reduct's (Proposition 14); the act is kept as
// written and its reduct as its institutional reading. An act may carry the digest of the episode of conduct that constituted it, typed.
// A counts-as rule may make an act of access a transmission. Declared trigger rules are settled to each act's turn, the settlement kept
// only with an admitted act, so that every institutional effect is an admitted act's or a declared rule's over the record and its turns
// (invariant G9, Proposition 16). A revision of the part behaviour is an amendment, admitted when the revision is (Proposition 17).
//
// Under presentation and recognition (decision 0009), a founding may name its community and declare its parties, and a presentation
// declares its holder and the root principal of its chain, so that a chronicle replays from an empty registry (Proposition 21); what
// an act declares is staged before its author's authority is judged and withdrawn when the act is refused. `recognise` sets the level
// at which this community recognises another. A report by the office of status the part `passports` names may state another
// community's head, which the host then knows, and the status of a foreign mandate presented here. `present` verifies a passport
// against the heads the host's own record knows (Proposition 18), registers its links as mandates of another community and gives no
// position; an act under a foreign link stands revoked or suspended as last reported, its term in turns is not read here, and what is
// charged under it between two reports of its status is at most its slice (Proposition 19).
//
// Under disclosure agreements (decision 0010), `agree` ratifies an agreement for one side: for the principal by an act it answers for,
// under its own rule and never the community's choice rules; for the community by an office its choice rules empower to agree. The
// agreement stands in force from the turn both sides have ratified the same terms, and its record, a holding of kind "epistemic
// record", is held from then with the norms of access its terms declare. `denounce` ends it after its notice; it ends by law at its
// last turn too. A consult of the record is refused once its retention has run, or when it was erased, or by any but the principal
// when it was returned; nothing but a consult reaches it. An act that cites an epistemic record (its field "epistemic record") uses
// it for the purpose it states, which the agreement must admit and never forbid, after a consult of it for that purpose.
//
// Under items, routes and rulings (decision 0011), a request that names a type opens an item of that type on its route: an application
// (the declared kind apply), a question, a petition, or a type the constitution's routes declare; a request with no type is as it was.
// An application is decided by the position's boundary rule: at once when its entry is open, by rule, sponsored or after a conversion;
// by an admission from the body that decides, or from the office that assigns; by a draw from a committed seed. A question on a subject
// with a ruling in force is refused with the ruling cited, unless it asks the body that reviews rulings to review that ruling; a ruling
// enters the register, and an overruling comes only from the review body. A petition is met by a deposit checked within the holding
// its route names, adopted by a proposal under its route's decision, or carried by an office. Every item is answered on its route by
// a party who is not a party to it. Where the constitution declares its routes, a directive with no route is refused (G8'); where it
// declares none, routes are read from what it declares, so that every older record replays.
//
// Under posted work (decision 0012), a request that names a kind of work (its field "work") posts a work item, whose life the kind
// declares as data (thesmos's module work): taken by the taker's own commitment naming it, or by an office taking the taker's offer, only
// while the item is open and what must come first is accepted, by one the kind and the item find eligible, never by more than the kind's
// takers at once; delivered with an artefact, checked by the office the kind names where it declares a check, reviewed as the kind
// declares (by another origin, by another provider, or by a position, never from the deliverer's origin), and accepted by its office or
// decision only after a verdict the kind accepts; returned by any other verdict, delivered again within the turns the kind declares, after
// which (or at once, where it declares none) the item reopens; lapsed, reopening the item, when its term runs with nothing delivered; and
// withdrawn by its poster while no one holds it. A kind's life is amended as any rule is (change.work).
//
// Under legislation by patch (decision 0016), a proposal may carry a JSON Patch on the group's charter (its field "change.patch") with a
// title: a bill. It is refused when it is proposed unless the patch applies to the charter in force, the amended charter is admitted,
// and its decision amends at the level the parts it changes ask, or higher; it is judged again when it is adopted, since the charter
// may have changed between. The adoption puts the amended document in force and holds to transitional rules: no held position removed
// or left to a kind that may not hold it, no decision removed under an open proposal, no route removed under an open item, every new
// holding kept by an office or a known party. Every adopted amendment, by patch or by the named changes, is an enactment in the group's
// statute book: its number, title, level, decision, count and what it changed. A proposal is withdrawn by its author (cancel naming it),
// and lapses, where the charter declares the tempo "proposals lapse after", when it is still open after that many turns.

#pragma once

#include <thesmos/acts/acts.hpp>
#include <thesmos/commitments/commitments.hpp>
#include <thesmos/constitutions/constitutions.hpp>
#include <thesmos/disclosure/disclosure.hpp>
#include <thesmos/holdings/holdings.hpp>
#include <thesmos/passports/passports.hpp>
#include <thesmos/procedures/procedures.hpp>

#include <archeion/fixity/journal.hpp>
#include <archeion/fixity/sha256.hpp>

#include <apodeixis/kernel/verdict.hpp>

#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace thesmos::chronicle {

using acts::Act;
using commitments::Commitment;
using commitments::Status;
using constitutions::Constitution;
using kernel::Kind;
using kernel::Parties;
using mandates::Mandate;

struct Grant {
  std::string grantor, holder, resource;
  long long ceiling = 0, used = 0;
};
struct Claim {
  std::string claimant, against, status, finding;
};
struct Proposal {
  std::string id, decision, author;
  std::string petition;  // the petition it carries, if any (decision 0011)
  std::string title, level;  // a bill's title, and the level it was proposed at, if it named one (decision 0016)
  long long opened = 0;
  std::map<std::string, std::string> change;
  std::map<std::string, bool> votes;
  std::map<std::string, std::string> bearers;  // voter -> the party that answers for its vote
  // Decision 0019: the members who abstained; the ballots of a decision attested by an office, as written; and that office's
  // attestation of the outcome with its method and tally.
  std::set<std::string> abstained;
  std::map<std::string, std::string> cast;
  std::string attested, attested_by, method, tally;
  std::string status = "open";

  std::vector<procedures::Ballot> ballots() const {
    std::vector<procedures::Ballot> out;
    for (const auto& [voter, yes] : votes) {
      const auto b = bearers.find(voter);
      out.push_back({voter, b == bearers.end() ? voter : b->second, yes});
    }
    return out;
  }
};
struct Assessment {
  std::string by, bearer, object, criterion, value;
};
// An item opened by a request of a type (decision 0011): who asked and who answers for it, when it opened and is due, its status, what
// it is about (an application's position, a question's subject, a petition's kind), and how it closed.
struct Item {
  std::string id, type, author, bearer;
  long long opened = 0, due = -1;
  std::size_t place = 0;        // the place in the chronicle of the act that opened it
  std::string status = "open";  // open; admitted, declined, ruled, referred, upheld, answered, met, adopted, carried
  std::string position, about, subject, kind;
  std::string reviews;          // a question that asks the review body to review a ruling: the ruling
  std::string deposit, proposal;  // a petition's deposit or proposal
  long long closed = -1;
  std::string closed_by, finding;
  std::string subject_key() const { return about + ": " + subject; }
};
// A ruling in the register (decision 0011): the question it answered, its subject and reading, who gave it, what it overruled, and
// whether it stands.
struct Ruling {
  std::string id, subject, reading, by, overrules, overruled_by;
  long long turn = 0;
  bool in_force = true;
};
// An access to a holding, as admitted: who made it and who answers for it, which holding, what was done, how much, for what purpose,
// and the norm that permitted it ("open access" when no norm spoke and the kind is open).
struct Access {
  long long turn = 0;
  std::string author, bearer, holding, aim, purpose, norm;
  long long amount = 0, counted = 0;  // counted: what it counts against a quota
  std::string to;                     // a loan's borrower
  long long until = -1;               // a loan's last turn
  std::string transmit;               // the service outside the community what was reached was sent to, if the act declared one
  std::string reached;                // the provider an operative's reading reached (decision 0013), if any
};

// An enactment (decision 0016): an amendment adopted, as the statute book keeps it. Its number counts adoptions from 1; its level is
// the least level its changes asked (a patch) or the level its decision amends at (the named changes); its change is the patch, or the
// named changes as written; its count is the tally under which it passed, as exact rationals in text.
struct Enactment {
  long long number = 0, turn = 0;
  std::size_t place = 0;  // the place in the chronicle of the act that adopted it
  std::string proposal, title, decision, level, by;
  std::vector<std::string> parts;  // the parts of the charter it changed, for a patch
  std::string change;
  bool by_patch = false;
  std::string favour, total;
  long long counted = 0;
  std::string charter;  // the digest of the charter in force after it (canonical JSON), where the charter is kept as a document
};

struct Outcome {
  bool admitted = false;
  std::string reason;
};

struct State {
  Parties parties;
  Constitution rules;
  std::map<std::pair<std::string, std::string>, long long> positions;  // (party, position) -> turn of entry
  mandates::Registry mandates;
  std::set<std::string> revoked;
  std::map<std::string, Commitment> commitments;
  std::map<std::string, Grant> grants;
  std::map<std::string, Claim> claims;
  std::map<std::string, Proposal> proposals;
  std::vector<Assessment> assessments;
  std::map<std::string, std::map<std::string, long long>> used;  // mandate -> resource -> charged along the chain
  std::map<std::string, thesmos::holdings::Holding> holdings;     // what the community holds, by identifier
  std::vector<Access> accesses;                                   // every access admitted, in order
  archeion::fixity::Journal journal;                              // the seals
  std::vector<Act> acts;                                          // the acts admitted, in order, as written
  std::vector<Act> readings;                                      // each act's institutional reading: its reduct to a kind of the ground
  std::set<std::string> lapsed;                                   // commitments handed over by the lapse a trigger rule declares
  // Presentation and recognition (decision 0009).
  std::string community;                                          // the community's identifier: its founding's, else its constitution's name
  bool community_declared = false;
  std::set<std::string> declared;                                 // parties declared by acts (a founding, a presentation)
  std::map<std::string, std::string> recognitions;                // another community -> the level at which this one recognises it
  std::map<std::pair<std::string, std::string>, std::string> recognised_for;  // (community, matter) -> level, for a matter
  std::map<std::string, std::vector<passports::Head>> heads;      // another community -> the heads of it the office of status reported
  struct Foreign {
    std::string home, status = "presented";                       // presented, standing, revoked or suspended, as last reported
    long long since = 0, reported = -1;                           // the turn of its presentation and of the last report of its status
  };
  std::map<std::string, Foreign> foreign;                         // a mandate of another community's chain, presented here
  std::map<std::string, std::map<std::string, long long>> window; // foreign mandate -> resource -> charged since its status was last reported
  std::map<std::string, std::string> presented;                   // holder -> the digest of the passport it presented
  // Disclosure agreements (decision 0010).
  struct Agreement {
    disclosure::Terms terms;
    std::string digest;                                           // of the terms both sides ratified
    long long opened = 0, principal = -1, community = -1;         // the turn of the first ratification, and of each side's
    long long denounced = -1;                                     // the turn of its denunciation, if any
    std::string denounced_by;
  };
  std::map<std::string, Agreement> agreements;                    // by identifier
  std::map<std::string, std::string> records;                     // the holding that keeps an agreement's record -> the agreement
  // Posted work (decision 0012).
  std::map<std::string, work::Item> work_items;                   // by identifier
  std::map<std::string, std::string> work_of;                     // a commitment that takes, or offers to take, a work item -> the item
  // Items, routes and rulings (decision 0011).
  std::map<std::string, Item> items;                              // by identifier
  std::map<std::string, Ruling> rulings;                          // the register of rulings, by the question each answered
  // Legislation (decision 0016).
  std::vector<Enactment> enactments;                              // the statute book: every amendment adopted, in order
  // The formation of groups within (decision 0017).
  struct Petition {
    std::string kind, name;                                    // of the group to be formed
    std::string charter, digest;                               // its draft charter as written, and the SHA-256 of its canonical form
    std::vector<std::pair<std::string, std::string>> holders;  // its first holders: (party, position)
    std::set<std::string> consents;                            // the founders that consented to this draft
    long long revisions = 0;
  };
  std::map<std::string, Petition> petitions;                      // by the identifier of the item each opened
  struct Formed {
    std::string name, kind, item, digest;                      // the group, its kind, the petition admitted, its founding charter's digest
    std::vector<std::pair<std::string, std::string>> holders;
    std::vector<std::pair<std::string, std::string>> requirements;  // (text, how far it binds) of those that bind beyond the formation
    long long turn = 0, term = -1;                             // the turn of its admission; the turns of its own after which it ends
    std::size_t place = 0;                                     // the place in this chronicle of the act that admitted it
    std::string by;                                            // how it was admitted: rule, office, decision, review, silence
    std::string status = "admitted";                           // admitted (its certificate stands), founded, ended
    long long reported = -1;                                   // the turn of the last report of its founding or of its end
    std::vector<std::string> appointments;                     // the caretakers the registrar appointed to it: "position=party@turn" (decision 0018)
  };
  std::map<std::string, Formed> formed;                           // the register of groups formed within, by name
  struct Origin {
    bool formed = false;                                       // whether this group was formed within another
    std::string within, item, kind, charter, seal, root;       // the upstream group; the petition, kind and charter its certificate names; its seal and root
    std::size_t place = 0, size = 0;
    std::vector<std::string> lineage;                          // its upstream chain, root first, ending with the group it was formed within
    std::vector<thesmos::formation::Requirement> requirements;  // what it was formed under that binds its amendments
    std::vector<thesmos::formation::Requirement> descending;    // those among them that bind every group formed within it
    long long term = -1, founded = 0;
    std::set<std::string> homes;                               // the issuers whose heads its founding declared
  };
  Origin origin;
  long long ended = -1;                                           // the turn at which the group was dissolved by its own decision, or -1
  long long read_at = -1;                                         // set only on a copy made for a reading at a turn later than the last act's
  std::string ended_reason;
  // Continuity (decision 0018): the caretakers the upstream group appointed, each (party, position), until the position is held by another.
  std::set<std::pair<std::string, std::string>> caretakers;

  State() = default;
  State(Parties p, Constitution c) : parties(std::move(p)), rules(std::move(c)) { community = rules.name; }

  // Positions held and positions filled (decision 0018). A party owns a position it holds in its own name. While a position is vacant,
  // the holders of the positions it names under "if vacant" act in it and have its powers. `holds` is true of both: it is what every
  // judgement of a power asks. `filled` says whether anyone can exercise a position's powers now.
  bool owns(const std::string& party, const std::string& position) const { return positions.count({party, position}) > 0; }
  bool vacant(const std::string& position) const {
    for (const auto& [key, since] : positions)
      if (key.second == position) return false;
    return true;
  }
  bool acts_in(const std::string& party, const std::string& position, int depth = 0) const {
    const auto b = rules.boundary.find(position);
    if (depth > 8 || b == rules.boundary.end() || b->second.if_vacant.empty() || !vacant(position)) return false;
    for (const auto& p : b->second.if_vacant)
      if (owns(party, p) || acts_in(party, p, depth + 1)) return true;
    return false;
  }
  bool holds(const std::string& party, const std::string& position) const { return owns(party, position) || acts_in(party, position); }
  bool filled(const std::string& position, int depth = 0) const {
    if (!vacant(position)) return true;
    const auto b = rules.boundary.find(position);
    if (depth > 8 || b == rules.boundary.end()) return false;
    for (const auto& p : b->second.if_vacant)
      if (filled(p, depth + 1)) return true;
    return false;
  }
  bool member(const std::string& party, const std::string& body) const {
    const auto b = rules.bodies.find(body);
    if (b == rules.bodies.end()) return false;
    for (const auto& p : b->second.of)
      if (holds(party, p)) return true;
    return false;
  }
  std::string head() const { return journal.head(); }
};

// The turn from which an agreement stands in force (both sides ratified), or -1; the turn at which it ends (its last turn passed, or its
// denunciation's notice run), or -1 when nothing ends it; and whether it is in force at a turn (Definition 48).
inline long long in_force_since(const State::Agreement& g) { return g.principal >= 0 && g.community >= 0 ? std::max(g.principal, g.community) : -1; }
inline long long ends_at(const State::Agreement& g) {
  long long e = g.terms.to >= 0 ? g.terms.to + 1 : -1;
  if (g.denounced >= 0) e = e < 0 ? g.denounced + g.terms.notice : std::min(e, g.denounced + g.terms.notice);
  return e;
}
inline bool in_force(const State::Agreement& g, long long turn) {
  const long long since = in_force_since(g), end = ends_at(g);
  return since >= 0 && turn >= since && (end < 0 || turn < end);
}

// The route for a type of item (decision 0011): as the constitution's routes declare it, or, where it declares none, read from what it
// declares: questions and declared types to the route for claims, applications by the boundary rule; an empty route reaches no body.
inline constitutions::Route route_of(const Constitution& c, const std::string& type) {
  const auto& r = c.routes;
  if (r.declared) {
    if (type == "application") return r.applications;
    if (type == "question") return r.questions;
    const auto it = r.types.find(type);
    if (it != r.types.end()) return it->second;
    return {};
  }
  constitutions::Route d;
  d.declared = true;
  if (type == "application") return d;
  d.body = c.claims.route, d.review = c.claims.review, d.empty = c.claims.route.empty();
  return d;
}
// The route for a petition of a kind: as declared, or, where the constitution declares no routes, its operational amendment.
inline std::optional<constitutions::PetitionRoute> petition_route(const Constitution& c, const std::string& kind) {
  if (!c.routes.declared) return constitutions::PetitionRoute{"amendment", {}, "operational", {}, {}};
  const auto it = c.routes.petitions.find(kind);
  if (it == c.routes.petitions.end()) return std::nullopt;
  return it->second;
}
// The decision that adopts a petition on a decision route, or nothing.
inline std::string petition_decision(const Constitution& c, const constitutions::PetitionRoute& q) {
  if (q.by == "amendment") {
    const auto it = c.amendment.by_level.find(q.level.empty() ? "operational" : q.level);
    return it == c.amendment.by_level.end() ? std::string() : it->second;
  }
  if (q.by == "deposit" || q.by == "carried") return {};
  return q.by;
}
// A route's term in turns: a number of turns, or a declared tempo; -1 when it declares none.
inline long long term_of(const Constitution& c, const constitutions::Route& r) {
  if (r.term.empty()) return -1;
  if (r.term.find_first_not_of("0123456789") == std::string::npos && r.term.size() <= 9) return std::stoll(r.term);
  return constitutions::wait(c, r.term);
}
// ---- Posted work as the fold reads it (decision 0012) ---------------------------------------------------------------------------------

// A party's provider (its origin under provision): an operative's declared provider, any other party itself.
inline std::string provider_of(const State& s, const std::string& p) { return s.parties.has(p) ? kernel::origin(s.parties, p, kernel::Criterion::provision) : p; }
// The life an item lives under: its kind's as it stood when the item was posted, so that an amendment judges no past act anew.
inline const work::Kind* kind_of_work(const State&, const work::Item& i) { return &i.life; }
// Whether what must come first is accepted at a turn: every item named, and every item of each kind named that was not withdrawn (at
// least one), accepted.
inline bool first_done(const State& s, const work::Kind& k, const work::Item& i, long long turn) {
  auto accepted = [&](const work::Item& x) {
    const work::Kind* kk = kind_of_work(s, x);
    return kk && work::state(*kk, x, turn) == "accepted";
  };
  for (const auto& id : k.after_items) {
    const auto it = s.work_items.find(id);
    if (it == s.work_items.end() || !accepted(it->second)) return false;
  }
  for (const auto& kind : k.after_kinds) {
    bool any = false;
    for (const auto& [id, x] : s.work_items)
      if (x.kind == kind && id != i.id && !x.withdrawn) {  // a withdrawn item is not waited for
        any = true;
        if (!accepted(x)) return false;
      }
    if (!any) return false;
  }
  return true;
}
// A work item's state at a turn, as its kind declares its life.
inline std::string work_state(const State& s, const work::Item& i, long long turn) {
  const work::Kind* k = kind_of_work(s, i);
  return k ? work::state(*k, i, turn, first_done(s, *k, i, turn)) : std::string("unknown");
}
// The last delivery of an item that did not fail its check, or none.
inline const work::Delivery* last_delivery(const work::Item& i, const std::string& commitment = {}) {
  const work::Delivery* d = nullptr;
  for (const auto& x : i.deliveries)
    if (x.check != "failed" && (commitment.empty() || x.commitment == commitment)) d = &x;
  return d;
}
// Why a party may not take an item of a kind, or nothing: the kind's position, the item's reservation, and for a review the writer of
// the item reviewed, whose provider or origin the taker must not share where the kind says so.
inline std::string ineligible(const State& s, const work::Kind& k, const work::Item& i, const std::string& author, const std::string& who) {
  if (k.who != "anyone" && !s.holds(author, k.who) && !s.holds(who, k.who)) return "takers of " + k.name + " hold the position " + k.who;
  if (!i.eligible.empty() && !i.eligible.count(author) && !i.eligible.count(who)) return "the item " + i.id + " is reserved to others";
  if (k.other_provider || k.other_origin) {
    const auto r = s.work_items.find(i.of);
    if (r == s.work_items.end()) return "the item reviewed, " + i.of + ", is unknown";
    const work::Delivery* d = last_delivery(r->second);
    if (!d) return "the item reviewed has no delivery";
    if (k.other_provider && provider_of(s, author) == d->provider) return "the taker's provider is the writer's, " + d->provider;
    if (k.other_origin && (s.parties.has(author) ? kernel::origin(s.parties, author) : author) == d->origin) return "the taker's origin is the writer's";
  }
  return {};
}

// Whether an item is overdue at a turn: open, with a term, and past it.
inline bool overdue(const Item& i, long long turn) { return i.status == "open" && i.due >= 0 && turn > i.due; }
// The ruling in force on a subject, if any.
inline const Ruling* ruling_on(const State& s, const std::string& subject) {
  for (const auto& [id, r] : s.rulings)
    if (r.in_force && r.subject == subject) return &r;
  return nullptr;
}

// The levels of recognition, each including those before it (decision 0009, after the communities domain's federation): none; that the
// other exists; that its attestations count as evidence; that its envoys' undertakings bind it; that its decisions are honoured.
inline int level_rank(const std::string& level) {
  if (level == "none") return 0;
  if (level == "exists") return 1;
  if (level == "evidence") return 2;
  if (level == "undertakings") return 3;
  if (level == "decisions") return 4;
  return -1;
}
// The turn at which a state is read: its last act's, or, for a copy settled to a later turn for a reading (`at_turn`), that turn. A
// record's own state is read at its last act; rounds that pass with no act change nothing in it.
inline long long reading_turn(const State& s) { return s.read_at >= 0 ? s.read_at : (s.acts.empty() ? 0 : s.acts.back().turn); }

// The level at which this community recognises another: for a matter, the matter's own level where one is set, else the general one.
inline std::string recognition(const State& s, const std::string& of, const std::string& matter = {}) {
  if (!matter.empty())
    if (const auto it = s.recognised_for.find({of, matter}); it != s.recognised_for.end()) return it->second;
  const auto it = s.recognitions.find(of);
  return it == s.recognitions.end() ? std::string("none") : it->second;
}

// The party that answers for an act: the root principal of its mandate, or its author.
inline std::string bearer(const State& s, const Act& a) {
  if (!a.mandate.empty() && s.mandates.count(a.mandate)) return mandates::root_principal(s.mandates, a.mandate);
  return a.author;
}

// Who reports for the office of status (decisions 0009 and 0017). Such a report states a fact about another record, which this group's
// own fold cannot see: a head, the status of a mandate at its home, a party that exists, a group founded or ended. It is made by the
// holder of the office the part passports names, by one acting in that office, or by one who answers for either; and, where the
// charter says that upstream also reports, by a group this group was formed within, which holds no position here and vouches as the
// registry of the place a group was formed in vouches for what it registered.
inline bool upstream_reports(const State& s, const std::string& author) {
  return s.rules.passports.declared && s.rules.passports.status_also_by == "upstream" && s.origin.formed &&
         std::find(s.origin.lineage.begin(), s.origin.lineage.end(), author) != s.origin.lineage.end();
}
inline bool reports_status(const State& s, const std::string& author, const std::string& who) {
  const auto& px = s.rules.passports;
  return px.declared && (s.holds(author, px.status_by) || s.holds(who, px.status_by) || upstream_reports(s, author));
}

// The last turn at which a proposal may be voted on and decided, where the charter declares the tempo "proposals lapse after" (decision
// 0016); -1 where it declares none, as every charter before it.
inline long long lapses_after(const Constitution& c, const Proposal& p) {
  const auto it = c.tempi.find("proposals lapse after");
  return it == c.tempi.end() || it->second <= 0 ? -1 : p.opened + it->second;
}
// The digest of a charter kept as a document: SHA-256 of its canonical JSON (RFC 8785); empty where it is kept as none.
inline std::string charter_digest(const Constitution& c) {
  return c.source.is_object() ? archeion::fixity::sha256_hex(symploke::jsonld::canonical(c.source)) : std::string();
}

// ---- Holdings as the fold sees them -----------------------------------------------------------------------------------------------

// A party's origin under control, or the party itself when it is not declared.
inline std::string origin_of(const State& s, const std::string& party) { return s.parties.has(party) ? kernel::origin(s.parties, party) : party; }

// The holdings a holding is kept within, nearest first.
inline std::vector<std::string> containers(const State& s, std::string within) {
  std::vector<std::string> out;
  std::set<std::string> seen;
  while (!within.empty() && seen.insert(within).second) {
    out.push_back(within);
    const auto it = s.holdings.find(within);
    if (it == s.holdings.end()) break;
    within = it->second.within;
  }
  return out;
}

// What of a metered holding is available at a turn: its quantity less what is lent and not yet due back.
inline long long available(const State& s, const std::string& id, long long turn) {
  const auto it = s.holdings.find(id);
  if (it == s.holdings.end()) return 0;
  long long lent = 0;
  for (const Access& x : s.accesses)
    if (x.holding == id && x.aim == "lend" && x.until >= turn) lent += x.amount;
  return it->second.quantity - lent;
}

inline holdings::Target target_of(const State& s, const holdings::Holding& h) {
  holdings::Target t;
  t.id = h.id, t.kind = h.kind, t.custodian = h.custodian, t.office = h.office, t.depositor = h.depositor;
  t.within = containers(s, h.within);
  t.metered = h.metered(), t.unit = h.unit, t.visibility = h.visibility;
  return t;
}

// What the record says of a party about to act at a turn: the party that answers for it, the positions it (or that party) and its
// origin hold, the mandate it acts under, the standards under which the record attests its need (the last assessment of it under
// each criterion by a party of another origin, when that assessment says "in need"), and what the party that answers drew under
// each norm of access in the turn.
inline holdings::Situation situation(const State& s, const std::string& author, const std::string& mandate, long long turn) {
  holdings::Situation x;
  x.party = x.bearer = author;
  if (!mandate.empty()) {
    if (const auto m = s.mandates.find(mandate); m != s.mandates.end()) {
      x.bearer = mandates::root_principal(s.mandates, mandate);
      x.mandated = true;
      x.mandate_kinds = m->second.kinds, x.mandate_matters = m->second.matters;
    }
  }
  if (s.parties.has(author)) x.kind = s.parties.at(author).kind;
  x.origin = origin_of(s, author);
  for (const auto& [key, since] : s.positions) {
    if (key.first == author) x.positions.insert(key.second);
    else if (key.first == x.bearer) x.bearer_positions.insert(key.second);
    if (key.first == x.origin) x.origin_positions.insert(key.second);
  }
  // The positions acted in while they are vacant carry their powers, the norms of access among them (decision 0018).
  for (const auto& [position, b] : s.rules.boundary) {
    if (b.if_vacant.empty()) continue;
    if (s.acts_in(author, position)) x.positions.insert(position);
    else if (s.acts_in(x.bearer, position)) x.bearer_positions.insert(position);
    if (s.acts_in(x.origin, position)) x.origin_positions.insert(position);
  }
  std::map<std::string, std::string> last;
  const std::string of = origin_of(s, x.bearer);
  for (const Assessment& a : s.assessments)
    if ((a.object == x.bearer || a.object == author) && origin_of(s, a.bearer) != of && origin_of(s, a.by) != of) last[a.criterion] = a.value;
  for (const auto& [criterion, value] : last)
    if (value == "in need") x.needs.insert(criterion);
  for (const Access& a : s.accesses)
    if (a.turn == turn && a.bearer == x.bearer) x.used[a.norm] += a.counted;
  return x;
}

// ---- The formation of groups within, as the fold reads it (decision 0017) ---------------------------------------------------------
//
// A group is formed within one upstream group, by one procedure at every depth. A founder petitions (a request of type "formation"
// that carries the kind, the name, the first holders and the whole draft charter in its envelope); every other founder consents by an
// act of its own; the fold examines the petition against the formation rule of its kind; the petition is decided by the record itself
// (by rule), by an office or by a body, no party to it deciding; its admission enters the group in the register and is the act its
// certificate names. The new group's first act is its founding, which carries the certificate, and from then on its own fold holds its
// amendments to what it was formed under.

inline std::string kind_word(Kind k) { return k == Kind::community ? std::string("group") : std::string(kernel::word(k)); }

// Whether the author of an act, or the party that answers for it, speaks for a party: the party itself, or an operative for which one
// of them answers.
inline bool speaks_for(const State& s, const std::string& author, const std::string& who, const std::string& party) {
  if (party == author || party == who) return true;
  if (!s.parties.has(party) || s.parties.at(party).kind != Kind::operative) return false;
  const std::string origin = kernel::origin(s.parties, party);
  return origin == author || origin == who;
}
// The founders of a petition: the parties among its first holders, each once, in the order named.
inline std::vector<std::string> founders(const State::Petition& p) {
  std::vector<std::string> out;
  for (const auto& [party, position] : p.holders)
    if (std::find(out.begin(), out.end(), party) == out.end()) out.push_back(party);
  return out;
}
// Whether a party may found a group under a rule: anyone the group knows, a holder of any position, or a holder of a position the rule
// names; an operative founds as the party that answers for it may.
inline bool may_found(const State& s, const thesmos::formation::Rule& r, const std::string& party) {
  if (!s.parties.has(party)) return false;
  if (r.anyone) return true;
  const std::string origin = kernel::origin(s.parties, party);
  for (const auto& [key, since] : s.positions) {
    if (key.first != party && key.first != origin) continue;
    if (r.any_position || std::find(r.founders.begin(), r.founders.end(), key.second) != r.founders.end()) return true;
  }
  return false;
}
// The turns within which a petition is decided, as the part formation declares them: a number, or a tempo; -1 where it declares none.
inline long long formation_term(const Constitution& c) {
  const std::string& t = c.formation.term;
  if (t.empty()) return -1;
  if (t.find_first_not_of("0123456789") == std::string::npos && t.size() <= 9) return std::stoll(t);
  return constitutions::wait(c, t);
}

// The examination of a petition (Definition 77 of the theory note): a function of the upstream state and the petition. Its findings
// say, one by one, why the petition may not be admitted as things stand; the founders whose consent is awaited are listed apart.
struct Examination {
  std::vector<std::string> findings;
  std::vector<std::string> awaiting;
  bool passes() const { return findings.empty(); }
  bool complete() const { return findings.empty() && awaiting.empty(); }
};
inline Examination examine(const State& s, const Item& item, const State::Petition& p) {
  Examination out;
  auto finding = [&](std::string f) { out.findings.push_back(std::move(f)); };
  const auto rule = s.rules.formation.kinds.find(p.kind);
  if (rule == s.rules.formation.kinds.end()) {
    finding("this group forms no groups of kind " + p.kind);
    return out;
  }
  const thesmos::formation::Rule& r = rule->second;
  // The name: this group's own, a standing group's, or one an earlier petition asks for.
  if (p.name == s.community) finding("the name " + p.name + " is this group's own");
  if (const auto f = s.formed.find(p.name); f != s.formed.end() && f->second.status != "ended" && f->second.item != item.id) finding("the name " + p.name + " is taken by a group formed here");
  for (const auto& [id, q] : s.petitions) {
    const auto other = s.items.find(id);
    if (id == item.id || q.name != p.name || other == s.items.end()) continue;
    const std::string& st = other->second.status;
    if ((st == "open" || st == "returned" || st == "review") && other->second.place < item.place) finding("the name " + p.name + " is asked for by the earlier petition " + id);
  }
  // The draft: it reads as a charter of this name and kind, admitted by the nine conditions, and its founding would stand.
  const std::vector<std::string> parties = founders(p);
  try {
    const auto doc = symploke::jsonld::parse(p.charter);
    if (!doc.is_object()) throw std::invalid_argument("a charter is a JSON object");
    const Constitution draft = constitutions::read(doc);
    if (draft.name != p.name) finding("the draft charter is named " + (draft.name.empty() ? std::string("nothing") : draft.name) + ", and the petition forms " + p.name);
    if (draft.order != p.kind) finding("the draft charter's order is " + (draft.order.empty() ? std::string("not stated") : draft.order) + ", and the petition forms a group of kind " + p.kind);
    for (const auto& f : constitutions::admission(draft)) finding("the draft charter is not admitted (condition " + std::to_string(f.condition) + ": " + f.reason + ")");
    for (const auto& [party, position] : p.holders) {
      if (!draft.positions.count(position)) finding("the first holders name the position " + position + ", which the draft charter lacks");
      else if (s.parties.has(party) && !constitutions::may_hold(draft, position, s.parties.at(party).kind))
        finding("the position " + position + " is given to " + party + ", a kind of party that may not hold it");
    }
    for (const auto& [id, h] : draft.holdings.holdings)
      if (!h.office && std::find(parties.begin(), parties.end(), h.custodian) == parties.end()) finding("the holding " + id + " would be kept by " + h.custodian + ", who is no first holder");
    if (const std::string why = constitutions::beyond_seats(std::map<std::pair<std::string, std::string>, long long>{}, draft, p.holders); !why.empty()) finding(why);
    // The group could keep itself staffed (decision 0018).
    for (const auto& f : constitutions::viability(draft, p.holders).findings) finding("the draft charter is not viable: " + f);
    // What the rule requires of the charter, and what this group was itself formed under for every group within it.
    for (const auto& q : r.asks)
      if (const std::string why = thesmos::formation::why(q, doc); !why.empty()) finding(why);
    for (const auto& q : s.origin.descending)
      if (const std::string why = thesmos::formation::why(q, doc); !why.empty()) finding(why + ", which this group was formed under for every group within it");
  } catch (const std::exception& e) {
    finding(std::string("the draft charter does not read: ") + e.what());
  }
  // The founders: each known here and entitled to found, and enough of them.
  for (const auto& party : parties) {
    if (!s.parties.has(party)) finding("the first holder " + party + " is not known to this group");
    else if (!may_found(s, r, party)) finding(party + " may not found a group of kind " + p.kind + " here");
  }
  if (static_cast<long long>(parties.size()) < r.founders_least)
    finding("a group of kind " + p.kind + " is founded by at least " + std::to_string(r.founders_least) + " parties, and the petition names " + std::to_string(parties.size()));
  // The members: the kinds of party among the first holders, each within its bounds.
  if (r.members_declared) {
    std::map<Kind, long long> count;
    for (const auto& party : parties)
      if (s.parties.has(party)) count[s.parties.at(party).kind]++;
    for (const auto& [kind, n] : count)
      if (!r.members.count(kind)) finding("a group of kind " + p.kind + " has no first holder of kind " + kind_word(kind));
    for (const auto& [kind, b] : r.members)
      if (const long long n = count.count(kind) ? count.at(kind) : 0; !b.admits(n))
        finding("a group of kind " + p.kind + " has at least " + std::to_string(b.least) + (b.greatest < 0 ? std::string() : " and at most " + std::to_string(b.greatest)) + " first holders of kind " +
                kind_word(kind) + ", and the petition names " + std::to_string(n));
    if (!r.members_all.admits(static_cast<long long>(parties.size())))
      finding("a group of kind " + p.kind + " has at least " + std::to_string(r.members_all.least) + (r.members_all.greatest < 0 ? std::string() : " and at most " + std::to_string(r.members_all.greatest)) +
              " first holders, and the petition names " + std::to_string(parties.size()));
  }
  // The limit of standing groups of the kind.
  if (r.limit >= 0) {
    long long standing = 0;
    for (const auto& [name, f] : s.formed) standing += f.kind == p.kind && f.status != "ended" && f.item != item.id;
    if (standing >= r.limit) finding("the limit of " + std::to_string(r.limit) + " standing groups of kind " + p.kind + " is reached");
  }
  for (const auto& party : parties)
    if (s.parties.has(party) && !speaks_for(s, item.author, item.bearer, party) && !p.consents.count(party)) out.awaiting.push_back(party);
  return out;
}
// The examination of a draft before any petition is made: what a petition of this kind, name, charter and first holders, by this
// author and the party that answers for it, would find as things stand.
inline Examination examine_draft(const State& s, const std::string& kind, const std::string& name, const std::string& charter,
                                 const std::vector<std::pair<std::string, std::string>>& holders, const std::string& author, const std::string& bearer = {}) {
  Item item;
  item.type = "formation", item.author = author, item.bearer = bearer.empty() ? author : bearer, item.place = s.acts.size();
  State::Petition p;
  p.kind = kind, p.name = name, p.charter = charter, p.holders = holders;
  return examine(s, item, p);
}

// The certificate of a formation (Definition 78): the group formed and the group it is formed within, the petition, the kind, the digest
// of the charter, the act that admitted it by its place and seal with the upstream head at it, the first holders, what the group is
// formed under beyond its formation, its term, and its upstream chain. Written as canonical JSON, format noetarium.certificate/1.
struct Certificate {
  std::string group, within, item, kind, charter;
  std::size_t place = 0;
  std::string seal;
  std::size_t size = 0;
  std::string root;
  std::vector<std::pair<std::string, std::string>> holders;
  std::vector<std::pair<std::string, std::string>> requirements;  // (text, how far it binds)
  long long term = -1;
  std::vector<std::string> lineage;
};
inline std::optional<Certificate> certificate(const State& s, const std::string& name) {
  const auto f = s.formed.find(name);
  if (f == s.formed.end() || f->second.place >= s.journal.entries.size()) return std::nullopt;
  Certificate c;
  c.group = name, c.within = s.community, c.item = f->second.item, c.kind = f->second.kind, c.charter = f->second.digest;
  c.place = f->second.place, c.seal = s.journal.entries[c.place].seal, c.size = c.place + 1;
  std::vector<std::string> prefix;
  prefix.reserve(c.size);
  for (std::size_t i = 0; i < c.size; i++) prefix.push_back(passports::leaf(s.journal.entries[i]));
  c.root = archeion::fixity::hex(archeion::fixity::merkle_root(prefix));
  c.holders = f->second.holders, c.requirements = f->second.requirements, c.term = f->second.term;
  c.lineage = s.origin.lineage, c.lineage.push_back(s.community);
  return c;
}
inline std::string written(const Certificate& c) {
  using Json = symploke::jsonld::Json;
  auto whole = [](long long n) { return Json::num(static_cast<double>(n), std::to_string(n)); };
  Json j = Json::object();
  j.set("format", Json::string("noetarium.certificate/1"));
  j.set("group", Json::string(c.group)), j.set("within", Json::string(c.within)), j.set("item", Json::string(c.item)), j.set("kind", Json::string(c.kind));
  j.set("charter", Json::string(c.charter)), j.set("place", whole(static_cast<long long>(c.place))), j.set("seal", Json::string(c.seal));
  Json head = Json::object();
  head.set("size", whole(static_cast<long long>(c.size))), head.set("root", Json::string(c.root));
  j.set("head", std::move(head));
  Json holders = Json::array();
  for (const auto& [party, position] : c.holders) {
    Json h = Json::object();
    h.set("party", Json::string(party)), h.set("position", Json::string(position));
    holders.items.push_back(std::move(h));
  }
  j.set("holders", std::move(holders));
  Json requirements = Json::array();
  for (const auto& [text, binding] : c.requirements) {
    Json q = Json::object();
    q.set("text", Json::string(text)), q.set("binding", Json::string(binding));
    requirements.items.push_back(std::move(q));
  }
  j.set("requirements", std::move(requirements));
  if (c.term >= 0) j.set("term", whole(c.term));
  Json lineage = Json::array();
  for (const auto& g : c.lineage) lineage.items.push_back(Json::string(g));
  j.set("lineage", std::move(lineage));
  return symploke::jsonld::canonical(j);
}
inline std::optional<Certificate> read_certificate(std::string_view text) {
  using Json = symploke::jsonld::Json;
  auto str = [](const Json* j) { return j && j->is_string() ? j->text : std::string(); };
  auto whole = [](const Json* j) -> long long {
    return j && j->is_number() && !j->lexical.empty() && j->lexical.size() <= 15 && j->lexical.find_first_not_of("0123456789") == std::string::npos ? std::stoll(j->lexical) : -1;
  };
  try {
    const Json j = symploke::jsonld::parse(text);
    if (!j.is_object() || str(j.get("format")) != "noetarium.certificate/1") return std::nullopt;
    Certificate c;
    c.group = str(j.get("group")), c.within = str(j.get("within")), c.item = str(j.get("item")), c.kind = str(j.get("kind")), c.charter = str(j.get("charter")), c.seal = str(j.get("seal"));
    const Json* head = j.get("head");
    const long long place = whole(j.get("place")), size = head ? whole(head->get("size")) : -1;
    c.root = head ? str(head->get("root")) : std::string();
    if (c.group.empty() || c.within.empty() || c.item.empty() || c.kind.empty() || place < 0 || size != place + 1 || !holdings::is_digest(c.charter) || !holdings::is_digest(c.root) || c.seal.empty())
      return std::nullopt;
    c.place = static_cast<std::size_t>(place), c.size = static_cast<std::size_t>(size);
    if (const Json* h = j.get("holders"); h && h->is_array())
      for (const Json& x : h->items) {
        if (str(x.get("party")).empty() || str(x.get("position")).empty()) return std::nullopt;
        c.holders.push_back({str(x.get("party")), str(x.get("position"))});
      }
    if (const Json* q = j.get("requirements"); q && q->is_array())
      for (const Json& x : q->items) {
        if (str(x.get("text")).empty() || !thesmos::formation::bindings().count(str(x.get("binding")))) return std::nullopt;
        c.requirements.push_back({str(x.get("text")), str(x.get("binding"))});
      }
    if (j.has("term")) {
      c.term = whole(j.get("term"));
      if (c.term < 1) return std::nullopt;
    }
    if (const Json* l = j.get("lineage"); l && l->is_array())
      for (const Json& x : l->items) {
        if (!x.is_string()) return std::nullopt;
        c.lineage.push_back(x.text);
      }
    if (c.lineage.empty() || c.lineage.back() != c.within) return std::nullopt;
    return c;
  } catch (const std::exception&) {
    return std::nullopt;
  }
}

// The first turn at which a group has ended, or -1: the turn of its dissolution by its own decision, or the turn after the term it
// was formed for. A group that has ended admits only what winds it up: leaving, handing over, reports and answers to what is open.
inline long long ended_at(const State& s) {
  long long e = s.ended;
  if (s.origin.formed && s.origin.term >= 0) {
    const long long t = s.origin.founded + s.origin.term + 1;
    e = e < 0 ? t : std::min(e, t);
  }
  return e;
}
inline bool ended(const State& s, long long turn) {
  const long long e = ended_at(s);
  return e >= 0 && turn >= e;
}
inline bool winds_up(const std::string& kind) {
  static const std::set<std::string> k = {"say", "acknowledge", "report", "attest", "leave", "hand over", "deliver", "accept", "release", "revoke", "cancel", "answer", "consult", "withdraw"};
  return k.count(kind) > 0;
}

namespace detail {

inline bool is_access(const Act& a) {
  return a.kind == "consult" || a.kind == "deposit" || a.kind == "modify" || a.kind == "lend" || a.kind == "withdraw" || (a.kind == "use" && a.has("holding"));
}
inline bool whole_number(const std::string& v, long long& out) {
  if (v.empty() || v.size() > 18) return false;
  std::size_t k = v[0] == '-' ? 1 : 0;
  if (k == v.size()) return false;
  for (std::size_t i = k; i < v.size(); i++)
    if (v[i] < '0' || v[i] > '9') return false;
  out = std::stoll(v);
  return true;
}

// What an access draws from a metered holding under the act's own mandate: charged along the chain in the holding's unit (G4).
inline std::optional<acts::Charge> drawn(const State& s, const Act& a) {
  if (a.mandate.empty() || !is_access(a)) return std::nullopt;
  const auto aim = holdings::aim_named(a.kind);
  if (!aim || !holdings::draws(*aim)) return std::nullopt;
  const auto it = s.holdings.find(a.field("holding"));
  long long amount = 0;
  if (it == s.holdings.end() || !it->second.metered() || !whole_number(a.field("amount"), amount) || amount <= 0) return std::nullopt;
  return acts::Charge{a.mandate, it->first, amount};
}

// Whether a declaration a counts-as rule applies under is made by the constitution in force (decision 0013).
inline bool declares(const Constitution& c, const std::string& declaration) {
  return declaration == "operatives transmit to their provider" && c.holdings.operatives_transmit;
}
// The provider an act's reading reaches (decision 0013): the value of the first counts-as rule to a transmission that applies under a
// declaration the constitution makes, whose category the act, read with what the registry carries of its author, lies in; else nothing.
inline std::string reach_of(const State& s, const Act& a) {
  for (const auto& rule : s.rules.behaviour.counts_as) {
    if (rule.status != "transmission" || rule.where_declared.empty() || !declares(s.rules, rule.where_declared)) continue;
    const behaviour::Conduct* c = s.rules.behaviour.category(rule.conduct);
    if (!c) continue;
    const behaviour::Features f = behaviour::features_of(a, s.parties);
    if (!behaviour::holds(c->where, f)) continue;
    const auto v = f.scalars.find(behaviour::feature_name(rule.value));
    if (v != f.scalars.end() && !v->second.empty()) return v->second;
  }
  return {};
}

// An act of access: what it bears on, whether the holding allows it, and whether the norms of access permit it.
inline std::string access(State& s, const Act& a, const std::string& who, bool apply) {
  using holdings::Aim;
  const Aim aim = *holdings::aim_named(a.kind);
  const std::string& id = a.field("holding");
  if (id.empty()) return "an act of access names its holding";
  long long amount = 0, until = -1;
  if (a.has("amount") && !whole_number(a.field("amount"), amount)) return "an amount is a whole number";
  if (amount < 0) return "an amount is never negative";
  const auto found = s.holdings.find(id);
  holdings::Holding made;  // the holding a deposit makes
  holdings::Target t;
  if (aim == Aim::deposit && found == s.holdings.end()) {
    made.within = a.field("within");
    if (!made.within.empty()) {
      const auto c = s.holdings.find(made.within);
      if (c == s.holdings.end() || c->second.withdrawn) return "a deposit is kept within a holding the community has";
      if (c->second.metered()) return "nothing is kept within a metered holding";
      made.kind = c->second.kind, made.custodian = c->second.custodian, made.office = c->second.office, made.review = c->second.review;
      made.verdicts = c->second.verdicts, made.checks_on = c->second.checks_on;  // decision 0012
      made.pending = !c->second.review.empty();
      made.visibility = c->second.visibility;
    } else
      made.custodian = who, made.office = false;
    if (!a.field("kind").empty()) made.kind = a.field("kind");
    if (made.kind.empty()) return "a deposit names the kind of what it deposits";
    made.id = id, made.unit = a.field("unit"), made.quantity = made.unit.empty() ? 0 : amount;
    made.provenance = {a.field("digest"), a.field("source"), a.field("licence")};
    if (made.metered() ? !made.provenance.digest.empty() && !holdings::is_digest(made.provenance.digest) : !holdings::is_digest(made.provenance.digest))
      return "a deposit names the digest of what it deposits: SHA-256, 64 lower-case hexadecimal digits";
    made.depositor = who, made.deposited_by = a.author, made.since = a.turn;
    t = target_of(s, made);
    t.fresh = true;
    t.depositor.clear();
  } else {
    if (found == s.holdings.end()) return "there is no holding " + id;
    const holdings::Holding& h = found->second;
    if (h.withdrawn) return "the holding " + id + " was withdrawn";
    // An agreement's record (decision 0010): consulted only, while its retention runs, by the principal alone once returned, and by no
    // one once erased.
    if (const auto rec = s.records.find(id); rec != s.records.end()) {
      const State::Agreement& g = s.agreements.at(rec->second);
      if (aim != Aim::consult) return "an epistemic record is consulted, and grows only by the disclosures its agreement covers";
      if (const long long end = ends_at(g); end >= 0 && a.turn >= end) {
        if (g.terms.then == "erased") return "the epistemic record " + id + " was erased when its agreement ended, at turn " + std::to_string(end);
        if (a.turn >= end + g.terms.retention) return "the epistemic record " + id + " was kept until turn " + std::to_string(end + g.terms.retention) + ", when its retention ran out";
        if (g.terms.then == "returned" && who != g.terms.principal && origin_of(s, a.author) != g.terms.principal)
          return "the epistemic record " + id + " was returned to its principal when its agreement ended";
      }
    }
    t = target_of(s, h);
    if (aim == Aim::deposit) {
      if (!h.metered()) return "the holding " + id + " exists: a new version of it is a modification";
      if (amount <= 0) return "a deposit to a metered holding names its amount";
    }
    if (holdings::draws(aim)) {
      if (h.metered()) {
        const long long free = available(s, id, a.turn);
        if (amount <= 0) return "an act that draws on a metered holding names its amount";
        if (amount > free) return "the holding " + id + " has " + std::to_string(free) + " " + h.unit + " available";
      } else if (aim != Aim::withdraw && h.pending)
        return "the holding " + id + " awaits its check by another origin";
    }
    if (aim == Aim::lend) {
      if (a.field("to").empty()) return "a loan names its borrower";
      if (!whole_number(a.field("until"), until) || until < a.turn) return "a loan names its last turn, no earlier than its own";
    }
    if (aim == Aim::modify) {
      if (h.metered()) return "a metered holding changes by deposit, use and withdrawal";
      if (!holdings::is_digest(a.field("digest"))) return "a modification names the digest of the new version: SHA-256, 64 lower-case hexadecimal digits";
      if (a.field("digest") == h.provenance.digest) return "the modification leaves the holding as it was";
    }
  }
  // A counts-as rule may make the act's conduct, read from its envelope, count as a transmission to a service outside the community
  // (decision 0008): where the act declares none, the first rule whose category it lies in names it.
  std::string transmit = a.field("transmit");
  if (transmit.empty())
    for (const auto& rule : s.rules.behaviour.counts_as) {
      const behaviour::Conduct* c = s.rules.behaviour.category(rule.conduct);
      if (rule.status != "transmission" || !c || !rule.where_declared.empty()) continue;
      const behaviour::Features f = behaviour::features_of(a);
      if (!behaviour::holds(c->where, f)) continue;
      const auto v = f.scalars.find(behaviour::feature_name(rule.value));
      if (v != f.scalars.end() && !v->second.empty()) {
        transmit = v->second;
        break;
      }
    }
  const std::string reached = reach_of(s, a);  // decision 0013
  const holdings::Request q{aim, amount, a.field("purpose"), transmit, reached};
  const holdings::Decision d = holdings::decide(s.rules.holdings, t, q, situation(s, a.author, a.mandate, a.turn));
  if (!d.permitted) return d.reason;
  // A deposit that meets a petition on its route (decision 0011): the petition open, met by a deposit within this holding's container.
  Item* petition = nullptr;
  if (a.has("petition")) {
    const auto it = s.items.find(a.field("petition"));
    const auto q = it == s.items.end() ? std::nullopt : petition_route(s.rules, it->second.kind);
    if (it == s.items.end() || it->second.type != "petition" || it->second.status != "open" || !q || q->by != "deposit" || aim != Aim::deposit || a.field("within") != q->within)
      return "the deposit meets no open petition whose route is a deposit within " + a.field("within");
    petition = &it->second;
  }
  if (!apply) return {};
  if (petition) petition->deposit = id;
  if (aim == Aim::deposit && found == s.holdings.end()) s.holdings[id] = made;
  else {
    holdings::Holding& h = s.holdings[id];
    if (aim == Aim::deposit) h.quantity += amount;
    if ((aim == Aim::use || aim == Aim::withdraw) && h.metered()) h.quantity -= amount;
    if (aim == Aim::withdraw && !h.metered()) h.withdrawn = true;
    if (aim == Aim::modify) {
      h.versions.push_back(h.provenance.digest);
      h.provenance.digest = a.field("digest");
      if (!a.field("source").empty()) h.provenance.source = a.field("source");
      if (!a.field("licence").empty()) h.provenance.licence = a.field("licence");
    }
  }
  s.accesses.push_back(Access{a.turn, a.author, who, id, a.kind, a.field("purpose"), d.open ? std::string("open access") : d.norm, amount, holdings::counted(t, q), a.field("to"), until,
                              transmit, reached});
  return {};
}

// The check of a deposit awaiting review: an attestation naming the holding, by a party of another origin than its depositor's.
inline std::string check(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.holdings.find(a.field("holding"));
  if (it == s.holdings.end()) return "there is no holding " + a.field("holding");
  holdings::Holding& h = it->second;
  if (!h.pending) return "the holding " + h.id + " awaits no check";
  const std::string of = origin_of(s, h.depositor), from = origin_of(s, h.deposited_by);
  for (const std::string& p : {a.author, who})
    if (origin_of(s, p) == of || origin_of(s, p) == from) return "a deposit is checked by a party of another origin than its depositor's";
  // Review by another provider, and verdicts that check or only record (decision 0012).
  if (h.review == "another provider") {
    const std::string mine = provider_of(s, a.author);
    if (mine == provider_of(s, h.depositor) || mine == provider_of(s, h.deposited_by)) return "a deposit within " + h.within + " is checked by a party of another provider than its depositor's";
  }
  if (!h.verdicts.empty() || !h.checks_on.empty()) {
    const auto c = s.holdings.find(h.within);
    const std::vector<std::string>& verdicts = !h.verdicts.empty() ? h.verdicts : c != s.holdings.end() ? c->second.verdicts : h.verdicts;
    const std::vector<std::string>& checks = !h.checks_on.empty() ? h.checks_on : c != s.holdings.end() ? c->second.checks_on : h.checks_on;
    const std::string& verdict = a.field("verdict");
    if (std::find(verdicts.begin(), verdicts.end(), verdict) == verdicts.end()) return "an attestation of " + h.id + " gives one of its verdicts";
    if (!checks.empty() && std::find(checks.begin(), checks.end(), verdict) == checks.end()) {  // a review recorded, the deposit still pending
      if (apply) s.assessments.push_back(Assessment{a.author, who, h.id, "review", verdict});
      return {};
    }
  }
  if (apply) {
    h.pending = false, h.checked_by = a.author;
    for (auto& [pid, item] : s.items)  // a petition met by this deposit (decision 0011)
      if (item.type == "petition" && item.status == "open" && item.deposit == h.id) item.status = "met", item.closed = a.turn, item.closed_by = a.author;
  }
  return {};
}

inline std::string padded(long long turn) {
  std::string t = std::to_string(turn);
  return std::string(t.size() < 12 ? 12 - t.size() : 0, '0') + t;
}
inline std::string instant(const Act& a) { return a.when.empty() ? padded(a.turn) : a.when; }

// Whether the author may act: known, an operative only under a mandate it holds, the chain standing, the mandate covering the act's kind
// (as written, or a kind it counts as: an objection is a claim), its matter and its terms.
inline std::string authority(const State& s, const Act& a, const std::vector<std::string>& kinds = {}) {
  if (!s.parties.has(a.author)) return "the author is unknown";
  const auto& party = s.parties.at(a.author);
  if (party.kind == Kind::operative && a.mandate.empty()) return "an operative acts only under a mandate";
  if (a.mandate.empty()) return {};
  const auto it = s.mandates.find(a.mandate);
  if (it == s.mandates.end()) return "the mandate is unknown";
  const Mandate& m = it->second;
  if (m.holder != a.author) return "the mandate is held by another";
  const auto faults = mandates::faults(s.parties, s.mandates, a.mandate, s.revoked);
  if (!faults.empty()) return faults.front();
  bool covered = m.kinds.count(a.kind) > 0;
  for (const auto& k : kinds) covered = covered || m.kinds.count(k) > 0;
  if (!covered) return "the mandate does not cover this kind of act";
  if (a.has("matter") && !m.matters.count(a.field("matter"))) return "the mandate does not cover this matter";
  // A link of another community's chain stands here as its home was last reported, and its term in turns counts its home's turns, so
  // that here its term is its term in instants (decision 0009).
  bool foreign = false;
  for (const Mandate* link : mandates::chain(s.mandates, a.mandate)) {
    const auto f = s.foreign.find(link->id);
    if (f == s.foreign.end()) continue;
    foreign = true;
    if (f->second.status == "revoked") return "the mandate " + link->id + " stands revoked at its home, as last reported here";
    if (f->second.status == "suspended") return "the mandate " + link->id + " is suspended here until its home can be reached";
  }
  if (!foreign && (a.turn < m.from || a.turn > m.to)) return "the mandate is out of its term";
  if (foreign && a.when.empty() && (!m.since.empty() || !m.until.empty())) return "an act under a mandate whose term is stated in instants names its instant";
  if (!a.when.empty() && !mandates::within_instants(m, a.when)) return "the mandate is out of its term in instants";  // decision 0007
  return {};
}

// The kind of directive whose choice rules govern a request of a type (decision 0011): the declared kind that opens items of that type
// (apply, question, petition, or a community's own), else request; so that who may post work and who may apply are ruled apart.
inline std::string directive_kind(const Constitution& c, const std::string& type) {
  for (const auto& d : c.behaviour.declared)
    if (const auto f = d.fixed.find("type"); f != d.fixed.end() && f->second == type && behaviour::primitive_of(c.behaviour, d.kind) == "request") return d.kind;
  return "request";
}

inline std::string permitted(const State& s, const Act& a, const std::string& who) {
  // The principal's side of a disclosure agreement is ratified or denounced under its own rule, never the community's (decision 0010).
  if ((a.kind == "agree" || a.kind == "denounce") && a.field("for") == "principal") return {};
  // An answer to an item is made on the item's route, which says who answers it (decision 0011).
  if (a.kind == "answer" && s.items.count(a.field("id"))) return {};
  // The acts of a work item's life are ruled by its kind, which says who posts, takes, delivers, checks, reviews, accepts and withdraws
  // (decision 0012).
  if ((a.kind == "request" && a.has("work") && !a.has("type")) || ((a.kind == "commit" || a.kind == "offer") && a.has("item")) ||
      ((a.kind == "take" || a.kind == "deliver" || a.kind == "accept") && s.work_of.count(a.field("id"))) || (a.kind == "attest" && a.has("item") && !a.has("holding")) ||
      (a.kind == "assess" && s.work_items.count(a.field("object"))) || (a.kind == "cancel" && a.has("item") && !a.has("id")))
    return {};
  // A proposal is withdrawn by its author, whatever position it holds (decision 0016).
  if (a.kind == "cancel" && a.has("proposal") && !a.has("id") && !a.has("item")) return {};
  // The acts of a formation are ruled by the part formation, which says who may found, who decides and who keeps the register
  // (decision 0017).
  if ((a.kind == "request" && a.field("type") == "formation") || (a.kind == "attest" && a.has("formation")) || (a.kind == "cancel" && a.has("formation")) ||
      (a.kind == "report" && a.has("formed")))
    return {};
  // A report for the office of status by a group this group was formed within is ruled by the part passports, which says that upstream
  // also reports; the upstream group holds no position here (decision 0017).
  if (a.kind == "report" && (a.has("head of") || a.has("mandate status") || a.has("parties")) && upstream_reports(s, a.author)) return {};
  // A vacancy filled outside the ordinary rule is ruled by the part continuity (decision 0018).
  if (a.kind == "admit" && (a.has("residual") || a.has("caretaker"))) return {};
  // The attestation of an outcome is ruled by its decision, which names the office that attests (decision 0019).
  if (a.kind == "attest" && a.has("proposal") && !a.has("item") && !a.has("holding") && !a.has("formation")) return {};
  const std::string kind = a.kind == "request" && a.has("type") ? directive_kind(s.rules, a.field("type")) : a.kind;
  if (!constitutions::mentions(s.rules, kind)) return {};
  bool empowered = constitutions::permits(s.rules, "anyone", kind);
  for (const auto& [key, since] : s.positions) {
    if (key.first != a.author && key.first != who) continue;
    if (constitutions::forbids(s.rules, key.second, kind)) return "a rule forbids the holder of " + key.second + " this kind of act";
    empowered = empowered || constitutions::permits(s.rules, key.second, kind);
  }
  for (const auto& [position, b] : s.rules.boundary) {  // the positions acted in while they are vacant (decision 0018)
    if (b.if_vacant.empty() || (!s.acts_in(a.author, position) && !s.acts_in(who, position))) continue;
    if (constitutions::forbids(s.rules, position, kind)) return "a rule forbids the holder of " + position + " this kind of act";
    empowered = empowered || constitutions::permits(s.rules, position, kind);
  }
  return empowered ? std::string() : "no position held permits this kind of act";
}

inline std::pair<procedures::Rational, procedures::Rational> turnout(const State& s, const constitutions::Decision& d, const Proposal& p);
// Whether a proposal may be decided at `turn`: its decision, rule and unit are declared, it has passed, and its tempo has run.
inline std::string decidable(const State& s, const Proposal& p, long long turn) {
  const auto d = s.rules.aggregation.find(p.decision);
  if (d == s.rules.aggregation.end()) return "the proposal names a decision the constitution lacks";
  if (const long long end = lapses_after(s.rules, p); end >= 0 && turn > end) return "the proposal lapsed after turn " + std::to_string(end);  // decision 0016
  const auto unit = procedures::unit_named(d->second.count_by);
  if (!unit) return "the decision " + p.decision + " declares no unit of count";
  if (!d->second.attested_by.empty()) {  // decision 0019: the outcome is the one the office attested
    if (p.attested != "passed") return p.attested.empty() ? "the outcome of the proposal awaits its attestation by the office " + d->second.attested_by : "the proposal was attested " + p.attested;
  } else {
    const auto rule = procedures::read_rule(d->second.rule);
    if (!rule) return "the rule " + d->second.rule + " is not one the kernel knows";
    if (!procedures::decide(s.parties, p.ballots(), *unit, *rule, d->second.weights).passed) return "the proposal has not passed under the rule in force";
  }
  if (d->second.has_quorum) {  // decision 0019
    const auto [present, members] = turnout(s, d->second, p);
    if (present < d->second.quorum * members) return "the proposal has no quorum: " + present.str() + " of " + members.str() + " have voted, and " + p.decision + " asks " + d->second.quorum.str();
  }
  if (turn < p.opened + constitutions::wait(s.rules, d->second.tempo)) return "the proposal is not ripe: its tempo is " + d->second.tempo;
  return {};
}

// The articles a change names: a JSON array of strings, or one article written plainly (decision 0013).
inline std::optional<std::vector<std::string>> articles_of(const std::string& written) {
  if (written.empty()) return std::vector<std::string>{};
  if (written.front() != '[') return std::vector<std::string>{written};
  try {
    const auto j = symploke::jsonld::parse(written);
    std::vector<std::string> out;
    for (const auto& x : j.items) {
      if (!x.is_string()) return std::nullopt;
      out.push_back(x.text);
    }
    return out;
  } catch (const std::exception&) {
    return std::nullopt;
  }
}

// Applies a change of rules at a turn, in the community named (for the compacts it ratifies); returns why it cannot be applied, or
// nothing.
inline std::string change_rules(Constitution& c, const std::map<std::string, std::string>& change, long long turn = 0, const std::string& community = {}) {
  auto get = [&](const char* k) {
    const auto it = change.find(k);
    return it == change.end() ? std::string() : it->second;
  };
  // The charter's document follows every named change (decision 0016), so that it stays the charter in force as written and a later
  // patch applies to what is in force.
  using Json = symploke::jsonld::Json;
  const bool written = c.source.is_object();
  auto within = [](Json& at, const std::string& key) -> Json& {
    Json* x = at.get(key);
    if (!x || !x->is_object()) at.set(key, Json::object()), x = at.get(key);
    return *x;
  };
  auto whole = [](long long n) { return Json::num(static_cast<double>(n), std::to_string(n)); };
  bool applied = false;
  if (!get("conversion").empty()) {
    constitutions::Conversion k;
    k.from = get("from");
    k.decided_by = get("decided by");
    k.to_position = {get("to position")};
    k.at_least = get("at least").empty() ? 1 : std::stoll(get("at least"));
    c.conversions[get("conversion")] = k;
    c.conversions_declared = true;
    if (written) {
      Json j = Json::object();
      j.set("from", Json::string(k.from)), j.set("decided by", Json::string(k.decided_by));
      j.set("to position", Json::array({Json::string(k.to_position.front())})), j.set("at least", whole(k.at_least));
      within(c.source, "conversions").set(get("conversion"), std::move(j));
    }
    applied = true;
  }
  if (!get("open").empty()) {
    auto& b = c.boundary[get("open")];
    b.has_entry = true;
    b.entry = constitutions::Entry{"open", {}, {}, {}};
    if (written) within(within(c.source, "boundary"), get("open")).set("entry", Json::string("open"));
    applied = true;
  }
  if (!get("decision").empty()) {
    const auto d = c.aggregation.find(get("decision"));
    if (d == c.aggregation.end()) return "the change names a decision the constitution lacks";
    if (!get("rule").empty()) d->second.rule = get("rule");
    if (!get("count by").empty()) d->second.count_by = get("count by");
    if (!get("weights").empty()) {  // the declared weights replaced (decision 0013): {"<member>": <weight>, ...}
      try {
        const auto j = symploke::jsonld::parse(get("weights"));
        std::vector<std::string> unread;
        auto w = constitutions::detail::weights(&j, unread, "the change");
        if (!unread.empty()) return unread.front();
        d->second.weights = std::move(w);
        if (written) within(within(c.source, "aggregation"), get("decision")).set("weights", j);
      } catch (const std::exception& e) {
        return std::string("the change of weights is not JSON: ") + e.what();
      }
    }
    if (written) {
      Json& doc = within(within(c.source, "aggregation"), get("decision"));
      if (!get("rule").empty()) doc.set("rule", Json::string(get("rule")));
      if (!get("count by").empty()) doc.set("count by", Json::string(get("count by")));
    }
    applied = applied || !get("rule").empty() || !get("count by").empty() || !get("weights").empty();
  }
  if (!get("receiving").empty()) {
    c.receiving_per_round = std::stoll(get("receiving"));
    if (written) within(c.source, "receiving").set("per round", whole(c.receiving_per_round));
    applied = true;
  }
  // Compacts (decision 0013): ratified with their terms and reservations, reservations withdrawn, and the community withdrawn, each by the
  // amendment its own rule decides; a compact ratified by its name alone, as older records did, admits no reservation and is withdrawn
  // with no notice.
  if (!get("compact").empty() && !get("withdraw reservation").empty()) return "a change ratifies a compact or withdraws reservations, not both";
  if (!get("compact").empty()) {
    const std::string& id = get("compact");
    if (constitutions::ratification(c, id, turn)) return "the compact is ratified already";
    compacts::Ratification r;
    r.id = id, r.party = community.empty() ? c.name : community, r.since = turn;
    if (!get("terms").empty()) {
      try {
        r.terms = compacts::read(get("terms"));
      } catch (const std::exception& e) {
        return std::string("the compact's terms are not JSON: ") + e.what();
      }
      if (const auto f = compacts::faults(r.terms); !f.empty()) return "the compact's terms do not stand: " + f.front();
      if (r.terms.id != id) return "the terms are those of the compact " + r.terms.id + ", not of " + id;
      if (!r.terms.parties.empty() && std::find(r.terms.parties.begin(), r.terms.parties.end(), r.party) == r.terms.parties.end())
        return "the compact " + id + " names its parties, and " + r.party + " is none of them";
      r.has_terms = true, r.digest = compacts::digest(r.terms);
    }
    const auto reserved = articles_of(get("reservations"));
    if (!reserved) return "the reservations are an article, or a JSON array of articles";
    for (const auto& x : *reserved) r.reservations.push_back({x, turn, -1});
    if (const auto f = compacts::reservation_faults(r); !f.empty()) return f.front();
    c.compacts.push_back(std::move(r));
    applied = true;
  }
  if (!get("withdraw reservation").empty()) {
    const std::string& id = get("withdraw reservation");
    compacts::Ratification* r = nullptr;
    for (auto it = c.compacts.rbegin(); it != c.compacts.rend() && !r; ++it)
      if (it->id == id && it->stands(turn)) r = &*it;
    if (!r) return "the community has no standing ratification of the compact " + id;
    const auto withdrawn = articles_of(get("reservations"));
    if (!withdrawn || withdrawn->empty()) return "a withdrawal of reservations names the articles withdrawn";
    for (const auto& x : *withdrawn) {
      bool found = false;
      for (auto& q : r->reservations)
        if (q.article == x && q.held(turn)) q.until = turn, found = true;
      if (!found) return "the community holds no reservation of " + x + " to the compact " + id;
    }
    applied = true;
  }
  if (!get("withdraw compact").empty()) {
    const std::string& id = get("withdraw compact");
    compacts::Ratification* r = nullptr;
    for (auto it = c.compacts.rbegin(); it != c.compacts.rend() && !r; ++it)
      if (it->id == id && it->stands(turn)) r = &*it;
    if (!r) return "the community has no standing ratification of the compact " + id;
    if (r->withdrawn >= 0) return "the community is withdrawing from the compact " + id + " already, with effect from turn " + std::to_string(r->effective());
    if (r->has_terms && !r->terms.withdrawal) return "the compact " + id + " admits no withdrawal";
    r->withdrawn = turn;
    applied = true;
  }
  if (!get("work").empty()) {  // kinds of work added or their life amended (decision 0012): {"<kind>": {…}, …}
    try {
      const auto j = symploke::jsonld::parse(get("work"));
      if (!j.is_object() || j.members.empty()) return "the change of work names kinds in an object";
      std::vector<std::string> unread;
      for (const auto& [name, x] : j.members) c.work.kinds[name] = work::read_kind(name, x, unread);
      if (!unread.empty()) return "the change of work does not read: " + unread.front();
      c.work.declared = true;
      if (written)
        for (const auto& [name, x] : j.members) within(within(c.source, "work"), "kinds").set(name, x);
    } catch (const std::exception& e) {
      return std::string("the change of work is not JSON: ") + e.what();
    }
    applied = true;
  }
  // A position's term and a body's seats (decision 0014), each {"<name>": n}, n a whole number, 0 removing it.
  for (const std::string key : {"term", "seats"}) {
    if (get(key.c_str()).empty()) continue;
    try {
      const auto j = symploke::jsonld::parse(get(key.c_str()));
      if (!j.is_object() || j.members.empty()) return "the change of " + key + " names " + (key == "term" ? "positions" : "bodies") + " in an object";
      for (const auto& [name, x] : j.members) {
        if (!x.is_number() || !(x.number >= 0) || x.number > 1e15 || x.number != static_cast<double>(static_cast<long long>(x.number)))
          return "the change of " + key + " gives " + name + " no whole number";
        const long long n = static_cast<long long>(x.number);
        if (key == "term") {
          const auto b = c.boundary.find(name);
          if (b == c.boundary.end()) return "the change gives a term to " + name + ", which has no boundary rule";
          b->second.term = n, b->second.term_unread.clear();
        } else {
          const auto b = c.bodies.find(name);
          if (b == c.bodies.end()) return "the change gives seats to " + name + ", a body the constitution lacks";
          b->second.seats = n, b->second.seats_unread.clear();
        }
        if (written) {
          Json& doc = within(within(c.source, key == "term" ? "boundary" : "bodies"), name);
          if (n > 0) doc.set(key, whole(n));
          else doc.erase(key);
        }
      }
    } catch (const std::exception& e) {
      return "the change of " + key + " is not JSON: " + e.what();
    }
    applied = true;
  }
  if (!get("behaviour").empty()) {  // a first part behaviour, or a revision of the one in force (decision 0008)
    behaviour::Part written;
    try {
      written = behaviour::read_part(std::string_view(get("behaviour")));
    } catch (const std::exception& e) {
      return std::string("the part behaviour is not JSON: ") + e.what();
    }
    const behaviour::Part next = behaviour::in_force(written, true);
    const auto faults = c.behaviour_declared ? behaviour::revision_faults(c.behaviour, next) : behaviour::faults(next);
    if (!faults.empty()) return "the taxonomy is not admitted: " + faults.front();
    c.behaviour_written = written, c.behaviour = next, c.behaviour_declared = true;
    if (c.source.is_object()) c.source.set("behaviour", symploke::jsonld::parse(get("behaviour")));
    applied = true;
  }
  return applied ? std::string() : "the change names nothing the kernel can apply";
}

// Why a decision may not adopt a patch that asks a level, or nothing (decision 0016).
inline std::string level_fault(const Constitution& rules, const constitutions::Amended& am, const std::string& decision) {
  if (constitutions::decides_at(rules, decision) >= constitutions::level_rank(am.level)) return {};
  std::string parts;
  for (const auto& p : am.parts) parts += (parts.empty() ? "" : ", ") + p;
  return "the bill changes " + parts + ", amended at the " + am.level + " level, and " + decision + " amends at a lower one";
}

// Why an amended charter cannot take the place of the one in force at this state, or nothing (decision 0016): no held position is
// removed or left to a kind of party that may not hold it; no decision is removed under an open proposal (but the one being adopted);
// no entry, route or petition's route is removed under an open item; every holding it declares is kept by an office or a known party.
inline std::string transitional(const State& s, const Constitution& next, const std::string& adopting) {
  for (const auto& [key, since] : s.positions) {
    if (!next.positions.count(key.second)) return "the amendment removes the position " + key.second + ", which " + key.first + " holds";
    if (s.parties.has(key.first) && !constitutions::may_hold(next, key.second, s.parties.at(key.first).kind))
      return "the amendment would leave " + key.first + " holding " + key.second + ", which its kind may then not hold";
  }
  for (const auto& [id, p] : s.proposals)
    if (p.status == "open" && id != adopting && !next.aggregation.count(p.decision)) return "the amendment removes the decision " + p.decision + ", under which the proposal " + id + " is open";
  for (const auto& [id, x] : s.items) {
    if (x.status != "open") continue;
    if (x.type == "application") {
      const auto b = next.boundary.find(x.position);
      if (!next.positions.count(x.position) || b == next.boundary.end() || !b->second.has_entry) return "the amendment removes the entry to " + x.position + ", for which the application " + id + " is open";
    } else if (x.type == "petition") {
      if (!petition_route(next, x.kind)) return "the amendment removes the route for petitions of kind " + x.kind + ", on which " + id + " is open";
    } else if (x.type == "formation") {  // decision 0017
      if (!next.formation.kinds.count(x.kind)) return "the amendment removes the formation of groups of kind " + x.kind + ", for which the petition " + id + " is open";
    } else if (const constitutions::Route r = route_of(next, x.type); !r.declared || r.empty || r.body.empty())
      return "the amendment removes the route for items of type " + x.type + ", on which " + id + " is open";
  }
  for (const auto& [id, h] : next.holdings.holdings)
    if (!h.office && !s.parties.has(h.custodian)) return "the holding " + id + " would be kept by " + h.custodian + ", a party the group does not know";
  return {};
}

// What an amended charter must still satisfy: what the group was formed under (Definition 80).
inline std::string formed_under(const State& s, const Constitution& next) {
  if (!next.source.is_object()) return {};
  for (const auto& q : s.origin.requirements)
    if (const std::string why = thesmos::formation::why(q, next.source); !why.empty()) return "the amendment would breach what the group was formed under: " + why;
  return {};
}

// Why a bill's patch cannot amend the charter in force under a decision, or nothing; the amended charter with it (decision 0016).
inline std::string bill_fault(const State& s, const std::string& patch, const std::string& decision, const std::string& adopting, constitutions::Amended& am) {
  am = constitutions::amended(s.rules, patch);
  if (!am.ok) return am.why;
  if (const std::string why = level_fault(s.rules, am, decision); !why.empty()) return why;
  if (const auto faults = constitutions::admission(am.next); !faults.empty())
    return "the amendment would leave the constitution inadmissible (condition " + std::to_string(faults.front().condition) + ": " + faults.front().reason + ")";
  if (const std::string why = constitutions::beyond_seats(s.positions, am.next, {}, true); !why.empty()) return why;
  if (const std::string why = formed_under(s, am.next); !why.empty()) return why;  // decision 0017
  return transitional(s, am.next, adopting);
}

// Why the named changes of a proposal cannot amend the charter in force under a decision, or nothing; the amended charter and what
// it changes with it. A charter that declares the levels of its parts holds its named changes to them as it holds a patch (decision
// 0016): the document that follows the changes is compared with the one in force, and a compact ratified, reserved or withdrawn counts
// as the part "compacts". A charter that declares none is amended by its named changes as before, at whatever level its proposal
// names, so that every sealed record replays.
inline std::string named_fault(const State& s, const std::map<std::string, std::string>& change, const std::string& decision, long long turn, Constitution& next,
                               constitutions::Change& what) {
  next = s.rules;
  what = {};
  if (const std::string why = change_rules(next, change, turn, s.community); !why.empty()) return why;
  if (s.rules.source.is_object()) {
    what = constitutions::changed(s.rules, next.source);
    const bool compact = change.count("compact") || change.count("withdraw reservation") || change.count("withdraw compact");
    const bool held = s.rules.amendment.parts_declared;
    if (held && !what.why.empty()) return what.why;
    int rank = what.level.empty() ? -1 : constitutions::level_rank(what.level);
    if (compact) {
      const auto& e = s.rules.amendment.entrenched;
      if (held && std::find(e.begin(), e.end(), "compacts") != e.end()) return "the amendment changes compacts, which the charter entrenches";
      what.parts.push_back("compacts");
      const int r = constitutions::level_rank(constitutions::level_of_part(s.rules, "compacts"));
      rank = std::max(rank, r < 0 ? 2 : r);
    }
    if (rank >= 0) what.level = constitutions::levels()[static_cast<std::size_t>(rank)];
    if (held && constitutions::decides_at(s.rules, decision) < rank) {
      std::string parts;
      for (const auto& p : what.parts) parts += (parts.empty() ? "" : ", ") + p;
      return "the amendment changes " + parts + ", amended at the " + what.level + " level, and " + decision + " amends at a lower one";
    }
    what.why.clear();
  }
  if (const auto faults = constitutions::admission(next); !faults.empty())
    return "the amendment would leave the constitution inadmissible (condition " + std::to_string(faults.front().condition) + ": " + faults.front().reason + ")";
  if (const std::string why = constitutions::beyond_seats(s.positions, next, {}, true); !why.empty()) return why;  // decision 0014
  return formed_under(s, next);  // decision 0017
}

// An act that cites an epistemic record uses it (decision 0010): for a purpose the record's agreement admits and never forbids, and only
// after a consult of it for that purpose by the act's author or the party that answers for it (Proposition 25).
inline std::string cited(const State& s, const Act& a, const std::string& who) {
  const std::string& id = a.field("epistemic record");
  const auto rec = s.records.find(id);
  if (rec == s.records.end()) return "the act cites " + id + ", which is no epistemic record of the community";
  const disclosure::Terms& t = s.agreements.at(rec->second).terms;
  const std::string& purpose = a.field("purpose");
  if (purpose.empty() || !t.admits.count(purpose) || t.never.count(purpose))
    return "the agreement " + t.id + " does not admit the use of its record " + (purpose.empty() ? std::string("for no stated purpose") : "for " + purpose);
  for (const Access& x : s.accesses)
    if (x.holding == id && x.aim == "consult" && x.purpose == purpose && (x.author == a.author || x.bearer == who)) return {};
  return "a use of the epistemic record " + id + " for " + purpose + " follows a consult of it for that purpose";
}

// A disclosure agreement ratified for one side (decision 0010): the terms stand and fit the community, a second ratification carries the
// terms of the first, and each side ratifies once, the principal by an act it answers for and the community by an office its choice
// rules empower to agree. When both sides have ratified, the agreement is in force and its record is held with its norms of access.
inline std::string agreement(State& s, const Act& a, const std::string& who, bool apply) {
  const Constitution& rules = s.rules;
  const std::string& side = a.field("for");
  if (side != "principal" && side != "community") return "a side ratifies an agreement for the principal or for the community";
  const disclosure::Terms t = disclosure::read(a.field("terms"));
  if (const auto f = disclosure::faults(t); !f.empty()) return "the agreement's terms do not stand: " + f.front();
  if (t.id != a.field("agreement")) return "the act names the agreement its terms declare, " + t.id;
  if (!s.parties.has(t.principal) || !kernel::answerable(s.parties.at(t.principal).kind)) return "the agreement's principal is a party known here that answers for itself";
  for (const auto& x : t.agents)
    if (!s.parties.has(x) || s.parties.at(x).kind != Kind::operative || origin_of(s, x) != t.principal) return "the agreement covers " + x + ", which is no operative its principal controls";
  if (!rules.positions.count(t.custodian) && !s.parties.has(t.custodian)) return "the agreement's record is kept by " + t.custodian + ", neither an office of the community nor a party it knows";
  if (!t.body.empty() && !rules.bodies.count(t.body)) return "the agreement lets the body " + t.body + " consult its record, and the community declares no such body";
  const std::string digest = disclosure::digest(a.field("terms"));
  const auto it = s.agreements.find(t.id);
  if (it == s.agreements.end()) {
    if (s.holdings.count(t.holding) || s.records.count(t.holding)) return "the agreement's record would be kept as " + t.holding + ", which the community holds already";
  } else {
    const State::Agreement& g = it->second;
    if (g.digest != digest) return "the agreement " + t.id + " stands on other terms: a side ratifies the terms the other ratified";
    if (const long long end = ends_at(g); end >= 0 && a.turn >= end) return "the agreement " + t.id + " has ended";
    if ((side == "principal" ? g.principal : g.community) >= 0) return "the " + side + " has ratified the agreement " + t.id + " already";
  }
  if (side == "principal" && who != t.principal) return "the principal ratifies an agreement for itself, by an act it answers for";
  if (side == "community" && !constitutions::mentions(rules, "agree")) return "an agreement is ratified for the community by an office the choice rules empower to agree";
  if (!apply) return {};
  State::Agreement& g = s.agreements[t.id];
  if (g.digest.empty()) g.terms = t, g.digest = digest, g.opened = a.turn;
  (side == "principal" ? g.principal : g.community) = a.turn;
  if (in_force_since(g) == a.turn) {  // in force from now: the record, held with the norms of access the terms declare
    holdings::Holding h;
    h.id = t.holding, h.kind = "epistemic record", h.custodian = t.custodian, h.office = rules.positions.count(t.custodian) > 0, h.since = a.turn;
    std::vector<std::string> positions;
    if (!t.body.empty())
      for (const auto& p : rules.bodies.at(t.body).of) positions.push_back(p);
    h.visibility = holdings::Visibility{holdings::Visibility::Level::offices, std::set<std::string>(positions.begin(), positions.end())};
    if (h.office) h.visibility.offices.insert(t.custodian);
    if (h.visibility.offices.empty()) h.visibility = holdings::Visibility::members();
    s.holdings[h.id] = h;
    s.records[h.id] = t.id;
    for (auto& n : disclosure::norms(t, positions)) s.rules.holdings.norms.push_back(std::move(n));
  }
  return {};
}

// A disclosure agreement denounced for one side, as its terms allow, while it stands in force: effective after its notice.
inline std::string denunciation(State& s, const Act& a, const std::string& who, bool apply) {
  const std::string& side = a.field("for");
  if (side != "principal" && side != "community") return "a side denounces an agreement for the principal or for the community";
  const auto it = s.agreements.find(a.field("agreement"));
  if (it == s.agreements.end()) return "there is no agreement " + a.field("agreement");
  State::Agreement& g = it->second;
  if (!in_force(g, a.turn)) return "the agreement " + g.terms.id + " is not in force";
  if (g.denounced >= 0) return "the agreement " + g.terms.id + " was denounced already";
  if (g.terms.by != "either" && g.terms.by != side) return "the agreement " + g.terms.id + " is denounced by the " + g.terms.by + " alone";
  if (side == "principal" && who != g.terms.principal) return "the principal denounces an agreement for itself, by an act it answers for";
  if (side == "community" && !constitutions::mentions(s.rules, "denounce")) {
    bool empowered = false;
    for (const auto& [key, since] : s.positions)
      if ((key.first == a.author || key.first == who) && constitutions::permits(s.rules, key.second, "agree")) empowered = true;
    if (!empowered) return "an agreement is denounced for the community by an office the choice rules empower to agree or to denounce";
  }
  if (apply) g.denounced = a.turn, g.denounced_by = side;
  return {};
}

// Whether an applicant meets an entry's conditions on application, and the first that fails (decision 0011).
inline std::string unmet_condition(const State& s, const constitutions::Entry& e, const std::string& position, const std::string& applicant) {
  for (const auto& k : e.conditions) {
    if (k.what == "holders fewer than") {
      long long n = 0;
      for (const auto& [key, since] : s.positions) n += key.second == position;
      if (n >= k.n) return "holders fewer than " + std::to_string(k.n) + ": the position has " + std::to_string(n);
    } else if (k.what == "passport from") {
      bool found = false;
      for (const auto& [id, f] : s.foreign)
        if (f.home == k.value && s.mandates.count(id) && s.mandates.at(id).holder == applicant) found = true;
      if (!found) return "passport from " + k.value + ": the applicant presented none";
    } else if (k.what == "work open of kind") {  // decision 0012
      const long long turn = s.acts.empty() ? 0 : s.acts.back().turn;
      bool open = false;
      for (const auto& [id, i] : s.work_items) open = open || (i.kind == k.value && work_state(s, i, turn) == "open");
      if (!open) return "work open of kind " + k.value + ": none is open";
    } else if (k.what == "work open for the applicant's provider") {
      const long long turn = s.acts.empty() ? 0 : s.acts.back().turn;
      bool open = false;
      for (const auto& [id, i] : s.work_items) {
        const work::Kind* kk = kind_of_work(s, i);
        if (!kk || !kk->other_provider || work_state(s, i, turn) != "open") continue;
        const auto r = s.work_items.find(i.of);
        const work::Delivery* d = r == s.work_items.end() ? nullptr : last_delivery(r->second);
        open = open || (d && provider_of(s, applicant) != d->provider);
      }
      if (!open) return "work open for the applicant's provider: none is open for it";
    }
  }
  return {};
}

// An application (decision 0011): the position's boundary rule decides it at once when its entry is open, by rule, sponsored or after a
// conversion, the act admitted either way and the application closed admitted or declined with the condition that failed; otherwise it
// stays open for the body that decides, the office that assigns, or a draw.
inline std::string application(State& s, const Act& a, const std::string& who, bool apply, Item& item) {
  const Constitution& rules = s.rules;
  const std::string& position = a.field("position");
  const auto b = rules.boundary.find(position);
  if (!rules.positions.count(position) || b == rules.boundary.end() || !b->second.has_entry) return "the position " + position + " is not entered under the boundary rules";
  if (!constitutions::may_hold(rules, position, s.parties.at(a.author).kind)) return "this kind of party may not hold the position " + position;
  if (s.owns(a.author, position)) return "the applicant holds the position already";
  for (const auto& [id, x] : s.items)
    if (x.type == "application" && x.status == "open" && x.author == a.author && x.position == position) return "the applicant has an open application for the position, " + id;
  item.position = position;
  const auto& e = b->second.entry;
  std::string decided, failed;
  if (e.mode == "open") decided = "the rule: open";
  else if (e.mode == "application") {
    failed = unmet_condition(s, e, position, a.author);
    decided = "the rule: on application";
  } else if (e.mode == "sponsored") {
    const std::string& sponsor = a.field("sponsor");
    bool holds = false;
    for (const auto& p : e.among) holds = holds || s.holds(sponsor, p);
    if (!holds || (sponsor != who && sponsor != kernel::origin(s.parties, a.author))) failed = "a holder of a sponsoring position answers for the applicant";
    decided = "the rule: sponsored";
  } else if (e.mode == "after") {
    const auto k = rules.conversions.find(e.after);
    long long discharged = 0;
    for (const auto& [id, c] : s.commitments) discharged += c.debtor == a.author && c.status == Status::discharged;
    if (k == rules.conversions.end() || std::find(k->second.to_position.begin(), k->second.to_position.end(), position) == k->second.to_position.end())
      failed = "the conversion " + e.after + " gives no such position";
    else if (discharged < k->second.at_least)
      failed = "the conversion " + e.after + " asks " + std::to_string(k->second.at_least) + " commitments discharged, and the applicant has " + std::to_string(discharged);
    decided = "the rule: after the conversion " + e.after;
  } else if (e.mode == "lot") {
    bool eligible = e.among.empty();
    for (const auto& p : e.among) eligible = eligible || s.holds(a.author, p) || s.holds(who, p);
    if (!eligible) {
      failed = "the lot is drawn among holders of a position the applicant does not hold";
      decided = "the rule: by lot";
    }
  } else if (e.mode != "decided" && e.mode != "assigned")
    return "entry to " + position + " is " + e.mode + ", which takes no application";
  if (!decided.empty() && failed.empty()) failed = constitutions::beyond_seats(s.positions, rules, {{a.author, position}});  // decision 0014
  if (!apply) return {};
  if (!decided.empty()) {
    item.status = failed.empty() ? "admitted" : "declined", item.closed = a.turn, item.closed_by = decided, item.finding = failed;
    if (failed.empty()) s.positions[{a.author, position}] = a.turn;
  }
  return {};
}

// ---- Decisions attested by an office (decision 0019) --------------------------------------------------------------------------------

// The units of count among a body's members, and among those of them who voted, cast a ballot or abstained on a proposal: what a
// quorum compares. A member that has not voted is counted for the party that answers for it under control.
inline std::pair<procedures::Rational, procedures::Rational> turnout(const State& s, const constitutions::Decision& d, const Proposal& p) {
  const auto unit = procedures::unit_named(d.count_by);
  if (!unit) return {procedures::Rational(0), procedures::Rational(0)};
  std::vector<procedures::Ballot> members, present;
  for (const auto& [id, party] : s.parties.all()) {
    if (!s.member(id, d.body)) continue;
    const auto b = p.bearers.find(id);
    const procedures::Ballot ballot{id, b == p.bearers.end() ? origin_of(s, id) : b->second, true};
    members.push_back(ballot);
    if (p.votes.count(id) || p.cast.count(id) || p.abstained.count(id)) present.push_back(ballot);
  }
  return {procedures::count(s.parties, present, *unit, d.weights).total, procedures::count(s.parties, members, *unit, d.weights).total};
}

// The outcome of a proposal attested by the office its decision names (an attestation that names the proposal): passed or failed,
// with the tally. The office's holder is no party to the proposal; the fold counts nothing of the ballots, which a teller reads from
// the record, and whoever doubts the attestation claims against it.
inline std::string attest_outcome(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.proposals.find(a.field("proposal"));
  if (it == s.proposals.end() || it->second.status != "open") return "there is no open proposal";
  Proposal& p = it->second;
  const auto d = s.rules.aggregation.find(p.decision);
  if (d == s.rules.aggregation.end() || d->second.attested_by.empty()) return "the decision " + p.decision + " is counted by its rule, and no office attests its outcome";
  if (!s.holds(a.author, d->second.attested_by) && !s.holds(who, d->second.attested_by)) return "the outcome of " + p.decision + " is attested by the office " + d->second.attested_by;
  for (const std::string& x : {a.author, who})
    if (x == p.author || origin_of(s, x) == origin_of(s, p.author)) return "a party to the proposal may not attest its outcome";
  const std::string& outcome = a.field("outcome");
  if (outcome != "passed" && outcome != "failed") return "an outcome is attested passed or failed";
  if (a.field("tally").empty()) return "an attestation of an outcome states its tally";
  if (const long long end = lapses_after(s.rules, p); end >= 0 && a.turn > end) return "the proposal lapsed after turn " + std::to_string(end);
  if (apply) {
    p.attested = outcome, p.attested_by = a.author, p.tally = a.field("tally"), p.method = a.has("method") ? a.field("method") : d->second.method;
    if (outcome == "failed") p.status = "failed";
  }
  return {};
}

// ---- Continuity (decision 0018) -----------------------------------------------------------------------------------------------------

// Whether a body has a member now: one of its positions is held, or acted in.
inline bool body_has_member(const State& s, const std::string& body) {
  const auto b = s.rules.bodies.find(body);
  if (b == s.rules.bodies.end()) return false;
  for (const auto& p : b->second.of)
    if (s.filled(p)) return true;
  return false;
}
// Whether a position's ordinary rule of entry can operate now: it is entered openly or on application; or the holders who sponsor,
// draw, decide or assign are there.
inline bool enterable(const State& s, const std::string& position) {
  const auto b = s.rules.boundary.find(position);
  if (b == s.rules.boundary.end() || !b->second.has_entry) return false;
  const auto& e = b->second.entry;
  auto decided = [&](const std::string& decision) {
    const auto d = s.rules.aggregation.find(decision);
    return d != s.rules.aggregation.end() && body_has_member(s, d->second.body);
  };
  if (e.mode == "open" || e.mode == "application") return true;
  if (e.mode == "sponsored") return std::any_of(e.among.begin(), e.among.end(), [&](const std::string& p) { return s.filled(p); });
  if (e.mode == "lot") return !s.positions.empty();
  if (e.mode == "decided") return decided(e.decided_by);
  if (e.mode == "assigned") return s.filled(e.office);
  if (e.mode == "after") {
    const auto k = s.rules.conversions.find(e.after);
    return k != s.rules.conversions.end() && decided(k->second.decided_by);
  }
  return false;
}
// How a vacant office may be restored, in words: by its ordinary rule, by the residual decision, by a caretaker, or by no one here.
inline std::string remedy(const State& s, const std::string& position) {
  if (enterable(s, position)) return "it can be entered by its ordinary rule";
  const auto d = s.rules.aggregation.find(s.rules.continuity.residual);
  if (d != s.rules.aggregation.end() && body_has_member(s, d->second.body)) return "the residual decision " + d->first + " fills it";
  if (s.origin.formed) return "the group it was formed within, " + s.origin.within + ", appoints a caretaker";
  return "no one here can fill it: the group is stalled until its charter is amended or its record is taken elsewhere";
}
// A vacancy filled outside the ordinary rule (an admission that says "residual" or "caretaker"): the position is vacant, no one acts
// for it and its ordinary rule of entry cannot operate. The residual decision fills it; where that decision's body has no member
// either, the group this group was formed within appoints a caretaker, whose holding ends when the position is held by another.
inline std::string fill_vacancy(State& s, const Act& a, const std::string& who, bool apply) {
  const Constitution& rules = s.rules;
  const std::string &position = a.field("position"), &whom = a.field("whom");
  if (!rules.positions.count(position)) return "the position is one the charter lacks";
  if (!s.parties.has(whom) || !constitutions::may_hold(rules, position, s.parties.at(whom).kind)) return "the party named may not hold the position";
  if (!s.vacant(position)) return "the position " + position + " is held";
  if (s.filled(position)) return "the position " + position + " has an acting holder";
  if (enterable(s, position)) return "the position " + position + " can be entered by its ordinary rule";
  if (const std::string why = constitutions::beyond_seats(s.positions, rules, {{whom, position}}); !why.empty()) return why;
  const auto d = rules.aggregation.find(rules.continuity.residual);
  const bool residual = d != rules.aggregation.end() && body_has_member(s, d->second.body);
  if (a.has("caretaker")) {
    if (!s.origin.formed) return "a caretaker is appointed by the group a group was formed within, and this group was formed within none";
    if (a.author != s.origin.within) return "a caretaker is appointed by " + s.origin.within;
    if (residual) return "the residual decision can fill the position: no caretaker is appointed";
    if (a.field("appointment").empty()) return "a caretaker's admission names the upstream act that appointed it";
    if (apply) s.positions[{whom, position}] = a.turn, s.caretakers.insert({whom, position});
    return {};
  }
  if (d == rules.aggregation.end()) return "the charter declares no residual decision";
  if (!s.member(a.author, d->second.body) && !s.member(who, d->second.body)) return "the residual decision is taken by the body " + d->second.body;
  if (d->second.rule != "any one") {
    const auto p = s.proposals.find(a.field("proposal"));
    if (p == s.proposals.end() || p->second.status != "open" || p->second.decision != d->first) return "this vacancy is filled by " + d->first + ": it needs a proposal";
    const auto& ch = p->second.change;
    if (!ch.count("fill") || ch.at("fill") != position || !ch.count("whom") || ch.at("whom") != whom) return "the proposal fills another vacancy";
    if (const std::string why = decidable(s, p->second, a.turn); !why.empty()) return why;
    if (apply) s.proposals[p->first].status = "adopted";
  }
  if (apply) s.positions[{whom, position}] = a.turn;
  return {};
}

// A matter that waits for a power no party now has (Definition 86 of the theory note): what waits, for what, and how it may be restored.
struct Stall {
  std::string matter;  // office, body, item, proposal, work
  std::string id;
  std::string waits, remedy;
};

// ---- The formation of groups within (decision 0017) ---------------------------------------------------------------------------------

// An operative petitions and consents under a mandate that covers the kind found: its principal has said it may found groups.
inline bool covers_found(const State& s, const Act& a) {
  if (!s.parties.has(a.author) || s.parties.at(a.author).kind != Kind::operative) return true;
  const auto m = s.mandates.find(a.mandate);
  return m != s.mandates.end() && m->second.kinds.count("found") > 0;
}
// Whether an act comes from a petition's side: its author, or the party that answers for it.
inline bool petitioner(const Item& item, const Act& a, const std::string& who) { return a.author == item.author || a.author == item.bearer || who == item.bearer; }
inline std::string joined(const std::vector<std::string>& findings) {
  std::string out;
  for (const auto& f : findings) out += (out.empty() ? "" : "; ") + f;
  return out;
}
// Enters an admitted petition in the register of groups formed within. The act now admitted is the one its certificate names.
inline void register_formed(State& s, Item& item, const State::Petition& p, const thesmos::formation::Rule& r, const Act& a, const std::string& by) {
  State::Formed f;
  f.name = p.name, f.kind = p.kind, f.item = item.id, f.digest = p.digest, f.holders = p.holders, f.turn = a.turn, f.term = r.term, f.place = s.acts.size(), f.by = by;
  if (r.binding != "formation")
    for (const auto& q : r.asks) f.requirements.push_back({q.text, r.binding});
  for (const auto& q : s.origin.descending) f.requirements.push_back({q.text, "descendants"});
  s.formed[p.name] = std::move(f);
  item.status = "admitted", item.closed = a.turn, item.closed_by = by == "rule" || by == "silence" ? "the " + by : a.author, item.finding.clear();
}
// A petition decided by rule is decided by the record (Proposition 47): declined at once with its findings where its examination
// fails, admitted when it passes and every founder has consented, and open while consents are awaited.
inline void by_rule(State& s, Item& item, const State::Petition& p, const thesmos::formation::Rule& r, const Act& a) {
  const Examination ex = examine(s, item, p);
  if (!ex.passes()) item.status = "declined", item.closed = a.turn, item.closed_by = "the rule", item.finding = joined(ex.findings);
  else if (ex.awaiting.empty()) register_formed(s, item, p, r, a, "rule");
}
// The draft a petition or a revision carries: the charter in the field "charter", a JSON object, and the first holders the act names
// (a revision that names none keeps those it had), each known here, one of them the petitioner's own side.
inline std::string draft_of(const State& s, const Act& a, const std::string& who, State::Petition& p) {
  if (!a.has("charter")) return "a petition carries the draft charter of the group";
  try {
    const auto doc = symploke::jsonld::parse(a.field("charter"));
    if (!doc.is_object()) return "the draft charter is no JSON object";
    p.charter = a.field("charter"), p.digest = archeion::fixity::sha256_hex(symploke::jsonld::canonical(doc));
  } catch (const std::exception& e) {
    return std::string("the draft charter is not JSON: ") + e.what();
  }
  if (!a.holders.empty()) p.holders = a.holders;
  if (p.holders.empty()) return "a petition names the first holders of the group";
  bool own = false;
  for (const auto& [party, position] : p.holders) {
    if (!s.parties.has(party)) return "the first holder " + party + " is not known to this group";
    own = own || speaks_for(s, a.author, who, party);
  }
  if (!own) return "the petitioner, or the party it acts for, is among the first holders";
  if (!covers_found(s, a)) return "an operative petitions to form a group under a mandate that covers the kind found";
  return {};
}

// A petition to form a group (a request of type "formation"); or, naming a petition already made, its revision ("revises"), the request
// that its refusal be reviewed ("reviews"), or the rule of silence pressed ("silence").
inline std::string open_formation(State& s, const Act& a, const std::string& who, bool apply) {
  const auto& f = s.rules.formation;
  if (!f.declared || f.kinds.empty()) return "this group forms no groups within it: its charter declares no formation";
  const long long term = formation_term(s.rules);
  for (const char* again : {"revises", "reviews", "silence"}) {
    if (!a.has(again)) continue;
    const auto it = s.items.find(a.field(again));
    if (it == s.items.end() || it->second.type != "formation") return "the request names no petition to form a group";
    Item& item = it->second;
    if (!petitioner(item, a, who)) return "a petition is revised, sent to review or pressed by its petitioner";
    State::Petition& p = s.petitions.at(item.id);
    const auto rule = f.kinds.find(p.kind);
    if (rule == f.kinds.end()) return "this group forms no groups of kind " + p.kind;
    const std::string what = again;
    if (what == "revises") {
      if (item.status != "open" && item.status != "returned") return "the petition " + item.id + " is " + item.status + ": it is not revised";
      if ((a.has("kind") && a.field("kind") != p.kind) || (a.has("name") && a.field("name") != p.name)) return "a revision keeps the petition's kind and name";
      State::Petition next = p;
      if (const std::string why = draft_of(s, a, who, next); !why.empty()) return why;
      if (apply) {
        next.consents.clear(), next.revisions++;
        p = std::move(next);
        item.status = "open", item.finding.clear(), item.due = term < 0 ? -1 : a.turn + term;
        if (rule->second.by == "rule") by_rule(s, item, p, rule->second, a);
      }
      return {};
    }
    if (what == "reviews") {
      if (item.status != "declined") return "a review is asked of a petition declined, and " + item.id + " is " + item.status;
      if (f.review.empty()) return "no body reviews petitions here";
      if (apply) item.status = "review", item.closed = -1, item.closed_by.clear(), item.due = term < 0 ? -1 : a.turn + term;
      return {};
    }
    if (f.silence != "admitted") return "silence admits no petition here";
    if (item.status != "open") return "the petition " + item.id + " is " + item.status;
    if (item.due < 0 || a.turn <= item.due) return "the petition's term has not passed";
    const Examination ex = examine(s, item, p);
    if (!ex.passes()) return "the petition does not pass its examination: " + ex.findings.front();
    if (!ex.awaiting.empty()) return "the consent of " + ex.awaiting.front() + " is awaited";
    if (apply) register_formed(s, item, p, rule->second, a, "silence");
    return {};
  }
  const std::string &id = a.field("id"), &kind = a.field("kind"), &name = a.field("name");
  if (id.empty() || s.items.count(id) || s.claims.count(id)) return "an item names an identifier of its own";
  const auto rule = f.kinds.find(kind);
  if (rule == f.kinds.end()) return "this group forms no groups of kind " + (kind.empty() ? std::string("unnamed") : kind);
  if (!behaviour::nameable(name)) return "a group's name begins with a letter and holds letters, digits, single spaces and hyphens";
  if (name == s.community) return "the name " + name + " is this group's own";
  if (const auto g = s.formed.find(name); g != s.formed.end() && g->second.status != "ended") return "the name " + name + " is taken by a group formed here";
  for (const auto& [other, q] : s.petitions) {
    const std::string& st = s.items.at(other).status;
    if (q.name == name && (st == "open" || st == "returned" || st == "review")) return "the name " + name + " is asked for by the petition " + other;
  }
  State::Petition p;
  p.kind = kind, p.name = name;
  if (const std::string why = draft_of(s, a, who, p); !why.empty()) return why;
  Item item;
  item.id = id, item.type = "formation", item.author = a.author, item.bearer = who, item.opened = a.turn, item.place = s.acts.size();
  item.kind = kind, item.about = name, item.due = term < 0 ? -1 : a.turn + term;
  if (apply) {
    if (rule->second.by == "rule") by_rule(s, item, p, rule->second, a);
    s.petitions[id] = std::move(p);
    s.items[id] = std::move(item);
  }
  return {};
}

// A founder's consent to a petition (an attestation that names it in "formation"), given or withdrawn, by the founder or the party
// that answers for it. Under formation by rule the last consent decides the petition.
inline std::string consent_formation(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.items.find(a.field("formation"));
  if (it == s.items.end() || it->second.type != "formation") return "the consent names no petition to form a group";
  Item& item = it->second;
  if (item.status != "open" && item.status != "returned") return "the petition " + item.id + " is " + item.status + ": it takes no consent";
  State::Petition& p = s.petitions.at(item.id);
  const std::string value = a.has("consent") ? a.field("consent") : std::string("given");
  if (value != "given" && value != "withdrawn") return "a consent is given or withdrawn";
  std::vector<std::string> mine;
  for (const auto& party : founders(p))
    if (speaks_for(s, a.author, who, party)) mine.push_back(party);
  if (mine.empty()) return "a consent is given by a first holder of the group, or by the party that answers for one";
  if (!covers_found(s, a)) return "an operative consents to found a group under a mandate that covers the kind found";
  if (!apply) return {};
  for (const auto& party : mine) {
    if (value == "given") p.consents.insert(party);
    else p.consents.erase(party);
  }
  const auto rule = s.rules.formation.kinds.find(p.kind);
  if (rule != s.rules.formation.kinds.end() && rule->second.by == "rule" && item.status == "open") by_rule(s, item, p, rule->second, a);
  return {};
}

// A petition withdrawn by its petitioner (a cancellation that names it in "formation").
inline std::string withdraw_formation(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.items.find(a.field("formation"));
  if (it == s.items.end() || it->second.type != "formation") return "the cancellation names no petition to form a group";
  Item& item = it->second;
  if (!petitioner(item, a, who)) return "a petition is withdrawn by its petitioner";
  if (item.status != "open" && item.status != "returned" && item.status != "review") return "the petition " + item.id + " is " + item.status;
  if (apply) item.status = "withdrawn", item.closed = a.turn, item.closed_by = a.author;
  return {};
}

// The decision of a petition by an office or a body (Definition 79): admitted only when its examination passes and every founder has
// consented, returned with what is to be mended, or declined with a stated reason; under review, admitted or upheld. Past its term,
// where the part formation sends silence to review, the review body decides in the office's place.
//
// No party to a petition judges it alone. A decision by an office, by any one member of a body or on review is one party's judgment,
// and no party to the petition gives it. A decision taken by a body's count is the body's: its founders vote in it as the members
// they are, as the authors of a bill vote on their bill, and the entry of a count that has passed adds no judgment of the one who
// enters it, so that any member of the body or the registrar enters it, a founder among them.
inline std::string answer_formation(State& s, const Act& a, const std::string& who, bool apply, Item& item) {
  const auto& f = s.rules.formation;
  const State::Petition& p = s.petitions.at(item.id);
  const std::string& outcome = a.field("outcome");
  const auto rule = f.kinds.find(p.kind);
  bool counted = false;  // the entry of a body's count
  if (rule != f.kinds.end() && rule->second.by == "decision" && outcome == "admitted" && a.has("proposal") && (item.status == "open" || item.status == "returned"))
    if (const auto d = s.rules.aggregation.find(rule->second.decision); d != s.rules.aggregation.end()) counted = d->second.rule != "any one";
  if (!counted)
    for (const std::string& x : {a.author, who}) {
      bool party = x == item.author || x == item.bearer;
      for (const auto& founder : founders(p))
        party = party || x == founder || (s.parties.has(x) && s.parties.has(founder) && kernel::origin(s.parties, x) == kernel::origin(s.parties, founder));
      if (party) return "a party to the petition may not decide it";
    }
  if (rule == f.kinds.end()) return "this group forms no groups of kind " + p.kind;
  const thesmos::formation::Rule& r = rule->second;
  auto close = [&](const std::string& status) {
    if (!apply) return;
    item.status = status, item.closed = a.turn, item.closed_by = a.author, item.finding = a.field("finding");
  };
  const bool reviewer = !f.review.empty() && (s.member(a.author, f.review) || s.member(who, f.review));
  std::string by;
  if (item.status == "review") {
    if (!reviewer) return "a petition under review is answered by the body " + f.review;
    if (outcome == "upheld") {
      close("upheld");
      return {};
    }
    if (outcome != "admitted") return "a review upholds the refusal or admits the petition";
    by = "review";
  } else {
    if (item.status != "open" && item.status != "returned") return "the petition " + item.id + " is closed: " + item.status;
    const bool silent = !counted && f.silence == "review" && item.due >= 0 && a.turn > item.due && reviewer;
    by = silent ? "review" : r.by;
    if (!silent) {
      if (r.by == "rule") return "a petition decided by rule is decided by the record, and no one answers it";
      const std::string office = r.by == "office" ? (r.office.empty() ? f.registrar : r.office) : f.registrar;
      const bool holds_office = !office.empty() && (s.holds(a.author, office) || s.holds(who, office));
      if (r.by == "office") {
        if (!holds_office) return "the petition is decided by the office " + office;
      } else {
        const auto d = s.rules.aggregation.find(r.decision);
        if (d == s.rules.aggregation.end()) return "the decision " + r.decision + " is lacking";
        const bool member = s.member(a.author, d->second.body) || s.member(who, d->second.body);
        if (d->second.rule == "any one") {
          if (!member) return "the petition is decided by " + r.decision + ", taken by the body " + d->second.body;
        } else if (outcome == "admitted") {
          if (!member && !holds_office) return "the admission is entered by a member of the body " + d->second.body + " or by the office " + office;
          const auto pr = s.proposals.find(a.field("proposal"));
          if (pr == s.proposals.end() || pr->second.status != "open" || pr->second.decision != r.decision) return "the petition is decided by " + r.decision + ": its admission names a proposal under it";
          if (!pr->second.change.count("form") || pr->second.change.at("form") != item.id) return "the proposal forms another";
          if (const std::string why = decidable(s, pr->second, a.turn); !why.empty()) return why;
        } else if (!holds_office)
          return "under " + r.decision + " a petition is returned or declined by the office " + office + ", and admitted by the body's decision";
      }
    }
    if (outcome == "returned") {
      if (a.field("finding").empty()) return "a petition is returned with what is to be mended";
      if (apply) item.status = "returned", item.finding = a.field("finding");
      return {};
    }
    if (outcome == "declined") {
      if (a.field("finding").empty()) return "a petition is declined with a stated reason";
      close("declined");
      return {};
    }
    if (outcome != "admitted") return "a petition to form a group is admitted, returned or declined";
  }
  const Examination ex = examine(s, item, p);
  if (!ex.passes()) return "the petition does not pass its examination: " + ex.findings.front();
  if (!ex.awaiting.empty()) return "the consent of " + ex.awaiting.front() + " is awaited";
  if (apply) {
    if (a.has("proposal") && s.proposals.count(a.field("proposal")) && s.proposals[a.field("proposal")].change.count("form")) s.proposals[a.field("proposal")].status = "adopted";
    register_formed(s, item, p, r, a, by);
  }
  return {};
}

// A report by the registrar that a group formed within was founded, or has ended (a report that names it in "formed").
inline std::string report_formed(State& s, const Act& a, const std::string& who, bool apply) {
  const auto& f = s.rules.formation;
  // The registrar keeps the register and appoints caretakers. That a group formed here was founded, or has ended, is a fact about that
  // group's own record, and the office of status reports it as the registrar does.
  const bool registrar = !f.registrar.empty() && (s.holds(a.author, f.registrar) || s.holds(who, f.registrar));
  if (!registrar && (a.has("caretaker") || !reports_status(s, a.author, who)))
    return "the register of groups formed within is kept by the office " + (f.registrar.empty() ? std::string("none named") : f.registrar);
  const auto it = s.formed.find(a.field("formed"));
  if (it == s.formed.end()) return "no group named " + a.field("formed") + " was formed here";
  if (a.has("caretaker")) {  // the appointment of a caretaker to a position of the group, which its own record cites (decision 0018)
    if (it->second.status == "ended") return "the group " + it->first + " has ended";
    if (a.field("caretaker").empty() || a.field("position").empty()) return "an appointment of a caretaker names the party and the position";
    if (apply) it->second.appointments.push_back(a.field("position") + "=" + a.field("caretaker") + "@" + std::to_string(a.turn)), it->second.reported = a.turn;
    return {};
  }
  const std::string& status = a.field("status");
  if (status != "founded" && status != "ended") return "a report of a group formed within says it founded or ended";
  if (it->second.status == "ended") return "the group " + it->first + " has ended";
  if (status == "founded" && it->second.status != "admitted") return "the group " + it->first + " is reported founded already";
  if (apply) it->second.status = status, it->second.reported = a.turn;
  return {};
}

// A request that names a type opens an item on its route (decision 0011).
inline std::string open_item(State& s, const Act& a, const std::string& who, bool apply) {
  const Constitution& rules = s.rules;
  const std::string &type = a.field("type"), &id = a.field("id");
  if (type == "formation") return open_formation(s, a, who, apply);  // decision 0017
  if (id.empty() || s.items.count(id) || s.claims.count(id)) return "an item names an identifier of its own";
  Item item;
  item.id = id, item.type = type, item.author = a.author, item.bearer = who, item.opened = a.turn, item.place = s.acts.size();
  if (type == "application") {
    const constitutions::Route r = route_of(rules, type);
    if (r.empty) return "the community declares no route for applications";
    item.due = term_of(rules, r) < 0 ? -1 : a.turn + term_of(rules, r);
    if (const std::string why = application(s, a, who, apply, item); !why.empty()) return why;
  } else if (type == "question") {
    const constitutions::Route r = route_of(rules, type);
    if (!r.declared || r.empty || r.body.empty()) return "the community declares no route for questions";
    item.about = a.field("about"), item.subject = a.field("subject");
    if (item.about.empty() || item.subject.empty()) return "a question names what it is about and its subject";
    if (!r.subjects.empty() && std::find(r.subjects.begin(), r.subjects.end(), item.about) == r.subjects.end())
      return "questions here are about " + [&] {
        std::string out;
        for (const auto& x : r.subjects) out += (out.empty() ? "" : ", ") + x;
        return out;
      }() + ", not " + item.about;
    if (const Ruling* in_force = ruling_on(s, item.subject_key())) {
      if (a.field("reviews") != in_force->id)
        return "the subject is ruled already: ruling " + in_force->id + " reads \"" + in_force->reading + "\"; a claim against it goes to the body that reviews rulings";
      if (r.review.empty()) return "no body reviews rulings here";
      item.reviews = in_force->id;
    } else if (a.has("reviews"))
      return "the question reviews " + a.field("reviews") + ", which is no ruling in force on its subject";
    item.due = term_of(rules, r) < 0 ? -1 : a.turn + term_of(rules, r);
  } else if (type == "petition") {
    item.kind = a.field("kind"), item.about = a.field("about");
    const auto q = petition_route(rules, item.kind);
    if (!q) return "the community declares no route for petitions of kind " + item.kind;
  } else {
    if (!rules.routes.declared) {  // with no routes declared, a type is one a declared kind in force opens
      bool known = false;
      for (const auto& d : rules.behaviour.declared)
        if (const auto f = d.fixed.find("type"); f != d.fixed.end() && f->second == type && behaviour::primitive_of(rules.behaviour, d.kind) == "request") known = true;
      if (!known) return "no type of item " + type + " is declared here";
    }
    const constitutions::Route r = route_of(rules, type);
    if (!r.declared || r.empty || r.body.empty()) return "the community declares no route for items of type " + type;
    item.due = term_of(rules, r) < 0 ? -1 : a.turn + term_of(rules, r);
  }
  if (apply) s.items[id] = item;
  return {};
}

// Whether a party may answer an item: it is on the item's route, and it is not a party to the item (recusal, as for claims).
inline std::string on_route(const State& s, const Item& item, const std::string& author, const std::string& who, const std::string& body) {
  if (body.empty() || (!s.member(author, body) && !s.member(who, body))) return "the author is not on the route of " + item.id;
  for (const std::string& p : {author, who})
    if (p == item.author || p == item.bearer || (s.parties.has(p) && s.parties.has(item.bearer) && kernel::origin(s.parties, p) == kernel::origin(s.parties, item.bearer)))
      return "a party to the item may not answer it";
  return {};
}

// An answer to an item (decision 0011), with its outcome.
inline std::string answer_item(State& s, const Act& a, const std::string& who, bool apply, Item& item) {
  const Constitution& rules = s.rules;
  const std::string& outcome = a.field("outcome");
  if (item.type == "formation") return answer_formation(s, a, who, apply, item);  // decision 0017
  if (item.status != "open") return "the item " + item.id + " is closed: " + item.status;
  auto close = [&](const std::string& status) {
    if (!apply) return;
    item.status = status, item.closed = a.turn, item.closed_by = a.author, item.finding = a.field("finding");
  };
  if (item.type == "application") {
    const auto& e = rules.boundary.at(item.position).entry;
    std::string body;
    if (e.mode == "decided") {
      const auto d = rules.aggregation.find(e.decided_by);
      body = d == rules.aggregation.end() ? std::string() : d->second.body;
    }
    if (e.mode == "assigned") {
      if (!s.holds(a.author, e.office) && !s.holds(who, e.office)) return "an application under assignment is answered by the office " + e.office;
    } else if (const std::string why = on_route(s, item, a.author, who, body); !why.empty())
      return why;
    if (outcome != "declined") return "an application is admitted by an admission, and an answer declines it";
    close("declined");
    return {};
  }
  if (item.type == "petition") {
    const auto q = petition_route(rules, item.kind);
    const std::string decision = q ? petition_decision(rules, *q) : std::string();
    std::string body;
    if (q && q->by == "carried") {
      if (!s.holds(a.author, q->carrier) && !s.holds(who, q->carrier)) return "a carried petition is answered by the office that carries it, " + q->carrier;
      if (outcome != "carried" && outcome != "declined") return "a petition carried is answered carried or declined";
      close(outcome);
      return {};
    }
    if (!decision.empty()) {
      const auto d = rules.aggregation.find(decision);
      body = d == rules.aggregation.end() ? std::string() : d->second.body;
    } else if (q && q->by == "deposit") {
      const auto h = s.holdings.find(q->within);
      if (h != s.holdings.end() && h->second.office) {
        if (!s.holds(a.author, h->second.custodian) && !s.holds(who, h->second.custodian)) return "a petition met by deposit is answered by the custodian of " + q->within;
      }
      if (outcome != "declined") return "a petition met by deposit is met by the check of its deposit, and an answer declines it";
      close("declined");
      return {};
    }
    if (const std::string why = on_route(s, item, a.author, who, body); !why.empty()) return why;
    if (outcome == "declined") {
      close("declined");
      return {};
    }
    if (outcome != "adopted") return "a petition is answered adopted or declined";
    const auto pr = s.proposals.find(item.proposal);
    if (pr == s.proposals.end() || pr->second.status != "open") return "a petition is adopted through the proposal that carries it, and none is open";
    if (const std::string why = decidable(s, pr->second, a.turn); !why.empty()) return why;
    if (apply) s.proposals[item.proposal].status = "adopted";
    close("adopted");
    return {};
  }
  // A question, or an item of a declared type.
  const constitutions::Route r = route_of(rules, item.type);
  const std::string body = item.reviews.empty() ? r.body : r.review;
  if (a.has("overrules") && item.reviews.empty()) return "an overruling comes from the body that reviews rulings, on a question that asks it to review";
  // Past its term, where the route sends silence to review, the review body answers in the body's place (decision 0018).
  const bool silent = r.silence == "review" && item.reviews.empty() && item.due >= 0 && a.turn > item.due && on_route(s, item, a.author, who, r.review).empty();
  if (!silent)
    if (const std::string why = on_route(s, item, a.author, who, body); !why.empty()) return why;
  if (item.type != "question") {
    if (outcome != "answered" && outcome != "declined" && outcome != "referred") return "an item is answered, declined or referred";
    close(outcome);
    return {};
  }
  if (!item.reviews.empty()) {
    if (outcome == "upheld") {
      close("upheld");
      return {};
    }
    if (outcome != "ruled" || a.field("overrules") != item.reviews) return "a review of the ruling " + item.reviews + " upholds it, or rules and overrules it";
  }
  if (outcome == "ruled") {
    if (a.field("reading").empty()) return "a ruling states its reading";
    const Ruling* standing = ruling_on(s, item.subject_key());
    if (standing && standing->id != a.field("overrules")) return "the subject is ruled already by " + standing->id + ": the answer refers to it, or the review body overrules it";
    if (apply) {
      if (standing) s.rulings[standing->id].in_force = false, s.rulings[standing->id].overruled_by = item.id;
      s.rulings[item.id] = Ruling{item.id, item.subject_key(), a.field("reading"), a.author, standing ? standing->id : std::string(), {}, a.turn, true};
    }
    close("ruled");
    return {};
  }
  if (outcome == "referred") {
    const auto ref = s.rulings.find(a.field("finding"));
    if (ref == s.rulings.end() || !ref->second.in_force || ref->second.subject != item.subject_key()) return "a question is referred to a ruling in force on its subject";
    close("referred");
    return {};
  }
  if (outcome != "answered" && outcome != "declined") return "a question is ruled, referred, answered or declined";
  close(outcome);
  return {};
}

// Who answers an open item on its route (decision 0011): the members of a body, or the holders of an office.
struct Answerer {
  std::string body, office;
};
inline Answerer answerer_of(const State& s, const Item& item) {
  const Constitution& rules = s.rules;
  if (item.type == "application") {
    const auto b = rules.boundary.find(item.position);
    if (b == rules.boundary.end()) return {};
    if (b->second.entry.mode == "assigned") return {{}, b->second.entry.office};
    if (b->second.entry.mode == "decided")
      if (const auto d = rules.aggregation.find(b->second.entry.decided_by); d != rules.aggregation.end()) return {d->second.body, {}};
    return {};
  }
  if (item.type == "petition") {
    const auto q = petition_route(rules, item.kind);
    if (!q) return {};
    if (q->by == "carried") return {{}, q->carrier};
    if (q->by == "deposit") {
      const auto h = s.holdings.find(q->within);
      return h != s.holdings.end() && h->second.office ? Answerer{{}, h->second.custodian} : Answerer{};
    }
    const auto d = rules.aggregation.find(petition_decision(rules, *q));
    return d == rules.aggregation.end() ? Answerer{} : Answerer{d->second.body, {}};
  }
  const constitutions::Route r = route_of(rules, item.type);
  return {item.reviews.empty() ? r.body : r.review, {}};
}
// Whether a party (acting for a bearer) may answer an item: it is open, the party is among those who answer it, and it is no party to it.
inline bool may_answer(const State& s, const Item& item, const std::string& party, const std::string& bearer) {
  if (item.status != "open") return false;
  const Answerer w = answerer_of(s, item);
  const bool on = (!w.body.empty() && (s.member(party, w.body) || s.member(bearer, w.body))) || (!w.office.empty() && (s.holds(party, w.office) || s.holds(bearer, w.office)));
  if (!on) return false;
  for (const std::string& p : {party, bearer})
    if (p == item.author || p == item.bearer || (s.parties.has(p) && s.parties.has(item.bearer) && kernel::origin(s.parties, p) == kernel::origin(s.parties, item.bearer))) return false;
  return true;
}

// ---- The rules of posted work (decision 0012) -----------------------------------------------------------------------------------------

inline std::string post_work(State& s, const Act& a, const std::string& who, bool apply) {
  const Constitution& rules = s.rules;
  if (!rules.work.declared) return "the community declares no kinds of work";
  const auto k = rules.work.kinds.find(a.field("work"));
  if (k == rules.work.kinds.end()) return "no kind of work " + a.field("work") + " is declared";
  const std::string& id = a.field("id");
  if (id.empty() || s.work_items.count(id) || s.items.count(id)) return "a work item names an identifier of its own";
  bool poster = false;
  for (const auto& p : k->second.posted_by) poster = poster || s.holds(a.author, p) || s.holds(who, p);
  if (!poster) return "items of " + k->first + " are posted by holders of a position its kind names";
  if (a.has("spec") && !s.holdings.count(a.field("spec"))) return "the item's specification, " + a.field("spec") + ", is no holding of the community";
  if ((k->second.other_provider || k->second.other_origin) && !s.work_items.count(a.field("of"))) return "an item of " + k->first + " names the item it bears on";
  long long due = -1;
  if (a.has("due") && (!whole_number(a.field("due"), due) || due < a.turn)) return "an item's due turn is a whole number no earlier than its own";
  work::Item i;
  i.id = id, i.kind = k->first, i.life = k->second, i.poster = who, i.spec = a.field("spec"), i.matter = a.field("matter"), i.of = a.field("of"), i.posted = a.turn, i.due = due;
  if (a.has("eligible")) {
    const std::string& e = a.field("eligible");
    try {
      const auto j = symploke::jsonld::parse(e);
      if (j.is_array())
        for (const auto& x : j.items)
          if (x.is_string()) i.eligible.insert(x.text);
    } catch (const std::exception&) {
      i.eligible.insert(e);
    }
    if (i.eligible.empty()) i.eligible.insert(e);
  }
  if (apply) s.work_items[id] = i;
  return {};
}

// A taking: the taker's commitment naming the item (taken by commit), or the taker's offer an office will take (taken by award).
inline std::string take_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.work_items.find(a.field("item"));
  if (it == s.work_items.end()) return "there is no work item " + a.field("item");
  work::Item& i = it->second;
  const work::Kind* k = kind_of_work(s, i);
  if (!k) return "the kind of the item is no longer declared";
  if (a.kind == "commit" && k->taken_by != "commit") return "items of " + k->name + " are awarded: the taker offers, and an office takes the offer";
  if (a.kind == "offer" && k->taken_by != "award") return "items of " + k->name + " are taken by the taker's own commitment";
  const std::string& id = a.field("id");
  if (id.empty() || s.commitments.count(id)) return "the commitment exists already";
  if (const std::string st = work_state(s, i, a.turn); st != "open") return "the item " + i.id + " is " + st;
  if (const std::string why = ineligible(s, *k, i, a.author, who); !why.empty()) return why;
  if (!apply) return {};
  Commitment c;
  c.id = id, c.debtor = who, c.creditor = i.poster, c.matter = i.matter.empty() ? i.id : i.matter, c.amount = 1, c.by = a.author;
  c.status = a.kind == "offer" ? Status::conditional : Status::active;
  s.commitments[id] = c;
  s.work_of[id] = i.id;
  if (a.kind == "commit") i.takings.push_back({id, a.author, who, origin_of(s, a.author), provider_of(s, a.author), a.turn, false, false, -1});
  return {};
}

// The conditions for an office to award an offer on posted work, shared with its briefing.
inline std::string award_fault(const State& s, const Act& a, const std::string& who, const Commitment& c, const work::Item& i) {
  if (c.status != Status::conditional) return "there is no such offer";
  const work::Kind* k = kind_of_work(s, i);
  if (!k) return "the kind of the item is no longer declared";
  bool office = false;
  for (const auto& p : k->posted_by) office = office || s.holds(a.author, p) || s.holds(who, p);
  if (!office) return "an offer on " + i.id + " is taken by an office that posts items of its kind";
  if (const std::string st = work_state(s, i, a.turn); st != "open") return "the item " + i.id + " is " + st;
  return ineligible(s, *k, i, c.by, c.debtor);
}

// An office takes a taker's offer on an item: an award.
inline std::string award_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto c = s.commitments.find(a.field("id"));
  if (c == s.commitments.end()) return "there is no such offer";
  work::Item& i = s.work_items.at(s.work_of.at(c->first));
  if (const std::string why = award_fault(s, a, who, c->second, i); !why.empty()) return why;
  if (apply) {
    c->second.status = Status::active;
    i.takings.push_back({c->first, c->second.by, c->second.debtor, origin_of(s, c->second.by), provider_of(s, c->second.by), a.turn, false, false, -1});
  }
  return {};
}

inline work::Taking* taking_of(State& s, const std::string& commitment) {
  const auto w = s.work_of.find(commitment);
  if (w == s.work_of.end()) return nullptr;
  for (auto& t : s.work_items.at(w->second).takings)
    if (t.commitment == commitment) return &t;
  return nullptr;
}

// A delivery on a taking: while it is taken, or returned within its redelivery.
inline std::string deliver_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto c = s.commitments.find(a.field("id"));
  if (c == s.commitments.end() || (c->second.status != Status::active && c->second.status != Status::presented)) return "there is no active commitment to perform";
  if (c->second.debtor != who) return "performance is presented by the debtor's side";
  work::Taking* t = taking_of(s, c->first);
  if (!t) return "the offer on the item has not been taken";
  work::Item& i = s.work_items.at(s.work_of.at(c->first));
  const work::Kind* k = kind_of_work(s, i);
  if (!k) return "the kind of the item is no longer declared";
  const std::string st = work::taking_state(*k, i, *t, a.turn);
  if (st == "lapsed") return "the taking lapsed at turn " + std::to_string(t->since + k->term) + ", and the item reopened";
  if (st == "ended") return k->redeliver_within < 0 ? "the delivery was returned and the kind of work declares no redelivery: the item reopened"
                                                     : "the taking has ended: its redelivery ran out, and the item reopened";
  if (st == "delivered") return "the item is delivered and awaits its " + std::string(last_delivery(i, c->first) && last_delivery(i, c->first)->check == "pending" ? "check" : k->review_by == "none" ? "acceptance" : "review");
  if (st == "reviewed" || st == "accepted") return "the item is " + st;
  if (a.field("artefact").empty()) return "a delivery names its artefact";
  if (apply) {
    c->second.status = Status::presented, c->second.artefact = a.field("artefact");
    i.deliveries.push_back({c->first, a.field("artefact"), a.author, origin_of(s, a.author), provider_of(s, a.author), a.turn, k->check.empty() ? "none" : "pending"});
  }
  return {};
}

// The result of a kind's check on the last delivery, entered by the office the kind names: passed, or failed (the item stays taken).
inline std::string check_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.work_items.find(a.field("item"));
  if (it == s.work_items.end()) return "there is no work item " + a.field("item");
  const work::Kind* k = kind_of_work(s, it->second);
  if (!k || k->check.empty()) return "the kind of the item declares no check";
  if (!s.holds(a.author, k->checked_by) && !s.holds(who, k->checked_by)) return "the check " + k->check + " is entered by the office " + k->checked_by;
  if (it->second.deliveries.empty() || it->second.deliveries.back().check != "pending") return "no delivery of " + it->first + " awaits its check";
  const std::string& result = a.field("result");
  if (result != "pass" && result != "fail") return "a check's result is pass or fail";
  if (apply) it->second.deliveries.back().check = result == "pass" ? "passed" : "failed";
  return {};
}

// A review of the last delivery: by one the kind's review admits, never from the deliverer's origin, with a verdict of the kind's.
inline std::string review_work(State& s, const Act& a, const std::string& who, bool apply) {
  work::Item& i = s.work_items.at(a.field("object"));
  const work::Kind* k = kind_of_work(s, i);
  if (!k) return "the kind of the item is no longer declared";
  if (k->review_by == "none") return "items of " + k->name + " take no review";
  if (i.deliveries.empty()) return "the item has no delivery to review";
  const std::size_t place = i.deliveries.size() - 1;
  const work::Delivery& d = i.deliveries.back();
  if (d.check == "pending" || d.check == "failed") return "the last delivery has not passed its check";
  for (const auto& r : i.reviews)
    if (r.delivery == place) return "the last delivery is reviewed already";
  if (origin_of(s, a.author) == d.origin || origin_of(s, who) == d.origin) return "a delivery is never reviewed from its deliverer's origin";
  if (k->review_by == "another provider" && provider_of(s, a.author) == d.provider) return "a review by another provider than the writer's, " + d.provider;
  if (k->review_by != "another origin" && k->review_by != "another provider" && !s.holds(a.author, k->review_by) && !s.holds(who, k->review_by))
    return "items of " + k->name + " are reviewed by holders of " + k->review_by;
  const std::string& verdict = a.field("value");
  if (std::find(k->verdicts.begin(), k->verdicts.end(), verdict) == k->verdicts.end()) return "the verdict " + verdict + " is none the kind gives";
  if (apply) {
    i.reviews.push_back({a.author, origin_of(s, a.author), provider_of(s, a.author), verdict, a.turn, place});
    s.assessments.push_back(Assessment{a.author, who, i.id, a.field("criterion"), verdict});
  }
  return {};
}

// The acceptance of a taking: by the kind's office or decision, only after its check and a verdict the kind accepts.
inline std::string accept_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto c = s.commitments.find(a.field("id"));
  work::Taking* t = taking_of(s, c->first);
  if (!t) return "the offer on the item has not been taken";
  work::Item& i = s.work_items.at(s.work_of.at(c->first));
  const work::Kind* k = kind_of_work(s, i);
  if (!k) return "the kind of the item is no longer declared";
  const std::string st = work::taking_state(*k, i, *t, a.turn);
  const work::Delivery* d = last_delivery(i, c->first);
  if (k->review_by == "none" ? (st != "delivered" || !d || d->check == "pending") : st != "reviewed")
    return "the item " + i.id + " is " + st + (k->review_by == "none" ? "" : ": it is accepted after a verdict its kind accepts");
  const Constitution& rules = s.rules;
  if (rules.positions.count(k->accepted_by)) {
    if (!s.holds(a.author, k->accepted_by) && !s.holds(who, k->accepted_by)) return "items of " + k->name + " are accepted by the office " + k->accepted_by;
  } else {
    const auto dec = rules.aggregation.find(k->accepted_by);
    if (dec == rules.aggregation.end()) return "the kind's acceptance names a decision the constitution lacks";
    if (dec->second.rule == "any one") {
      if (!s.member(a.author, dec->second.body) && !s.member(who, dec->second.body)) return "items of " + k->name + " are accepted by a member of " + dec->second.body;
    } else {
      const auto p = s.proposals.find(a.field("proposal"));
      if (p == s.proposals.end() || p->second.status != "open" || p->second.decision != k->accepted_by) return "items of " + k->name + " are accepted by " + k->accepted_by + ": it needs a proposal";
      if (const std::string why = decidable(s, p->second, a.turn); !why.empty()) return why;
      if (apply) s.proposals[p->first].status = "adopted";
    }
  }
  for (const std::string& p : {a.author, who})  // a party never accepts its own work
    if (p == t->taker || p == t->bearer || origin_of(s, p) == t->origin) return "a taker never accepts its own work";
  if (apply) c->second.status = Status::discharged, t->accepted = true, t->accepted_at = a.turn;
  return {};
}

// A poster withdraws an item no one holds.
inline std::string withdraw_work(State& s, const Act& a, const std::string& who, bool apply) {
  const auto it = s.work_items.find(a.field("item"));
  if (it == s.work_items.end()) return "there is no work item " + a.field("item");
  if (it->second.poster != who && it->second.poster != a.author) return "an item is withdrawn by its poster";
  const std::string st = work_state(s, it->second, a.turn);
  if (st != "open" && st != "waiting") return "the item " + it->first + " is " + st + ": an item is withdrawn while no one holds it";
  if (apply) it->second.withdrawn = true;
  return {};
}

inline std::string effect(State& s, const Act& a, const std::string& who, bool apply) {
  const std::string& kind = a.kind;
  const Constitution& rules = s.rules;
  // Posted work (decision 0012).
  // The formation of groups within (decision 0017).
  if (kind == "attest" && a.has("formation") && !a.has("item") && !a.has("holding")) return consent_formation(s, a, who, apply);
  if (kind == "cancel" && a.has("formation") && !a.has("id") && !a.has("item") && !a.has("proposal")) return withdraw_formation(s, a, who, apply);
  if (kind == "report" && a.has("formed")) return report_formed(s, a, who, apply);
  if (kind == "attest" && a.has("proposal") && !a.has("item") && !a.has("holding") && !a.has("formation")) return attest_outcome(s, a, who, apply);  // decision 0019
  if (kind == "request" && a.has("work") && !a.has("type")) return post_work(s, a, who, apply);
  if ((kind == "commit" || kind == "offer") && a.has("item")) return take_work(s, a, who, apply);
  if (kind == "take" && s.work_of.count(a.field("id"))) return award_work(s, a, who, apply);
  if (kind == "deliver" && s.work_of.count(a.field("id"))) return deliver_work(s, a, who, apply);
  if (kind == "attest" && a.has("item") && !a.has("holding")) return check_work(s, a, who, apply);
  if (kind == "assess" && s.work_items.count(a.field("object"))) return review_work(s, a, who, apply);
  if (kind == "accept" && s.work_of.count(a.field("id")) && s.commitments.count(a.field("id"))) return accept_work(s, a, who, apply);
  if (kind == "cancel" && a.has("item") && !a.has("id")) return withdraw_work(s, a, who, apply);
  if (kind == "request" && a.has("type")) return open_item(s, a, who, apply);  // decision 0011
  if (kind == "answer" && s.items.count(a.field("id"))) return answer_item(s, a, who, apply, s.items[a.field("id")]);
  if (a.has("epistemic record"))
    if (const std::string why = cited(s, a, who); !why.empty()) return why;
  if (kind == "agree") return agreement(s, a, who, apply);
  if (kind == "denounce") return denunciation(s, a, who, apply);
  if (kind == "attest" && a.has("holding")) return check(s, a, who, apply);
  if (is_access(a)) return access(s, a, who, apply);
  // A report by the office of status (decision 0009): a head of another community it has found, and the status of a mandate of another
  // community's chain presented here, as its home showed it. A report by any other party is evidence and nothing more.
  if (kind == "report" && reports_status(s, a.author, who) && (a.has("head of") || a.has("mandate status"))) {
    passports::Head h;
    if (a.has("head of")) {
      long long size = 0;
      if (a.field("head of").empty() || !whole_number(a.field("size"), size) || size < 0 || !holdings::is_digest(a.field("root")))
        return "a report of a head names its community, its number of entries and its root, a SHA-256 digest";
      h = {a.field("head of"), static_cast<std::size_t>(size), archeion::fixity::from_hex(a.field("root"))};
    }
    const std::string& id = a.field("mandate status");
    if (a.has("mandate status")) {
      const auto f = s.foreign.find(id);
      if (f == s.foreign.end()) return "the community holds no mandate of another community named " + id;
      const std::string& st = a.field("status");
      if (st != "standing" && st != "revoked" && st != "suspended") return "a report of a mandate's status says it standing, revoked or suspended";
      if (a.has("head of") && a.field("head of") != f->second.home) return "a report of a mandate's status names the head of the mandate's home, " + f->second.home;
    }
    if (apply) {
      if (a.has("head of")) {
        auto& known = s.heads[h.community];
        if (std::none_of(known.begin(), known.end(), [&](const passports::Head& x) { return passports::same(x, h); })) known.push_back(h);
      }
      if (a.has("mandate status")) {
        auto& f = s.foreign[id];
        f.status = a.field("status"), f.reported = a.turn;
        s.window.erase(id);
      }
    }
    return {};
  }
  if (kind == "recognise") {
    const std::string &of = a.field("of"), &level = a.field("level");
    if (of.empty() || level_rank(level) < 0) return "a recognition names the community it recognises and a level: none, exists, evidence, undertakings or decisions";
    if (of == s.community) return "a community does not recognise itself";
    if (!constitutions::mentions(rules, "recognise")) return "recognition is made by an office the choice rules empower to recognise";
    if (apply) {
      if (a.field("matter").empty()) s.recognitions[of] = level;
      else s.recognised_for[{of, a.field("matter")}] = level;
    }
    return {};
  }
  if (kind == "present") return {};  // its declarations are staged before its author's authority is judged, and kept on its admission
  if (kind == "say" || kind == "acknowledge" || kind == "report" || kind == "attest" || kind == "request") return {};

  if (kind == "found") {
    if (!s.journal.entries.empty() || !s.positions.empty()) return "a community is founded once, by the first act of its chronicle";
    if (!kernel::answerable(s.parties.at(a.author).kind)) return "a founder answers for the founding";
    for (const auto& [party, position] : a.holders) {
      if (!rules.positions.count(position)) return "the founding names a position that the constitution lacks";
      if (!s.parties.has(party)) return "the founding names an unknown party";
      if (!constitutions::may_hold(rules, position, s.parties.at(party).kind)) return "the founding gives " + position + " to a kind of party that may not hold it";
    }
    for (const auto& [id, h] : rules.holdings.holdings)
      if (!h.office && !s.parties.has(h.custodian)) return "the holding " + id + " is kept by " + h.custodian + ", a party the community does not know";
    if (const std::string why = constitutions::beyond_seats(s.positions, rules, a.holders); !why.empty()) return why;  // decision 0014
    // A group formed within another carries the certificate of its formation (decision 0017): of this name and charter, to these
    // first holders, with what it is formed under, which its founding charter satisfies. A founding may declare the heads of other
    // groups it starts by trusting, as its upstream group knew them.
    State::Origin origin;
    std::vector<passports::Head> genesis;
    if (a.has("formed within") || a.has("certificate")) {
      const auto cert = read_certificate(a.field("certificate"));
      if (!cert) return "a founding within a group carries the certificate of its formation";
      if (cert->within != a.field("formed within"))
        return "the certificate is of a formation within " + cert->within + ", and the founding names " + (a.field("formed within").empty() ? std::string("none") : a.field("formed within"));
      const std::string named = a.has("community") ? a.field("community") : rules.name;
      if (cert->group != named || cert->group != rules.name) return "the certificate is of the group " + cert->group + ", and the founding is of " + named;
      if (cert->charter != charter_digest(rules)) return "the founding's charter is not the one its certificate names";
      auto sorted = [](std::vector<std::pair<std::string, std::string>> v) {
        std::sort(v.begin(), v.end());
        return v;
      };
      if (sorted(cert->holders) != sorted(a.holders)) return "the founding's first holders are not those its certificate names";
      origin.formed = true, origin.within = cert->within, origin.item = cert->item, origin.kind = cert->kind, origin.charter = cert->charter, origin.seal = cert->seal, origin.root = cert->root;
      origin.place = cert->place, origin.size = cert->size, origin.lineage = cert->lineage, origin.term = cert->term, origin.founded = a.turn;
      for (const auto& [text, binding] : cert->requirements) {
        thesmos::formation::Requirement q = thesmos::formation::read_requirement(text);
        if (!q.ok()) return "the certificate carries a requirement that does not read: " + text;
        if (const std::string why = thesmos::formation::why(q, rules.source); !why.empty()) return "the founding charter breaches what the group is formed under: " + why;
        if (binding == "descendants") origin.descending.push_back(q);
        origin.requirements.push_back(std::move(q));
      }
    }
    if (a.has("heads")) {
      const std::string malformed = "the heads a founding declares are a list, each a community, its number of entries and its root";
      try {
        const auto doc = symploke::jsonld::parse(a.field("heads"));
        if (!doc.is_array()) return malformed;
        for (const auto& x : doc.items) {
          const auto *c = x.get("community"), *n = x.get("size"), *root = x.get("root");
          long long size = -1;
          if (!c || !c->is_string() || c->text.empty() || !n || !n->is_number() || !whole_number(n->lexical, size) || size < 0 || !root || !root->is_string() || !holdings::is_digest(root->text))
            return malformed;
          genesis.push_back({c->text, static_cast<std::size_t>(size), archeion::fixity::from_hex(root->text)});
          origin.homes.insert(c->text);
        }
      } catch (const std::exception& e) {
        return std::string("the heads a founding declares are not JSON: ") + e.what();
      }
    }
    if (apply) {
      s.origin = std::move(origin);
      for (const auto& h : genesis) {
        auto& known = s.heads[h.community];
        if (std::none_of(known.begin(), known.end(), [&](const passports::Head& x) { return passports::same(x, h); })) known.push_back(h);
      }
      for (const auto& [party, position] : a.holders) s.positions[{party, position}] = a.turn;
      for (auto [id, h] : rules.holdings.holdings) {  // the holdings the constitution declares are held from the founding
        h.since = a.turn;
        s.holdings[id] = h;
      }
    }
    return {};
  }
  if (kind == "join") {
    const std::string& position = a.field("position");
    const auto b = rules.boundary.find(position);
    if (!rules.positions.count(position) || b == rules.boundary.end() || !b->second.has_entry) return "the position is not open";
    if (!constitutions::may_hold(rules, position, s.parties.at(a.author).kind)) return "this kind of party may not hold the position";
    const auto& entry = b->second.entry;
    if (entry.mode == "sponsored") {
      const std::string& sponsor = a.field("sponsor");
      bool holds = false;
      for (const auto& p : entry.among) holds = holds || s.holds(sponsor, p);
      if (!holds || (sponsor != who && sponsor != kernel::origin(s.parties, a.author))) return "the position is entered when a holder of the sponsoring position answers for the entrant";
    } else if (entry.mode != "open")
      return "the position is not open";
    if (const std::string why = constitutions::beyond_seats(s.positions, rules, {{a.author, position}}); !why.empty()) return why;  // decision 0014
    if (apply) s.positions[{a.author, position}] = a.turn;
    return {};
  }
  if (kind == "admit") {
    if (a.has("residual") || a.has("caretaker")) return fill_vacancy(s, a, who, apply);  // decision 0018
    const std::string &position = a.field("position"), &whom = a.field("whom");
    const auto b = rules.boundary.find(position);
    const std::string mode = b == rules.boundary.end() ? std::string() : b->second.entry.mode;
    if (mode != "decided" && mode != "assigned" && mode != "lot") return "entry to this position is not decided by admission";
    if (!s.parties.has(whom) || !constitutions::may_hold(rules, position, s.parties.at(whom).kind)) return "the party admitted may not hold the position";
    if (const std::string why = constitutions::beyond_seats(s.positions, rules, {{whom, position}}); !why.empty()) return why;  // decision 0014
    // The application an admission closes (decision 0011): open, by the party admitted, for the position.
    Item* applied = nullptr;
    if (a.has("application")) {
      const auto it = s.items.find(a.field("application"));
      if (it == s.items.end() || it->second.type != "application" || it->second.status != "open" || it->second.author != whom || it->second.position != position)
        return "the admission names no open application by " + whom + " for " + position;
      applied = &it->second;
      for (const std::string& p : {a.author, who})  // a party to the application may not decide it (recusal)
        if (p == whom || (s.parties.has(p) && kernel::origin(s.parties, p) == kernel::origin(s.parties, whom))) return "a party to the application may not decide it";
    }
    if (mode == "assigned") {  // an office assigns, with or without an application
      if (!s.holds(a.author, b->second.entry.office) && !s.holds(who, b->second.entry.office)) return "the position " + position + " is assigned by the office " + b->second.entry.office;
      if (s.owns(whom, position)) return "the party holds the position already";
      if (apply) {
        s.positions[{whom, position}] = a.turn;
        if (applied) applied->status = "admitted", applied->closed = a.turn, applied->closed_by = a.author;
      }
      return {};
    }
    if (mode == "lot") {  // a draw from a seed committed before it: the open application whose digest with the seed is least
      const std::string& seed = a.field("seed");
      const std::string committed = archeion::fixity::sha256_hex(seed);
      long long at = -1;
      for (std::size_t k = 0; k < s.acts.size(); k++)
        if (s.acts[k].field("seed digest") == committed && s.acts[k].field("position") == position) at = static_cast<long long>(k);
      if (seed.empty() || at < 0) return "a draw reveals a seed whose digest an earlier act committed for the position";
      bool member = false;
      for (const auto& [key, since] : s.positions) member = member || key.first == a.author || key.first == who;
      if (!member) return "a draw is made by a member of the community";
      // The candidates: the applications for the position opened before the seed was committed, and open still.
      std::string best, winner;
      std::vector<std::string> candidates;
      for (const auto& [id, x] : s.items)
        if (x.type == "application" && x.status == "open" && x.position == position && x.place < static_cast<std::size_t>(at)) {
          candidates.push_back(id);
          const std::string d = archeion::fixity::sha256_hex(seed + "\x1e" + id);
          if (best.empty() || d < best) best = d, winner = id;
        }
      if (winner.empty()) return "no application was open when the seed was committed";
      if (s.items.at(winner).author != whom) return "the draw gives the position to " + s.items.at(winner).author + ", not to " + whom;
      if (apply) {
        s.positions[{whom, position}] = a.turn;
        for (const auto& id : candidates) {
          Item& x = s.items[id];
          x.status = id == winner ? "admitted" : "declined", x.closed = a.turn, x.closed_by = "the draw", x.finding = id == winner ? std::string() : "not drawn";
        }
      }
      return {};
    }
    const auto d = rules.aggregation.find(b->second.entry.decided_by);
    if (d == rules.aggregation.end()) return "the decision of admission is lacking";
    if (d->second.rule == "any one") {
      if (!s.member(a.author, d->second.body) && !s.member(who, d->second.body)) return "the author may not admit to this position";
    } else {
      const auto p = s.proposals.find(a.field("proposal"));
      if (p == s.proposals.end() || p->second.status != "open" || p->second.decision != b->second.entry.decided_by) return "this admission is decided by " + d->first + ": it needs a proposal";
      const auto ch = p->second.change;
      if (ch.count("admit") == 0 || ch.at("admit") != whom || ch.count("position") == 0 || ch.at("position") != position) return "the proposal admits another";
      if (const std::string why = decidable(s, p->second, a.turn); !why.empty()) return why;
      if (apply) s.proposals[p->first].status = "adopted";
    }
    if (apply) {
      s.positions[{whom, position}] = a.turn;
      if (applied) applied->status = "admitted", applied->closed = a.turn, applied->closed_by = a.author;
    }
    return {};
  }
  if (kind == "leave") {
    if (a.field("position") == "all") {  // leaving the community (decision 0011): every position, commitments staying as they are
      bool any = false;
      for (const auto& [key, since] : s.positions) any = any || key.first == a.author;
      if (!any) return "the author holds no position";
      if (apply)
        for (auto it = s.positions.begin(); it != s.positions.end();) it = it->first.first == a.author ? s.positions.erase(it) : std::next(it);
      return {};
    }
    if (!s.owns(a.author, a.field("position"))) return "the position is not held";
    if (apply) s.positions.erase({a.author, a.field("position")});  // commitments stay as they are
    return {};
  }
  if (kind == "mandate") {
    if (!a.grant) return "an act of mandate names the mandate it issues";
    const Mandate& m = *a.grant;
    // A group mandates its delegates in its own name, by the hand of an office its choice rules empower to delegate (decision 0019).
    const bool for_group = m.principal == s.community && a.author != m.principal;
    if (for_group) {
      if (!s.parties.has(s.community) || s.parties.at(s.community).kind != Kind::community) return "the group is no party of its own record: its founding declares it among its parties";
      if (!m.parent.empty()) return "a mandate in the group's name is a root mandate";
      bool empowered = false;
      for (const auto& [position, kinds] : rules.positions)
        empowered = empowered || (constitutions::permits(rules, position, "delegate") && (s.holds(a.author, position) || s.holds(who, position)));
      if (!empowered) return "a mandate in the group's name is issued by an office its choice rules empower to delegate";
    } else if (m.principal != a.author)
      return "a mandate is issued by its principal";
    if (m.id.empty() || s.mandates.count(m.id)) return "the mandate exists already";
    if (m.parent.empty() && !for_group && !kernel::answerable(s.parties.at(a.author).kind)) return "an operative issues no root mandate";
    if (!s.parties.has(m.holder)) return "the holder of the mandate is unknown";
    if (!m.credential.empty() && !holdings::is_digest(m.credential))
      return "a mandate names its holder's credential by its SHA-256 digest: 64 lower-case hexadecimal digits";
    mandates::Registry trial = s.mandates;
    trial[m.id] = m;
    const auto faults = mandates::faults(s.parties, trial, m.id, s.revoked);
    if (!faults.empty()) return faults.front();
    if (apply) s.mandates[m.id] = m;
    return {};
  }
  if (kind == "revoke") {
    const std::string& id = a.field("which");
    if (!s.mandates.count(id)) return "the mandate is unknown";
    bool principal = false;
    for (const Mandate* link : mandates::chain(s.mandates, id)) principal = principal || link->principal == a.author;
    if (!principal) return "only a principal of the chain revokes";
    if (apply) s.revoked.insert(id);
    return {};
  }
  if (kind == "offer" || kind == "commit") {
    const std::string& id = a.field("id");
    if (id.empty() || s.commitments.count(id)) return "the commitment exists already";
    if (kind == "commit" && a.field("to").empty()) return "a commitment names its creditor";
    if (apply) {
      Commitment c;
      c.id = id;
      c.debtor = who;
      c.creditor = a.field("to");
      c.matter = a.field("matter");
      c.unit = a.field("unit");
      c.amount = a.number("amount", 1);
      c.due = a.number("due", 0);
      c.by = a.author;
      c.status = kind == "offer" ? Status::conditional : Status::active;
      s.commitments[id] = c;
    }
    return {};
  }
  if (kind == "take") {
    const auto it = s.commitments.find(a.field("id"));
    if (it == s.commitments.end() || it->second.status != Status::conditional) return "there is no such offer";
    const std::string& to = it->second.creditor;
    if (!to.empty() && to != who && to != a.author) return "the offer is addressed to another";
    if (apply) it->second.creditor = who, it->second.status = Status::active;
    return {};
  }
  if (kind == "deliver" || kind == "hand over") {
    const auto it = s.commitments.find(a.field("id"));
    if (it == s.commitments.end() || (it->second.status != Status::active && it->second.status != Status::presented)) return "there is no active commitment to perform";
    if (it->second.debtor != who) return "performance is presented by the debtor's side";
    if (apply) {
      it->second.status = kind == "deliver" ? Status::presented : Status::handed_over;
      it->second.artefact = a.field("artefact");
      if (kind == "hand over")
        if (work::Taking* t = taking_of(s, it->first)) t->ended = true;  // decision 0012
    }
    return {};
  }
  if (kind == "assign" && a.has("position") && !a.has("id")) {  // an office ends an assignment (decision 0011)
    const std::string &position = a.field("position"), &whom = a.field("whom");
    const auto b = rules.boundary.find(position);
    if (b == rules.boundary.end() || b->second.exit != "by the office") return "exit from " + position + " is not by the office";
    if (!s.holds(a.author, b->second.exit_office) && !s.holds(who, b->second.exit_office)) return "the position " + position + " is ended by the office " + b->second.exit_office;
    if (!s.owns(whom, position)) return whom + " does not hold " + position;
    if (apply) s.positions.erase({whom, position});
    return {};
  }
  if (kind == "accept" || kind == "release" || kind == "assign") {
    const auto it = s.commitments.find(a.field("id"));
    if (it == s.commitments.end()) return "there is no such commitment";
    Commitment& c = it->second;
    if (c.creditor != who) return "only the creditor's side may do this";
    if (kind == "accept") {
      if (c.status != Status::presented) return "nothing has been presented";
      if (apply) c.status = Status::discharged;
    } else if (kind == "release") {
      if (c.status != Status::active && c.status != Status::presented && c.status != Status::handed_over && c.status != Status::cancelled) return "the commitment is closed";
      if (apply) {
        c.status = Status::released;
        if (work::Taking* t = taking_of(s, c.id)) t->ended = true;  // decision 0012
      }
    } else {
      if (c.status != Status::active && c.status != Status::presented) return "the commitment is closed";
      if (a.field("to").empty()) return "an assignment names the new creditor";
      if (apply) c.creditor = a.field("to");
    }
    return {};
  }
  if (kind == "cancel" && a.has("proposal") && !a.has("id") && !a.has("item")) {  // a proposal withdrawn by its author (decision 0016)
    const auto it = s.proposals.find(a.field("proposal"));
    if (it == s.proposals.end() || it->second.status != "open") return "there is no open proposal " + a.field("proposal");
    if (it->second.author != a.author && it->second.author != who && origin_of(s, a.author) != origin_of(s, it->second.author)) return "a proposal is withdrawn by its author";
    if (apply) {
      it->second.status = "withdrawn";
      if (!it->second.petition.empty())
        if (const auto item = s.items.find(it->second.petition); item != s.items.end() && item->second.status == "open") item->second.proposal.clear();
    }
    return {};
  }
  if (kind == "cancel") {
    const auto it = s.commitments.find(a.field("id"));
    if (it == s.commitments.end() || it->second.debtor != who || (it->second.status != Status::active && it->second.status != Status::conditional)) return "only the debtor cancels an open commitment";
    if (apply) {
      it->second.status = it->second.status == Status::conditional ? Status::withdrawn : Status::cancelled;
      if (work::Taking* t = taking_of(s, it->first)) t->ended = true;  // decision 0012
    }
    return {};
  }
  if (kind == "grant") {
    const std::string& id = a.field("id");
    if (id.empty() || s.grants.count(id)) return "the grant exists already";
    if (apply) s.grants[id] = Grant{who, a.field("to"), a.field("resource"), a.number("ceiling", 0), 0};
    return {};
  }
  if (kind == "use") {
    const auto it = s.grants.find(a.field("id"));
    if (it == s.grants.end()) return "there is no such grant";
    if (it->second.grantor != who) return "use is recorded by the keeper of the resource";
    const long long amount = a.number("amount", 0);
    if (it->second.used + amount > it->second.ceiling) return "the grant is exhausted";
    if (apply) it->second.used += amount;
    return {};
  }
  if (kind == "assess") {
    if (apply) s.assessments.push_back(Assessment{a.author, who, a.field("object"), a.field("criterion"), a.field("value")});
    return {};
  }
  if (kind == "claim") {
    const std::string& id = a.field("id");
    if (id.empty() || s.claims.count(id)) return "the claim exists already";
    if (apply) s.claims[id] = Claim{who, a.field("against"), rules.claims.has_route && !rules.claims.route.empty() ? "open" : "open, with no route declared", {}};
    return {};
  }
  if (kind == "answer") {
    const auto it = s.claims.find(a.field("id"));
    if (it == s.claims.end()) return "there is no such claim";
    if (rules.claims.route.empty() || (!s.member(a.author, rules.claims.route) && !s.member(who, rules.claims.route))) return "the author is not on the route of claims";
    // A body recuses any member who is a party to the claim, or answers for the party it is against (the design record, Section 8.3).
    for (const std::string& p : {a.author, who}) {
      const std::string& claimant = it->second.claimant;
      const std::string& against = it->second.against;
      if (p == claimant || p == against || (s.parties.has(p) && s.parties.has(against) && kernel::origin(s.parties, p) == kernel::origin(s.parties, against)))
        return "a party to the claim may not answer it";
    }
    if (apply) it->second.status = "answered", it->second.finding = a.field("finding");
    return {};
  }
  if (kind == "convert") {
    const auto k = rules.conversions.find(a.field("rule"));
    if (k == rules.conversions.end()) return "no rule in force declares this conversion";
    const std::string& whom = a.field("whom");
    if (!s.parties.has(whom)) return "the party converted is unknown";
    long long discharged = 0;
    for (const auto& [id, c] : s.commitments) discharged += c.debtor == whom && c.status == Status::discharged;
    if (discharged < k->second.at_least) return "the condition of the conversion does not hold";
    for (const auto& p : k->second.to_position)
      if (!constitutions::may_hold(rules, p, s.parties.at(whom).kind)) return "the conversion gives " + p + " to a kind of party that may not hold it";
    {
      std::vector<std::pair<std::string, std::string>> entering;
      for (const auto& p : k->second.to_position) entering.push_back({whom, p});
      if (const std::string why = constitutions::beyond_seats(s.positions, rules, entering); !why.empty()) return why;  // decision 0014
    }
    if (apply)
      for (const auto& p : k->second.to_position) s.positions[{whom, p}] = a.turn;
    return {};
  }
  if (kind == "propose") {
    const std::string& id = a.field("id");
    if (id.empty() || s.proposals.count(id)) return "the proposal exists already";
    std::string decision = a.field("decision");
    if (decision.empty()) {
      const auto level = rules.amendment.by_level.find(a.has("level") ? a.field("level") : "operational");
      if (level == rules.amendment.by_level.end()) return "no rule of amendment is declared at this level";
      decision = level->second;
    }
    if (!rules.aggregation.count(decision)) return "the proposal names a decision the constitution lacks";
    if (a.has("petition")) {  // a proposal that carries a petition, under its route's decision (decision 0011)
      const auto it = s.items.find(a.field("petition"));
      if (it == s.items.end() || it->second.type != "petition" || it->second.status != "open" || !it->second.proposal.empty())
        return "the proposal carries no open petition that awaits one";
      const auto q = petition_route(rules, it->second.kind);
      if (!q || petition_decision(rules, *q) != decision) return "the petition " + it->second.id + " is decided by " + (q ? petition_decision(rules, *q) : std::string("no route")) + ", not by " + decision;
    }
    // A dissolution (decision 0017): the group ends by its own decision, under its constitutional rule of amendment, with its reason.
    if (a.has("change.dissolve")) {
      std::size_t changes = 0;
      for (const auto& [k, v] : a.fields) changes += k.rfind("change.", 0) == 0;
      if (changes != 1) return "a dissolution is proposed by itself";
      if (a.field("change.dissolve").empty()) return "a dissolution states its reason";
      if (constitutions::decides_at(rules, decision) < 2) return "a group is dissolved under its constitutional rule of amendment, and " + decision + " is none";
    } else
    // A bill (decision 0016): a patch on the charter, judged when it is proposed as it will be when it is adopted.
    if (a.has("change.patch")) {
      std::size_t changes = 0;
      for (const auto& [k, v] : a.fields) changes += k.rfind("change.", 0) == 0;
      if (changes != 1) return "a patch amends the charter by itself: the proposal names no other change beside it";
      if (constitutions::decides_at(rules, decision) < 0) return "a patch is adopted by a rule of amendment, and " + decision + " amends nothing";
      constitutions::Amended am;
      if (const std::string why = bill_fault(s, a.field("change.patch"), decision, id, am); !why.empty()) return why;
    } else if (rules.amendment.parts_declared && rules.source.is_object() && constitutions::decides_at(rules, decision) >= 0) {
      // In a charter that declares the levels of its parts, the named changes are judged when proposed as they will be when adopted.
      std::map<std::string, std::string> change;
      for (const auto& [k, v] : a.fields)
        if (k.rfind("change.", 0) == 0) change[k.substr(7)] = v;
      if (!change.empty()) {
        Constitution next;
        constitutions::Change what;
        if (const std::string why = named_fault(s, change, decision, a.turn, next, what); !why.empty()) return why;
      }
    }
    if (apply) {
      Proposal p;
      p.id = id;
      p.decision = decision;
      p.author = a.author;
      p.opened = a.turn;
      p.title = a.field("title"), p.level = a.field("level");
      p.petition = a.field("petition");
      if (!p.petition.empty()) s.items[p.petition].proposal = id;
      for (const auto& [k, v] : a.fields)
        if (k.rfind("change.", 0) == 0) p.change[k.substr(7)] = v;
      s.proposals[id] = p;
    }
    return {};
  }
  if (kind == "vote") {
    const auto it = s.proposals.find(a.field("id"));
    if (it == s.proposals.end() || it->second.status != "open") return "there is no open proposal";
    const auto d = rules.aggregation.find(it->second.decision);
    if (d == rules.aggregation.end() || (!s.member(a.author, d->second.body) && !s.member(who, d->second.body))) return "the author is not a member of the body that decides";
    if (const long long end = lapses_after(rules, it->second); end >= 0 && a.turn > end) return "the proposal lapsed after turn " + std::to_string(end);  // decision 0016
    if (apply) {
      Proposal& p = it->second;
      p.bearers[a.author] = who;
      // Decision 0019: an abstention counts toward a quorum and in no share; a ballot of a decision attested by an office is kept as
      // written, for the teller that counts it.
      if (!d->second.attested_by.empty()) p.cast[a.author] = a.field("value");
      else if (a.field("value") == "abstain") p.abstained.insert(a.author), p.votes.erase(a.author);
      else p.votes[a.author] = a.field("value") == "yes", p.abstained.erase(a.author);
    }
    return {};
  }
  if (kind == "amend") {
    const auto it = s.proposals.find(a.field("id"));
    if (it == s.proposals.end() || it->second.status != "open") return "there is no open proposal";
    bool amending = false;
    for (const auto& [level, decision] : rules.amendment.by_level) amending = amending || decision == it->second.decision;
    if (!amending) return "the proposal is decided by " + it->second.decision + ", which amends nothing";
    if (const std::string why = decidable(s, it->second, a.turn); !why.empty()) return why;
    Constitution next = rules;
    // A bill's patch is judged again on the charter now in force (decision 0016); the named changes are applied as before.
    const bool by_patch = it->second.change.count("patch") > 0;
    const bool dissolving = it->second.change.count("dissolve") > 0;  // decision 0017
    constitutions::Amended am;
    constitutions::Change what;
    if (dissolving) {
      if (constitutions::decides_at(rules, it->second.decision) < 2) return "a group is dissolved under its constitutional rule of amendment";
    } else if (by_patch) {
      if (it->second.change.size() != 1) return "a patch amends the charter by itself: the proposal names no other change beside it";
      if (const std::string why = bill_fault(s, it->second.change.at("patch"), it->second.decision, it->first, am); !why.empty()) return why;
      next = am.next;
    } else if (const std::string why = named_fault(s, it->second.change, it->second.decision, a.turn, next, what); !why.empty())
      return why;
    if (apply) {
      // The enactment, with the count under which it passed, read under the rules in force before it (decision 0016).
      Enactment e;
      const Proposal& adopted = it->second;
      e.number = static_cast<long long>(s.enactments.size()) + 1, e.turn = a.turn, e.place = s.acts.size();
      e.proposal = adopted.id, e.title = adopted.title, e.decision = adopted.decision, e.by = a.author, e.by_patch = by_patch;
      if (by_patch) e.level = am.level, e.parts = am.parts, e.change = adopted.change.at("patch");
      else {
        for (const auto& level : constitutions::levels())
          if (const auto l = rules.amendment.by_level.find(level); e.level.empty() && l != rules.amendment.by_level.end() && l->second == adopted.decision) e.level = level;
        if (constitutions::level_rank(adopted.level) >= 0 && rules.amendment.by_level.count(adopted.level) && rules.amendment.by_level.at(adopted.level) == adopted.decision) e.level = adopted.level;
        for (const auto& [k, v] : adopted.change) e.change += (e.change.empty() ? "" : "\n") + k + "=" + v;
        e.parts = what.parts;
        if (dissolving) e.level = "constitutional", e.parts = {"dissolution"};
      }
      if (const auto d = rules.aggregation.find(adopted.decision); d != rules.aggregation.end()) {
        const auto unit = procedures::unit_named(d->second.count_by);
        const auto rule = procedures::read_rule(d->second.rule);
        if (unit && rule) {
          const procedures::Tally tally = procedures::decide(s.parties, adopted.ballots(), *unit, *rule, d->second.weights);
          e.favour = tally.count.favour.str(), e.total = tally.count.total.str(), e.counted = tally.count.counted;
        }
        if (!d->second.attested_by.empty()) e.favour = adopted.attested, e.total = adopted.tally, e.counted = static_cast<long long>(adopted.cast.size());  // decision 0019
      }
      s.rules = std::move(next);
      e.charter = charter_digest(s.rules);
      s.enactments.push_back(std::move(e));
      if (dissolving) s.ended = a.turn, s.ended_reason = it->second.change.at("dissolve");
      // What the amended charter declares of its holdings takes effect: a holding newly declared is held from now, and one already held
      // takes its declared keeper, review and visibility (decision 0016).
      if (by_patch)
        for (auto [hid, h] : s.rules.holdings.holdings) {
          const auto held = s.holdings.find(hid);
          if (held == s.holdings.end()) {
            h.since = a.turn;
            s.holdings[hid] = h;
          } else {
            holdings::Holding& x = held->second;
            x.custodian = h.custodian, x.office = h.office, x.review = h.review, x.verdicts = h.verdicts, x.checks_on = h.checks_on, x.visibility = h.visibility;
          }
        }
      Proposal& p = s.proposals[a.field("id")];
      p.status = "adopted";
      if (!p.petition.empty()) {  // the petition it carries is adopted with it (decision 0011)
        Item& item = s.items[p.petition];
        item.status = "adopted", item.closed = a.turn, item.closed_by = a.author;
      }
    }
    return {};
  }
  return "the kind of act has no effect defined";
}

// Whether the constitution declares trigger rules the fold settles (the base's are applied by the ground itself).
inline bool has_triggers(const Constitution& c) {
  for (const auto& g : constitutions::triggers(c))  // the taxonomy's, and those a position's term is shorthand for (decision 0014)
    if (!g.by_ground) return true;
  return false;
}

// The effects by law of the trigger rules in force as the turns pass to `turn` (Definition 34): an active commitment of the matter
// named lapses, handed over, once more turns than declared have passed its due; a position held for more turns than declared ends.
// A function of the state, the rules and the turn alone; "overdue" is a mark read where it is needed (commitments::overdue).
inline void settle(State& s, long long turn) {
  for (const auto& g : constitutions::triggers(s.rules)) {
    if (g.by_ground) continue;
    if (g.then == "lapse")
      for (auto& [id, c] : s.commitments)
        if (c.status == Status::active && c.due > 0 && turn > c.due + g.past_due_by && (g.matter.empty() || c.matter == g.matter)) c.status = Status::handed_over, s.lapsed.insert(id);
    if (g.then == "end position") {
      // Holdover (decision 0018): where the position declares it and no holder within term remains, the holders past their term stay.
      const auto b = s.rules.boundary.find(g.position);
      bool stay = b != s.rules.boundary.end() && b->second.holdover;
      if (stay)
        for (const auto& [key, since] : s.positions) stay = stay && !(key.second == g.position && turn <= since + g.held_for);
      if (!stay)
        for (auto it = s.positions.begin(); it != s.positions.end();) {
          if (it->first.second == g.position && turn > it->second + g.held_for) it = s.positions.erase(it);
          else ++it;
        }
    }
  }
}

// What an act declares before its author's authority is judged (decision 0009): the parties a founding or a presentation declares, and
// the links of a presented passport's chain, entered on trial and withdrawn when the act is refused, so that a refused act changes
// nothing (invariant 5).
struct Staged {
  std::vector<std::string> added_parties, added_mandates;  // what was not known before, withdrawn on a refusal
  std::vector<std::string> declared;                       // every party the act declares, known before or not
  std::string holder, digest;                              // a presentation's holder and the digest of its passport
};

inline void unstage(State& s, const Staged& st) {
  for (const auto& id : st.added_mandates) s.mandates.erase(id), s.foreign.erase(id);
  for (const auto& id : st.added_parties) s.parties.erase(id);
}

inline std::string stage_party(State& s, Staged& st, const kernel::Party& p) {
  const bool known = s.parties.has(p.id);
  if (const std::string why = s.parties.declare(p); !why.empty()) return why;
  if (!known) st.added_parties.push_back(p.id);
  st.declared.push_back(p.id);
  return {};
}

// A founding may name the community ("community") and declare its parties ("parties": [{"id", "kind", "controller", "provider"}]),
// so that the record holds them and no registry beside it is needed.
inline std::string stage_founding(State& s, const Act& a, Staged& st) {
  if (a.has("community") && a.field("community").empty()) return "a founding that names its community names it";
  if (!a.has("parties")) return {};
  symploke::jsonld::Json doc;
  try {
    doc = symploke::jsonld::parse(a.field("parties"));
  } catch (const std::exception& e) {
    return std::string("the parties a founding declares are not JSON: ") + e.what();
  }
  if (!doc.is_array()) return "the parties a founding declares are a list";
  for (const auto& x : doc.items) {
    const auto* id = x.get("id");
    const auto* kind = x.get("kind");
    const auto k = kind && kind->is_string() ? kernel::kind_named(kind->text) : std::nullopt;
    if (!id || !id->is_string() || !k) return "each party a founding declares has an identifier and a kind: person, organisation, operative or community";
    kernel::Party p{id->text, *k, {}, {}};
    if (const auto* c = x.get("controller"); c && c->is_string()) p.controller = c->text;
    if (const auto* v = x.get("provider"); v && v->is_string()) p.provider = v->text;
    if (const std::string why = stage_party(s, st, p); !why.empty()) return why;
  }
  return {};
}

// A presentation (Definition 41 of the theory note): the passport in the act's field "passport" read and verified against what the
// host's own record knows (the heads its office of status reported, the notaries it recognises at the level of evidence), accepted as
// the constitution's part "passports" declares, its holder and principal declared, and its chain's links registered as mandates of
// another community, each to stand as its home is next reported.
inline std::string stage_presentation(State& s, const Act& a, Staged& st) {
  const auto& px = s.rules.passports;
  if (!px.declared) return "this community admits no passports: its constitution declares none";
  const auto read = passports::read_passport(a.field("passport"));
  if (!read.read) return "the passport does not read: " + read.faults.front();
  const passports::Passport& p = read.passport;
  const Mandate& m = p.mandate();
  if (a.author != p.holder.id) return "a passport is presented by its holder, " + p.holder.id;
  if (a.mandate != m.id) return "a presentation is made under the passport's own mandate, " + m.id;
  if (a.when.empty() && (!m.since.empty() || !m.until.empty())) return "a presentation names its instant, since the passport's term is stated in instants";
  passports::Trust both, witnessed, lineage;
  // A notary can verify a witness it entered itself, including one made at an earlier head.
  // Recompute each named prefix from the host's admitted journal. The passport verifier still checks inclusion.
  std::map<std::size_t, passports::Digest> own_roots;
  for (const auto& witness : p.witnesses) {
    const auto& at = witness.at;
    if (witness.notary != s.community || at.community != s.community || at.size == 0 || at.size > s.journal.entries.size()) continue;
    auto [it, unseen] = own_roots.try_emplace(at.size);
    if (unseen) {
      std::vector<std::string> prefix;
      prefix.reserve(at.size);
      for (std::size_t i = 0; i < at.size; ++i) prefix.push_back(passports::leaf(s.journal.entries[i]));
      it->second = archeion::fixity::merkle_root(prefix);
    }
    if (it->second == at.root) both.notaries.push_back(at), witnessed.notaries.push_back(at);
  }
  // A group formed within others that accepts passports from upstream takes the groups of its upstream chain as notaries from its
  // birth: it exists by their word, and what they witnessed it accepts, at the heads of theirs that its own record knows (decision 0017).
  const bool from_upstream = px.accepted_from == "upstream";
  auto above = [&](const std::string& community) { return std::find(s.origin.lineage.begin(), s.origin.lineage.end(), community) != s.origin.lineage.end(); };
  for (const auto& [community, known] : s.heads) {
    for (const auto& h : known) both.homes.push_back(h);
    const bool recognised = level_rank(recognition(s, community)) >= level_rank("evidence");
    const bool upstream = from_upstream && above(community);
    if (recognised || upstream)
      for (const auto& h : known) both.notaries.push_back(h);
    if (recognised)
      for (const auto& h : known) witnessed.notaries.push_back(h);
    if (upstream)
      for (const auto& h : known) lineage.notaries.push_back(h);
  }
  const passports::Presentation shown{a.when, s.community, {}, s.origin.lineage};
  if (const auto v = passports::verify(p, both, shown); !v.holds()) return "the passport does not hold here: " + v.reason;
  if (px.accepted_from == "witnessed" && !passports::verify(p, witnessed, shown).holds())
    return "this community accepts a passport whose head a notary it recognises at the level of evidence witnessed, and no such notary witnessed this one's";
  if (px.accepted_from == "recognised" && level_rank(recognition(s, p.home)) < level_rank("evidence"))
    return "this community accepts passports from issuers it recognises at the level of evidence, and it does not so recognise " + p.home;
  if (px.accepted_from == "named" && std::find(px.named.begin(), px.named.end(), p.home) == px.named.end()) return "this community does not accept passports issued by " + p.home;
  if (from_upstream && !s.origin.homes.count(p.home) && !above(p.home) && level_rank(recognition(s, p.home)) < level_rank("evidence") &&
      !passports::verify(p, lineage, shown).holds())  // decision 0017
    return "this group accepts passports from the issuers whose heads its founding declared, from the groups it was formed within and those whose head one of them witnessed, and "
           "from those it recognises at the level of evidence; " + p.home + " is none of these";
  for (const auto& r : px.require) {
    if (r == "provider" && p.holder.provider.empty()) return "this community requires a passport to declare its holder's provider";
    if (r == "model" && p.model.empty()) return "this community requires a passport to declare its holder's model";
  }
  for (const auto& l : p.chain)
    if (const auto f = s.foreign.find(l.act.grant->id); f != s.foreign.end() && (f->second.status == "revoked" || f->second.status == "suspended"))
      return "the mandate " + f->first + " stands " + f->second.status + " here, as its home was last reported";
  kernel::Party principal{p.principal.id, p.principal.kind, {}, {}};
  if (const std::string why = stage_party(s, st, principal); !why.empty()) return why;
  if (p.holder.kind == Kind::operative && p.holder.controller != p.principal.id && !s.parties.has(p.holder.controller))
    return "the holder's controller, " + p.holder.controller + ", is not known here: its own passport is presented first";
  if (const std::string why = stage_party(s, st, p.holder); !why.empty()) return why;
  for (const auto& l : p.chain) {
    const Mandate& g = *l.act.grant;
    if (const auto known = s.mandates.find(g.id); known != s.mandates.end()) {
      Act x, y;
      x.grant = known->second, y.grant = g;
      if (!s.foreign.count(g.id) || acts::envelope(x) != acts::envelope(y)) return "the mandate " + g.id + " is known here otherwise";
      continue;
    }
    s.mandates[g.id] = g;
    s.foreign[g.id] = State::Foreign{p.home, "presented", a.turn, -1};
    st.added_mandates.push_back(g.id);
  }
  st.holder = p.holder.id, st.digest = archeion::fixity::sha256_hex(a.field("passport"));
  return {};
}

// Withdraws what an act staged unless it is kept.
struct Unstage {
  State& s;
  const Staged& st;
  bool keep = false;
  ~Unstage() {
    if (!keep) unstage(s, st);
  }
};

// One act put to the rules on a state already settled to its turn.
inline Outcome admit(State& s, const Act& a) {
  // An act of a declared kind is read as an act of the kind of the ground it reduces to; the act is kept as written (decision 0008).
  const behaviour::Reduced red = behaviour::reduce(s.rules.behaviour, a);
  if (!red.ok) return {false, red.reason};
  const Act& r = red.act;
  if (a.body.find('\x1f') != std::string::npos) return {false, "the body holds the unit separator"};
  if (a.has("episode") && !holdings::is_digest(a.field("episode"))) return {false, "an act names the episode of conduct that constituted it by its SHA-256 digest"};
  const std::string when = instant(a);
  if (!s.journal.entries.empty() && when < s.journal.entries.back().when) return {false, "the act is earlier than the last in the chronicle"};
  // A group that has ended admits only what winds it up (decision 0017).
  if (ended(s, a.turn) && !winds_up(r.kind)) return {false, "the group ended at turn " + std::to_string(ended_at(s)) + ": its record admits only what winds it up"};
  // What a founding or a presentation declares is staged first, and withdrawn if the act is refused (decision 0009).
  Staged staged;
  Unstage guard{s, staged};
  if (r.kind == "found")
    if (const std::string why = stage_founding(s, r, staged); !why.empty()) return {false, why};
  // The office of status may declare parties that the node hosting the record knows (decision 0017), as a founding declares them, so
  // that a person or a group that was no founder may enter; an operative enters by its passport.
  if (r.kind == "report" && r.has("parties")) {
    const auto& px = s.rules.passports;
    if (!px.declared || !s.parties.has(a.author) || !reports_status(s, a.author, bearer(s, a)))
      return {false, "parties are declared by a founding, by a presentation, or by a report of the office of status"};
    if (const std::string why = stage_founding(s, r, staged); !why.empty()) return {false, why};
  }
  if (r.kind == "present")
    if (const std::string why = stage_presentation(s, r, staged); !why.empty()) return {false, why};
  std::vector<std::string> kinds;
  for (const auto& [d, at] : red.levels) kinds.push_back(d->counts_as);
  if (const std::string why = authority(s, a, kinds); !why.empty()) return {false, why};
  const std::string who = bearer(s, a);
  if (const std::string why = permitted(s, r, who); !why.empty()) return {false, why};
  for (const auto& [d, at] : red.levels) {
    if (const std::string why = permitted(s, at, who); !why.empty()) return {false, why};
    behaviour::Features f = behaviour::features_of(at);
    f.holds = [&](const std::string& p) { return s.holds(a.author, p) || s.holds(who, p); };
    for (const auto& w : d->valid_when)
      if (!behaviour::holds(w, f)) return {false, "the act does not meet a condition of " + d->kind + ": " + w.text};
  }
  if (const std::string why = effect(s, r, who, false); !why.empty()) return {false, why};
  // Charges are made under the act's own mandate, against every link to the root, and within the mandate's slice; what an access
  // draws from a metered holding under a mandate is charged so too (G4).
  std::vector<acts::Charge> charges = a.charges;
  if (const auto c = drawn(s, r)) charges.push_back(*c);
  std::map<std::pair<std::string, std::string>, long long> extra;  // (mandate, resource) -> charged by this act
  // A reserving mandate's ceilings are charged, when it is issued, against the links a charge under its parent reaches (decision 0007;
  // Proposition 12): issued one for each host under one root, the ceilings of its children never pass the root's.
  if (r.kind == "mandate" && r.grant && r.grant->reserves)
    for (const auto& [resource, ceiling] : r.grant->allowance)
      for (const Mandate* link : mandates::reserved_against(s.mandates, *r.grant)) {
        const auto top = link->allowance.find(resource);
        long long& pending = extra[{link->id, resource}];
        const auto u = s.used.find(link->id);
        const long long used = u == s.used.end() || !u->second.count(resource) ? 0 : u->second.at(resource);
        if (top == link->allowance.end() || used + pending + ceiling > top->second)
          return {false, "the allowance of " + resource + " under " + link->id + " has no room for the ceiling " + r.grant->id + " reserves"};
        pending += ceiling;
      }
  for (const acts::Charge& c : charges) {
    if (c.mandate.empty() || c.mandate != a.mandate) return {false, "a charge is made under the act's own mandate"};
    if (c.amount < 0) return {false, "a charge is never negative"};
    const Mandate& own = s.mandates.at(c.mandate);
    long long in_act = 0;
    for (const acts::Charge& d : charges) in_act += d.resource == c.resource ? d.amount : 0;
    if (const auto sl = own.slice.find(c.resource); sl != own.slice.end() && in_act > sl->second)
      return {false, "the charge of " + c.resource + " exceeds the slice of " + c.mandate};
    // Under a mandate of another community's chain, what is charged between two reports of its status is at most its slice, so that a
    // revocation at its home costs this community at most one slice (Proposition 3; decision 0009).
    if (s.foreign.count(c.mandate))
      if (const auto sl = own.slice.find(c.resource); sl != own.slice.end()) {
        const auto w = s.window.find(c.mandate);
        const long long since = w == s.window.end() || !w->second.count(c.resource) ? 0 : w->second.at(c.resource);
        if (since + in_act > sl->second) return {false, "the charge of " + c.resource + " under " + c.mandate + " would pass its slice before its status is next reported"};
      }
    for (const Mandate* link : mandates::charged_links(s.mandates, c.mandate)) {  // the whole chain unless a link of it reserves
      const auto ceiling = link->allowance.find(c.resource);
      long long& pending = extra[{link->id, c.resource}];
      const auto u = s.used.find(link->id);
      const long long used = u == s.used.end() || !u->second.count(c.resource) ? 0 : u->second.at(c.resource);
      if (ceiling == link->allowance.end() || used + pending + c.amount > ceiling->second)
        return {false, "the allowance of " + c.resource + " under " + link->id + " is exhausted"};
      pending += c.amount;
    }
  }
  effect(s, r, who, true);
  // A caretaker's holding ends when the position is held by another, or when the caretaker has left it (decision 0018).
  for (auto it = s.caretakers.begin(); it != s.caretakers.end();) {
    bool other = !s.positions.count(*it);
    for (const auto& [key, since] : s.positions) other = other || (key.second == it->second && key.first != it->first && !s.caretakers.count(key));
    if (other) s.positions.erase(*it), it = s.caretakers.erase(it);
    else ++it;
  }
  for (const auto& [key, amount] : extra) s.used[key.first][key.second] += amount;
  for (const acts::Charge& c : charges)
    if (s.foreign.count(c.mandate)) s.window[c.mandate][c.resource] += c.amount;
  // What the act declared is kept (decision 0009).
  guard.keep = true;
  for (const auto& id : staged.declared) s.declared.insert(id);
  if (r.kind == "found" && r.has("community")) s.community = r.field("community"), s.community_declared = true;
  if (r.kind == "present") s.presented[staged.holder] = staged.digest;
  s.journal.append(archeion::fixity::Entry{when, a.author, a.kind, acts::envelope(a), a.body, {}});
  s.acts.push_back(a);
  s.readings.push_back(r);
  return {true, "admitted"};
}

}  // namespace detail

// Who answers an item, and whether a party may (decision 0011), for the views.
using detail::Answerer;
using detail::answerer_of;
using detail::may_answer;
// The provider an act's reading reaches (decision 0013), for the views.
using detail::reach_of;

// ---- Stalls (decision 0018) ---------------------------------------------------------------------------------------------------------

using detail::Stall;
using detail::enterable;
using detail::remedy;

// What waits, at a turn, for a power that no party now has: an office the charter relies on that is vacant with no one acting for it;
// a body that takes a decision and has no member; an open item no one may answer; a passed proposal no one may adopt. Each with how it may be restored. A group with no stall can carry every open matter forward by
// acts its parties may make.
inline std::vector<Stall> stalls(const State& s, long long turn = -1) {
  if (turn < 0) turn = reading_turn(s);
  std::vector<Stall> out;
  const Constitution& c = s.rules;
  // The offices the charter relies on, each with what relies on it.
  std::map<std::string, std::string> offices;
  auto office = [&](const std::string& position, const std::string& use) {
    if (!position.empty() && c.positions.count(position) && !offices.count(position)) offices[position] = use;
  };
  if (c.formation.declared) {
    office(c.formation.registrar, "keeps the register of groups formed within");
    for (const auto& [kind, r] : c.formation.kinds)
      if (r.by == "office") office(r.office, "decides petitions to form groups of kind " + kind);
  }
  if (c.passports.declared) office(c.passports.status_by, "reports the heads and statuses of other groups");
  for (const auto& [name, b] : c.boundary) {
    if (b.entry.mode == "assigned") office(b.entry.office, "assigns the position " + name);
    if (b.exit == "by the office") office(b.exit_office, "ends the position " + name);
  }
  for (const auto& [id, h] : s.holdings)
    if (h.office && !h.withdrawn) office(h.custodian, "keeps the holding " + id);
  for (const auto& [name, k] : c.work.kinds) {
    office(k.checked_by, "checks deliveries of " + name), office(k.accepted_by, "accepts work of kind " + name);
    for (const auto& p : k.posted_by) office(p, "posts work of kind " + name);
  }
  for (const auto& [kind, q] : c.routes.petitions)
    if (q.by == "carried") office(q.carrier, "carries petitions of kind " + kind);
  for (const auto& [position, use] : offices)
    if (!s.filled(position)) out.push_back({"office", position, "the office " + position + ", which " + use + ", is vacant and no one acts for it", remedy(s, position)});
  // The bodies that take decisions.
  std::set<std::string> bodies;
  for (const auto& [name, d] : c.aggregation)
    if (!d.body.empty() && bodies.insert(d.body).second && !detail::body_has_member(s, d.body)) {
      std::string how;
      if (const auto b = c.bodies.find(d.body); b != c.bodies.end())
        for (const auto& p : b->second.of) how += (how.empty() ? "" : "; ") + p + ": " + remedy(s, p);
      out.push_back({"body", d.body, "the body " + d.body + ", which takes the decision " + name + ", has no member", how.empty() ? std::string("the charter gives it no positions") : how});
    }
  // The parties that could act: every party that holds or acts in a position, with the party that answers for it.
  std::vector<std::pair<std::string, std::string>> actors;
  for (const auto& [id, party] : s.parties.all()) actors.push_back({id, origin_of(s, id)});
  // Open items no one may answer.
  for (const auto& [id, item] : s.items) {
    if (item.status != "open" && item.status != "review") continue;
    detail::Answerer w = detail::answerer_of(s, item);
    if (item.type == "formation") {
      const auto p = s.petitions.find(id);
      const auto r = p == s.petitions.end() ? c.formation.kinds.end() : c.formation.kinds.find(p->second.kind);
      if (r == c.formation.kinds.end()) continue;
      if (item.status == "review") w = {c.formation.review, {}};
      else if (r->second.by == "rule") continue;  // decided by the record: it waits for consents, which its founders give
      else if (r->second.by == "office") w = {{}, r->second.office.empty() ? c.formation.registrar : r->second.office};
      else if (const auto d = c.aggregation.find(r->second.decision); d != c.aggregation.end()) w = {d->second.body, {}};
    } else if (item.status != "open")
      continue;
    if (w.body.empty() && w.office.empty()) continue;  // decided by rule, or by a draw
    bool someone = false;
    for (const auto& [party, bearer] : actors) {
      const bool on = (!w.body.empty() && (s.member(party, w.body) || s.member(bearer, w.body))) || (!w.office.empty() && (s.holds(party, w.office) || s.holds(bearer, w.office)));
      if (!on) continue;
      bool side = party == item.author || party == item.bearer || bearer == item.bearer || origin_of(s, party) == origin_of(s, item.bearer);
      if (const auto p = s.petitions.find(id); p != s.petitions.end())
        for (const auto& founder : founders(p->second)) side = side || party == founder || origin_of(s, party) == origin_of(s, founder);
      someone = someone || !side;
    }
    if (!someone) {
      const std::string who = w.body.empty() ? "the office " + w.office : "the body " + w.body;
      const std::string review = item.type == "formation" ? c.formation.review : route_of(c, item.type).review;
      const std::string silence = item.type == "formation" ? c.formation.silence : route_of(c, item.type).silence;
      out.push_back({"item", id, "the " + item.type + " " + id + " awaits " + who + ", and no one who may answer it is there apart from its own parties",
                     silence == "review" && !review.empty() ? "past its term the review body " + review + " answers in its place"
                                                            : w.office.empty() ? std::string("a member who is no party to it enters the body") : remedy(s, w.office)});
    }
  }
  // Passed proposals no one may adopt.
  if (constitutions::mentions(c, "amend")) {
    bool adopter = constitutions::permits(c, "anyone", "amend");
    for (const auto& [position, kinds] : c.positions) adopter = adopter || (constitutions::permits(c, position, "amend") && s.filled(position));
    if (!adopter)
      for (const auto& [id, p] : s.proposals)
        if (p.status == "open" && constitutions::decides_at(c, p.decision) >= 0 && detail::decidable(s, p, turn).empty())
          out.push_back({"proposal", id, "the proposal " + id + " has passed and no position that may adopt it is filled", "a position that may amend is filled"});
  }
  return out;
}


// Advances the state by one act, or refuses it with the reason and changes nothing. Where the constitution declares trigger rules, the
// state is first settled to the act's turn, and the settlement is kept only with the act: an institutional effect arises only by an
// admitted act or a declared rule over the record and its turns (invariant G9, Proposition 16), so that a replay settles alike.
//
// Settlement changes only the positions, the commitments and the set of lapsed commitments (detail::settle), and a refused act leaves the
// state as it found it (invariant 5), so those three parts are kept aside and restored on a refusal; the state is not copied whole, so a
// constitution with terms (decision 0014) does not make each step cost the length of the record.
inline Outcome step(State& s, const Act& a) {
  if (!detail::has_triggers(s.rules)) return detail::admit(s, a);
  auto positions = s.positions;
  auto commitments = s.commitments;
  auto lapsed = s.lapsed;
  detail::settle(s, a.turn);
  const Outcome o = detail::admit(s, a);
  if (!o.admitted) s.positions = std::move(positions), s.commitments = std::move(commitments), s.lapsed = std::move(lapsed);
  return o;
}

// The state as the trigger rules in force leave it at a turn, for views between acts (a briefing, a profile); the state itself is
// unchanged. A copy made for a turn later than the last act's is read at that turn (`reading_turn`): what is ripe, overdue, lapsed, held
// over or ended is told as of it, though no act has yet arrived there.
inline State settled(const State& s, long long turn) {
  State out = s;
  if (detail::has_triggers(s.rules)) detail::settle(out, turn);
  if (turn > reading_turn(s)) out.read_at = turn;
  return out;
}

// The digest of everything the fold computes; the journal and the bodies are left out.
inline std::string relational_digest(const State& s) {
  using acts::detail::put;
  std::string t;
  for (const auto& [k, turn] : s.positions) put(t, "position", k.first + "\x1e" + k.second + "\x1e" + std::to_string(turn));
  for (const auto& [id, m] : s.mandates) put(t, "mandate", id);
  for (const auto& id : s.revoked) put(t, "revoked", id);
  for (const auto& [id, c] : s.commitments)
    put(t, "commitment", id + "\x1e" + c.debtor + "\x1e" + c.creditor + "\x1e" + c.matter + "\x1e" + c.unit + "\x1e" + std::to_string(c.amount) + "\x1e" +
                             std::to_string(c.due) + "\x1e" + std::string(commitments::word(c.status)) + "\x1e" + c.artefact + "\x1e" + c.by);
  for (const auto& [id, g] : s.grants) put(t, "grant", id + "\x1e" + g.grantor + "\x1e" + g.holder + "\x1e" + g.resource + "\x1e" + std::to_string(g.ceiling) + "\x1e" + std::to_string(g.used));
  for (const auto& [id, c] : s.claims) put(t, "claim", id + "\x1e" + c.claimant + "\x1e" + c.against + "\x1e" + c.status + "\x1e" + c.finding);
  for (const auto& [id, p] : s.proposals) {
    std::string v = id + "\x1e" + p.decision + "\x1e" + std::to_string(p.opened) + "\x1e" + p.status;
    for (const auto& [k, x] : p.change) v += "\x1e" + k + "=" + x;
    for (const auto& b : p.ballots()) v += "\x1e" + b.voter + "@" + b.bearer + (b.yes ? "+" : "-");
    put(t, "proposal", v);
  }
  for (const auto& x : s.assessments) put(t, "assessment", x.by + "\x1e" + x.bearer + "\x1e" + x.object + "\x1e" + x.criterion + "\x1e" + x.value);
  for (const auto& [id, m] : s.used)
    for (const auto& [r, n] : m) put(t, "used", id + "\x1e" + r + "\x1e" + std::to_string(n));
  for (const auto& [name, k] : s.rules.conversions) put(t, "conversion", name + "\x1e" + std::to_string(k.at_least) + "\x1e" + k.decided_by);
  for (const auto& [name, d] : s.rules.aggregation) {
    std::string v = name + "\x1e" + d.rule + "\x1e" + d.count_by;
    for (const auto& [member, w] : d.weights) v += "\x1e" + member + "=" + w.str();  // decision 0013, only when declared
    put(t, "decision", v);
  }
  for (const auto& [name, b] : s.rules.boundary) put(t, "entry", name + "\x1e" + b.entry.mode);
  // What decision 0014 adds, only when present: a position's term and a body's seats; the order and the external data are read by no fold.
  for (const auto& [name, b] : s.rules.boundary)
    if (b.term > 0) put(t, "term", name + "\x1e" + std::to_string(b.term));
  for (const auto& [name, b] : s.rules.bodies)
    if (b.seats > 0) put(t, "seats", name + "\x1e" + std::to_string(b.seats));
  for (const auto& [id, h] : s.holdings)
    put(t, "holding", id + "\x1e" + h.kind + "\x1e" + h.unit + "\x1e" + std::to_string(h.quantity) + "\x1e" + h.custodian + "\x1e" + (h.office ? "office" : "party") + "\x1e" +
                          h.within + "\x1e" + h.provenance.digest + "\x1e" + h.depositor + "\x1e" + (h.pending ? "pending" : "") + "\x1e" + h.checked_by + "\x1e" +
                          (h.withdrawn ? "withdrawn" : "") + "\x1e" + std::to_string(h.versions.size()) + "\x1e" + holdings::text(h.visibility));
  for (const Access& x : s.accesses)
    put(t, "access", std::to_string(x.turn) + "\x1e" + x.author + "\x1e" + x.bearer + "\x1e" + x.holding + "\x1e" + x.aim + "\x1e" + std::to_string(x.amount) + "\x1e" +
                         x.purpose + "\x1e" + x.norm + "\x1e" + x.to + "\x1e" + std::to_string(x.until) + "\x1e" + x.transmit + (x.reached.empty() ? std::string() : "\x1e" + x.reached));
  // What decision 0008 adds, written only when present, so that every older state keeps its digest.
  if (s.rules.behaviour_declared) put(t, "behaviour", behaviour::canonical(s.rules.behaviour_written));
  for (const auto& id : s.lapsed) put(t, "lapsed", id);
  // What decision 0009 adds, likewise only when present.
  if (s.community_declared) put(t, "community", s.community);
  for (const auto& id : s.declared)
    if (s.parties.has(id)) {
      const auto& p = s.parties.at(id);
      put(t, "declared", id + "\x1e" + std::string(kernel::word(p.kind)) + "\x1e" + p.controller + "\x1e" + p.provider);
    }
  for (const auto& [of, level] : s.recognitions) put(t, "recognition", of + "\x1e" + level);
  for (const auto& [k, level] : s.recognised_for) put(t, "recognition", k.first + "\x1e" + k.second + "\x1e" + level);
  for (const auto& [c, known] : s.heads)
    for (const auto& h : known) put(t, "head", c + "\x1e" + std::to_string(h.size) + "\x1e" + archeion::fixity::hex(h.root));
  for (const auto& [id, f] : s.foreign) put(t, "foreign", id + "\x1e" + f.home + "\x1e" + f.status + "\x1e" + std::to_string(f.since) + "\x1e" + std::to_string(f.reported));
  for (const auto& [id, m] : s.window)
    for (const auto& [r, n] : m) put(t, "window", id + "\x1e" + r + "\x1e" + std::to_string(n));
  for (const auto& [h, d] : s.presented) put(t, "presented", h + "\x1e" + d);
  // What decision 0012 adds, likewise only when present.
  for (const auto& [id, i] : s.work_items) {
    std::string v = id + "\x1e" + i.kind + "\x1e" + i.poster + "\x1e" + i.spec + "\x1e" + i.matter + "\x1e" + i.of + "\x1e" + std::to_string(i.posted) + "\x1e" +
                    std::to_string(i.due) + "\x1e" + (i.withdrawn ? "withdrawn" : "");
    for (const auto& e : i.eligible) v += "\x1e" "eligible " + e;
    for (const auto& x : i.takings)
      v += "\x1e" "taking " + x.commitment + " " + x.taker + " " + x.bearer + " " + std::to_string(x.since) + (x.ended ? " ended" : "") + (x.accepted ? " accepted " + std::to_string(x.accepted_at) : "");
    for (const auto& x : i.deliveries) v += "\x1e" "delivery " + x.commitment + " " + x.artefact + " " + x.by + " " + std::to_string(x.turn) + " " + x.check;
    for (const auto& x : i.reviews) v += "\x1e" "review " + x.by + " " + x.verdict + " " + std::to_string(x.turn) + " " + std::to_string(x.delivery);
    put(t, "work", v);
  }
  for (const auto& [c, id] : s.work_of) put(t, "work of", c + "\x1e" + id);
  // What decision 0011 adds, likewise only when present.
  for (const auto& [id, i] : s.items)
    put(t, "item", id + "\x1e" + i.type + "\x1e" + i.author + "\x1e" + i.bearer + "\x1e" + std::to_string(i.opened) + "\x1e" + std::to_string(i.place) + "\x1e" + std::to_string(i.due) + "\x1e" + i.status + "\x1e" +
                       i.position + "\x1e" + i.about + "\x1e" + i.subject + "\x1e" + i.kind + "\x1e" + i.reviews + "\x1e" + i.deposit + "\x1e" + i.proposal + "\x1e" +
                       std::to_string(i.closed) + "\x1e" + i.closed_by + "\x1e" + i.finding);
  for (const auto& [id, r] : s.rulings)
    put(t, "ruling", id + "\x1e" + r.subject + "\x1e" + r.reading + "\x1e" + r.by + "\x1e" + r.overrules + "\x1e" + r.overruled_by + "\x1e" + std::to_string(r.turn) + "\x1e" +
                         (r.in_force ? "in force" : "overruled"));
  for (const auto& [id, p] : s.proposals)
    if (!p.petition.empty()) put(t, "carries", id + "\x1e" + p.petition);
  // What decision 0013 adds, likewise only when present: a compact ratified with its terms, reservations or withdrawal.
  for (const auto& r : s.rules.compacts)
    if (r.has_terms || !r.reservations.empty() || r.withdrawn >= 0) {
      std::string v = r.id + "\x1e" + r.party + "\x1e" + r.digest + "\x1e" + std::to_string(r.since) + "\x1e" + std::to_string(r.withdrawn);
      for (const auto& q : r.reservations) v += "\x1e" + q.article + " " + std::to_string(q.since) + " " + std::to_string(q.until);
      put(t, "compact", v);
    }
  // What decision 0010 adds, likewise only when present.
  for (const auto& [id, g] : s.agreements)
    put(t, "agreement", id + "\x1e" + g.digest + "\x1e" + std::to_string(g.principal) + "\x1e" + std::to_string(g.community) + "\x1e" + std::to_string(g.denounced) + "\x1e" + g.denounced_by);
  // What decision 0016 adds, likewise only when present: the title and level of a bill that carries a patch, and each enactment by
  // patch with the digest of the charter it put in force (an amendment by the named changes is in the rules written above, as before).
  for (const auto& [id, p] : s.proposals)
    if (p.change.count("patch")) put(t, "bill", id + "\x1e" + p.title + "\x1e" + p.level);
  for (const auto& e : s.enactments)
    if (e.by_patch) put(t, "enactment", std::to_string(e.number) + "\x1e" + e.proposal + "\x1e" + e.decision + "\x1e" + e.level + "\x1e" + std::to_string(e.turn) + "\x1e" + e.charter);
  // What decision 0017 adds, likewise only when present: each petition to form a group with its draft's digest, its first holders and
  // the consents given; the register of groups formed within; what the group was itself formed under; and its end.
  for (const auto& [id, p] : s.petitions) {
    std::string v = id + "\x1e" + p.kind + "\x1e" + p.name + "\x1e" + p.digest + "\x1e" + std::to_string(p.revisions);
    for (const auto& [party, position] : p.holders) v += "\x1e" + party + "=" + position;
    for (const auto& c : p.consents) v += "\x1e+" + c;
    put(t, "petition to form", v);
  }
  for (const auto& [name, f] : s.formed)
    put(t, "formed", name + "\x1e" + f.kind + "\x1e" + f.item + "\x1e" + f.digest + "\x1e" + std::to_string(f.turn) + "\x1e" + std::to_string(f.place) + "\x1e" + f.by + "\x1e" + f.status + "\x1e" +
                         std::to_string(f.term));
  if (s.origin.formed)
    put(t, "formed within", s.origin.within + "\x1e" + s.origin.item + "\x1e" + s.origin.charter + "\x1e" + s.origin.seal + "\x1e" + s.origin.root + "\x1e" + std::to_string(s.origin.term));
  if (s.ended >= 0) put(t, "ended", std::to_string(s.ended) + "\x1e" + s.ended_reason);
  // What decision 0018 adds, likewise only when present: the caretakers, and the appointments the registrar entered.
  for (const auto& [party, position] : s.caretakers) put(t, "caretaker", party + "\x1e" + position);
  for (const auto& [name, f] : s.formed)
    for (const auto& ap : f.appointments) put(t, "appointment", name + "\x1e" + ap);
  // What decision 0019 adds, likewise only when present: the abstentions, the ballots cast as written and the outcome attested.
  for (const auto& [id, p] : s.proposals) {
    if (p.abstained.empty() && p.cast.empty() && p.attested.empty()) continue;
    std::string v = id + "\x1e" + p.attested + "\x1e" + p.attested_by + "\x1e" + p.method + "\x1e" + p.tally;
    for (const auto& x : p.abstained) v += "\x1e~" + x;
    for (const auto& [voter, ballot] : p.cast) v += "\x1e" + voter + "=" + ballot;
    put(t, "ballots", v);
  }
  return archeion::fixity::sha256_hex(t);
}

// Replays a record from the declared parties and the constitution at the founding: every act must be admitted again and every
// seal must agree. Fails at the first act that does not, by its place (from 1).
inline apodeixis::kernel::Verdict replay(const Parties& parties, const Constitution& founding, const std::vector<Act>& record,
                                         const archeion::fixity::Journal& seals, State* out = nullptr) {
  using apodeixis::kernel::Verdict;
  const std::string claim = "the record of " + apodeixis::kernel::count(record.size(), "act") + " gives its state again";
  if (record.size() != seals.entries.size()) return Verdict::no(claim, "the record and its seals differ in length");
  State s(parties, founding);
  for (std::size_t k = 0; k < record.size(); k++) {
    const Outcome o = step(s, record[k]);
    if (!o.admitted) return Verdict::no(claim, "act " + std::to_string(k + 1) + " is refused by the rules: " + o.reason, k).with("at", std::to_string(k + 1));
    if (s.journal.entries.back().seal != seals.entries[k].seal) return Verdict::no(claim, "act " + std::to_string(k + 1) + " does not seal as recorded: it, or something before it, was changed", k).with("at", std::to_string(k + 1));
  }
  if (out) *out = s;
  return Verdict::yes(claim, "every act is admitted again and seals as recorded", record.size());
}

// ---- Views --------------------------------------------------------------------------------------------------------------------

// How many commitments of a debtor stand discharged.
inline long long discharged(const State& s, const std::string& debtor) {
  long long n = 0;
  for (const auto& [id, c] : s.commitments) n += c.debtor == debtor && c.status == Status::discharged;
  return n;
}

}  // namespace thesmos::chronicle
