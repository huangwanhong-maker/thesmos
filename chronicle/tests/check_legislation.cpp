// Checks of legislation by patch (decision 0016): a charter kept as the document it was written as; the document following every named
// change, so that read again it is the charter in force, on 60 random sequences of amendments (Proposition 43); a bill, a JSON Patch on
// the charter, judged when proposed and again when adopted, at the level the parts it changes ask; what a charter entrenches, its name
// and its compacts changed by no patch; an amendment that would leave the charter inadmissible refused with its condition; the
// transitional rules (no held position removed or left to a kind that may not hold it, no decision removed under an open proposal); a
// guarded bill refused once the charter no longer holds what it was drafted against; holdings and norms of access added by patch and
// read by the fold from the adoption on; the statute book, with each enactment's number, level, parts and count; a proposal withdrawn
// by its author and lapsed by its declared tempo; on 60 random sequences of bills, each adopted bill leaving the document it was
// drafted to give and each refused bill changing nothing (Proposition 44); and "group" read as the kind and the unit "community" names.

#include <thesmos/chronicle/briefing.hpp>
#include <thesmos/chronicle/chronicle.hpp>
#include <thesmos/chronicle/profile.hpp>

#include <calx/random/stream.hpp>
#include <calx/verification/check.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace thesmos;
using acts::Act;
using chronicle::State;
using kernel::Kind;
using kernel::Parties;
namespace ch = thesmos::chronicle;
namespace js = symploke::jsonld;
using Json = symploke::jsonld::Json;

namespace {
std::string slurp(const std::string& path) {
  std::ifstream in(path);
  std::stringstream s;
  s << in.rdbuf();
  return s.str();
}
long long between(calx::random::Stream& r, long long lo, long long hi) { return lo + static_cast<long long>(r.below(static_cast<std::uint64_t>(hi - lo + 1))); }
Act act(std::string author, std::string kind, long long turn, std::map<std::string, std::string> fields = {}) {
  Act a;
  a.author = std::move(author), a.kind = std::move(kind), a.turn = turn, a.fields = std::move(fields);
  return a;
}
bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }
Json workshop() { return js::parse(slurp(std::string(THESMOS_DATA) + "/examples/workshop.json")); }
Parties parties() {
  Parties ps;
  for (const char* p : {"sam", "rae", "cy", "dee", "eve"}) ps.add({p, Kind::person});
  ps.add({"guild", Kind::community});
  return ps;
}
State founded(const Json& doc) {
  State s(parties(), constitutions::read(doc));
  Act f = act("sam", "found", 0);
  f.holders = {{"sam", "steward"}, {"rae", "reviewer"}};
  ch::step(s, f);
  return s;
}
std::string join(const std::vector<std::string>& v) {
  std::string out;
  for (const auto& x : v) out += x + ",";
  return out;
}
// What the fold reads of a charter, written out: two charters with one text here are one charter to the fold.
std::string fingerprint(const constitutions::Constitution& c) {
  std::string t;
  auto add = [&](const std::string& k, const std::string& v) { t += k + "=" + v + "\n"; };
  add("name", c.name), add("purpose", c.purpose), add("order", c.order);
  for (const auto& [p, kinds] : c.positions) add("position " + p, join(kinds));
  for (const auto& [p, b] : c.boundary)
    add("boundary " + p, b.entry.mode + "|" + b.entry.decided_by + "|" + b.entry.after + "|" + b.entry.office + "|" + join(b.entry.among) + "|" + std::to_string(b.entry.conditions.size()) + "|" +
                             (b.has_entry ? "entry" : "") + "|" + b.exit + "|" + b.exit_office + "|" + std::to_string(b.term));
  for (const auto& r : c.choice) add("choice " + r.who, join(r.may) + "|" + join(r.must) + "|" + join(r.must_never) + "|" + join(r.in) + "|" + r.when + "|" + r.within + "|" + r.or_else);
  for (const auto& [n, b] : c.bodies) add("body " + n, join(b.of) + "|" + std::to_string(b.seats));
  for (const auto& [n, d] : c.aggregation) {
    std::string w;
    for (const auto& [m, x] : d.weights) w += m + ":" + x.str() + ",";
    add("decision " + n, d.body + "|" + d.rule + "|" + d.count_by + "|" + d.tempo + "|" + w);
  }
  for (const auto& [n, sc] : c.scenes) add("scene " + n, join(sc.acts) + "|" + join(sc.read) + "|" + join(sc.write) + "|" + sc.presence + "|" + sc.tempo);
  for (const auto& [n, k] : c.conversions) add("conversion " + n, k.from + "|" + k.decided_by + "|" + join(k.to_position) + "|" + std::to_string(k.at_least));
  add("receiving", c.receiving_unit + "|" + std::to_string(c.receiving_per_round) + (c.receiving_declared ? "|declared" : ""));
  add("circulation", join(c.circulation));
  add("claims", c.claims.route + "|" + c.claims.decided_by + "|" + c.claims.review + (c.claims.outsiders ? "|outsiders" : ""));
  for (const auto& [l, d] : c.amendment.by_level) add("amendment " + l, d);
  add("entrenched", join(c.amendment.entrenched));
  for (const auto& [p, l] : c.amendment.parts) add("level " + p, l);
  for (const auto& [n, k] : c.work.kinds)
    add("work " + n, join(k.posted_by) + "|" + k.taken_by + "|" + std::to_string(k.takers) + "|" + k.who + "|" + std::to_string(k.term) + "|" + k.within + "|" + k.check + "|" + k.checked_by + "|" +
                         k.review_by + "|" + join(k.verdicts) + "|" + join(k.accepts) + "|" + k.accepted_by + "|" + std::to_string(k.redeliver_within));
  for (const auto& [id, h] : c.holdings.holdings) add("holding " + id, h.kind + "|" + h.unit + "|" + std::to_string(h.quantity) + "|" + h.custodian + "|" + h.review + "|" + holdings::text(h.visibility));
  for (const auto& n : c.holdings.norms) add("norm " + n.id, n.object.value + "|" + n.attribute.value + "|" + std::to_string(n.conditions.quota) + "|" + n.or_else + (n.permits() ? "|permits" : "|forbids"));
  for (const auto& [n, x] : c.tempi) add("tempo " + n, std::to_string(x));
  add("passports", c.passports.accepted_from + "|" + c.passports.status_by);
  add("routes", std::string(c.routes.declared ? "declared|" : "") + c.routes.questions.body + "|" + c.routes.questions.term + "|" + std::to_string(c.routes.types.size()));
  return t;
}
// A proposal adopted: proposed by sam at a level, voted by the steward and the reviewer, and amended once its tempo has run. Returns the
// reason of the first refusal, or nothing.
std::string adopt(State& s, const std::string& id, long long& turn, std::map<std::string, std::string> fields, const std::string& level = "constitutional") {
  fields["id"] = id, fields["level"] = level;
  if (const auto o = ch::step(s, act("sam", "propose", turn, fields)); !o.admitted) return "propose: " + o.reason;
  for (const char* voter : {"sam", "rae"})
    if (const auto o = ch::step(s, act(voter, "vote", turn, {{"id", id}, {"value", "yes"}})); !o.admitted) return std::string("vote by ") + voter + ": " + o.reason;
  turn += level == "operational" ? 1 : 3;
  if (const auto o = ch::step(s, act("sam", "amend", turn, {{"id", id}})); !o.admitted) return "amend: " + o.reason;
  return {};
}
std::string patch_of(const Json& from, const Json& to, bool guarded = false) { return js::dump(js::diff(from, to, guarded)); }
Json set_at(Json doc, const std::string& pointer, const std::string& value) {
  const js::Patched p = js::patch(doc, js::parse(R"([{"op": "add", "path": ")" + pointer + R"(", "value": )" + value + "}]"));
  return p.ok ? p.value : doc;
}
}  // namespace

int main() {
  calx::verification::Suite s;

  // ---- 1. The charter as a document ----
  {
    const Json doc = workshop();
    const auto c = constitutions::read(doc);
    s.require("a charter read from its written form keeps that form as a document, with a digest of its own, and the document read again is the same charter",
              c.source.is_object() && js::same(c.source, doc) && ch::charter_digest(c).size() == 64 && fingerprint(constitutions::read(c.source)) == fingerprint(c) &&
                  ch::charter_digest(constitutions::Constitution{}).empty());
  }

  // ---- 2. The document follows the named changes (Proposition 43) ----
  {
    calx::random::Stream r(20261202, 43, 0, 0);
    std::size_t adopted = 0, alike = 0, runs = 60;
    std::string first;
    for (std::size_t run = 0; run < runs; run++) {
      State st = founded(workshop());
      long long turn = 1;
      for (int k = 0; k < 6; k++) {
        std::map<std::string, std::string> change;
        switch (between(r, 0, 6)) {
          case 0: change = {{"change.term", R"({"contributor": )" + std::to_string(between(r, 0, 9)) + "}"}}; break;
          case 1: change = {{"change.seats", R"({"stewards": )" + std::to_string(between(r, 0, 4)) + "}"}}; break;
          case 2: change = {{"change.decision", "admit"}, {"change.rule", between(r, 0, 1) ? "any one" : "majority"}, {"change.count by", between(r, 0, 1) ? "person" : "origin"}}; break;
          case 3: change = {{"change.receiving", std::to_string(between(r, 1, 30))}}; break;
          case 4: change = {{"change.open", between(r, 0, 1) ? "member" : "reviewer"}}; break;
          case 5:
            change = {{"change.conversion", "tried " + std::to_string(between(r, 1, 3))}, {"change.from", "commitments discharged"}, {"change.decided by", "admit"},
                      {"change.to position", "member"}, {"change.at least", std::to_string(between(r, 1, 4))}};
            break;
          default:
            change = {{"change.work", R"({"note )" + std::to_string(between(r, 1, 3)) +
                                          R"(": {"posted by": ["steward"], "taken by": "commit", "eligible": {"who": "contributor"}, "term": )" + std::to_string(between(r, 1, 5)) +
                                          R"(, "review": {"by": "none"}, "accepted by": "steward"}})"}};
        }
        const std::string why = adopt(st, "named-" + std::to_string(run) + "-" + std::to_string(k), turn, change, "operational");
        if (!why.empty()) continue;  // a change the rules refuse (seats below the members there are) changes nothing
        adopted++;
        const bool same = fingerprint(constitutions::read(st.rules.source)) == fingerprint(st.rules);
        alike += same;
        if (!same && first.empty()) first = "run " + std::to_string(run) + ", change " + std::to_string(k);
      }
    }
    s.require("on 60 random sequences of amendments by the named changes (terms, seats, a decision's rule and unit, the receiving capacity, an entry opened, a conversion, a kind of "
              "work), the document read again is the charter in force after each adoption (Proposition 43)",
              adopted > 200 && alike == adopted, std::to_string(alike) + " of " + std::to_string(adopted) + (first.empty() ? "" : "; first at " + first));
  }

  // ---- 3. A bill adopted at the level its parts ask ----
  {
    const Json doc = workshop();
    Json next = set_at(doc, "/positions/archivist", R"({"held by": ["person"]})");
    next = set_at(next, "/boundary/archivist", R"({"entry": "open", "exit": "free"})");
    next = set_at(next, "/choice/-", R"({"who": "archivist", "may": ["report"]})");
    const std::string bill = patch_of(doc, next);
    State st = founded(doc);
    const auto low = ch::step(st, act("sam", "propose", 1, {{"id", "b-low"}, {"level", "operational"}, {"title", "An archivist"}, {"change.patch", bill}}));
    s.require("a bill that adds a position, its boundary rule and a choice rule is refused at the operational level, the level its parts ask named",
              !low.admitted && has(low.reason, "collective choice") && has(low.reason, "amend operational") && has(low.reason, "positions"), low.reason);
    long long turn = 1;
    const std::string why = adopt(st, "b-1", turn, {{"title", "An archivist"}, {"change.patch", bill}}, "collective choice");
    const bool in_force = why.empty() && st.rules.positions.count("archivist") && st.rules.boundary.at("archivist").entry.mode == "open" && constitutions::permits(st.rules, "archivist", "report") &&
                          js::same(st.rules.source, next);
    s.require("proposed at the level of collective choice and passed by its rule, the bill is adopted: the position is in force and the document is the one the bill was drafted to give", in_force, why);
    const bool booked = st.enactments.size() == 1 && st.enactments[0].number == 1 && st.enactments[0].proposal == "b-1" && st.enactments[0].title == "An archivist" &&
                        st.enactments[0].level == "collective choice" && st.enactments[0].decision == "amend constitutional" && st.enactments[0].by_patch &&
                        st.enactments[0].parts == std::vector<std::string>{"boundary", "choice", "positions"} && st.enactments[0].favour == "2" && st.enactments[0].total == "2" &&
                        st.enactments[0].counted == 2 && st.enactments[0].charter == ch::charter_digest(st.rules) && st.enactments[0].by == "sam";
    s.require("the adoption is an enactment in the statute book: its number, title, level, decision, the parts it changed, the count under which it passed and the digest of the charter it "
              "put in force",
              booked, st.enactments.empty() ? "no enactment" : st.enactments[0].level + " " + st.enactments[0].favour + "/" + st.enactments[0].total);
    const auto joined = ch::step(st, act("cy", "join", turn, {{"position", "archivist"}}));
    s.require("the position the bill made is entered under its own boundary rule", joined.admitted && st.holds("cy", "archivist"), joined.reason);

    // The transitional rules.
    Json without = st.rules.source;
    without.get("positions")->erase("archivist"), without.get("boundary")->erase("archivist");
    without.get("choice")->items.pop_back();
    const auto bare = ch::step(st, act("sam", "propose", turn, {{"id", "b-bare"}, {"level", "collective choice"}, {"change.patch", patch_of(st.rules.source, without)}}));
    s.require("a bill that takes an element out of a list by its place, and tests nothing first, is refused: a bill says what it takes out of a list",
              !bare.admitted && has(bare.reason, "out of a list") && has(bare.reason, "/choice/"), bare.reason);
    const auto held = ch::step(st, act("sam", "propose", turn, {{"id", "b-remove"}, {"level", "collective choice"}, {"change.patch", patch_of(st.rules.source, without, true)}}));
    s.require("a bill that removes a position someone holds is refused, the holder named", !held.admitted && has(held.reason, "archivist") && has(held.reason, "cy"), held.reason);
    const Json narrowed = set_at(st.rules.source, "/positions/archivist/held by", R"(["organisation"])");
    const auto kind = ch::step(st, act("sam", "propose", turn, {{"id", "b-narrow"}, {"level", "collective choice"}, {"change.patch", patch_of(st.rules.source, narrowed, true)}}));
    s.require("a bill that would leave a holder in a position its kind may no longer hold is refused", !kind.admitted && has(kind.reason, "its kind"), kind.reason);
    ch::step(st, act("cy", "leave", turn, {{"position", "archivist"}}));
    const std::string gone = adopt(st, "b-remove", turn, {{"change.patch", patch_of(st.rules.source, without, true)}}, "collective choice");
    s.require("once the holder has left, the same bill is adopted and the position is gone, from the rules and from the document",
              gone.empty() && !st.rules.positions.count("archivist") && !st.rules.source.get("positions")->has("archivist") && st.enactments.size() == 2 && st.enactments[1].number == 2, gone);
  }

  // ---- 4. What no patch changes, and what admission refuses ----
  {
    const Json doc = workshop();
    State st = founded(doc);
    const std::string before = ch::relational_digest(st);
    auto refused = [&](const std::string& id, const Json& to, const std::string& saying) {
      const auto o = ch::step(st, act("sam", "propose", 1, {{"id", id}, {"level", "constitutional"}, {"change.patch", patch_of(doc, to)}}));
      return !o.admitted && has(o.reason, saying) ? std::string() : (o.admitted ? std::string("admitted") : o.reason);
    };
    Json no_custody = doc;
    no_custody.erase("custody");
    Json compact = doc;
    compact.get("external")->set("compacts", js::parse(R"(["a pact"])"));
    const std::string a = refused("x-claims", set_at(doc, "/claims/outsiders", "false"), "entrenches");
    const std::string b = refused("x-name", set_at(doc, "/name", R"("another")"), "name");
    const std::string c = refused("x-custody", no_custody, "condition 6");
    const std::string d = refused("x-compact", compact, "compacts");
    const auto empty = ch::step(st, act("sam", "propose", 1, {{"id", "x-none"}, {"level", "constitutional"}, {"change.patch", "[]"}}));
    const auto broken = ch::step(st, act("sam", "propose", 1, {{"id", "x-broken"}, {"level", "constitutional"}, {"change.patch", R"([{"op": "replace", "path": "/receiving/per day", "value": 3}])"}}));
    const auto mixed = ch::step(st, act("sam", "propose", 1, {{"id", "x-mixed"}, {"level", "constitutional"}, {"change.patch", "[]"}, {"change.receiving", "9"}}));
    s.require("a patch changes neither what the charter entrenches, nor its name, nor its compacts; one that would leave the charter inadmissible is refused with its condition",
              a.empty() && b.empty() && c.empty() && d.empty(), a + " | " + b + " | " + c + " | " + d);
    s.require("a patch that changes nothing, one that does not apply and one mixed with a named change are refused, and every refusal leaves the state as it was",
              !empty.admitted && !broken.admitted && has(broken.reason, "operation 1") && !mixed.admitted && ch::relational_digest(st) == before && st.proposals.empty(),
              empty.reason + " | " + broken.reason + " | " + mixed.reason);
  }

  // ---- 5. A decision removed under an open proposal, and a guarded bill overtaken ----
  {
    Json doc = workshop();
    doc = set_at(doc, "/aggregation/extra", R"({"body": "stewards", "rule": "any one", "count by": "person", "tempo": "operative"})");
    State st = founded(doc);
    ch::step(st, act("sam", "propose", 1, {{"id", "under-extra"}, {"decision", "extra"}, {"change.receiving", "7"}}));
    Json without = doc;
    without.get("aggregation")->erase("extra");
    const auto removed = ch::step(st, act("sam", "propose", 1, {{"id", "b-extra"}, {"level", "constitutional"}, {"change.patch", patch_of(doc, without)}}));
    s.require("a bill that removes a decision under which a proposal is open is refused, the proposal named", !removed.admitted && has(removed.reason, "under-extra"), removed.reason);
    const auto withdrawn_by_other = ch::step(st, act("rae", "cancel", 1, {{"proposal", "under-extra"}}));
    const auto withdrawn = ch::step(st, act("sam", "cancel", 1, {{"proposal", "under-extra"}}));
    const auto late = ch::step(st, act("rae", "vote", 1, {{"id", "under-extra"}, {"value", "yes"}}));
    s.require("a proposal is withdrawn by its author and by no one else, and takes no vote after", !withdrawn_by_other.admitted && withdrawn.admitted &&
                                                                                                     st.proposals.at("under-extra").status == "withdrawn" && !late.admitted,
              withdrawn_by_other.reason + " | " + withdrawn.reason);
    long long turn = 1;
    const std::string cleared = adopt(st, "b-extra", turn, {{"change.patch", patch_of(doc, without)}});
    s.require("once the proposal is withdrawn the decision is removed", cleared.empty() && !st.rules.aggregation.count("extra"), cleared);

    // Two guarded bills drafted against one charter: the second no longer applies once the first is in force.
    const Json now = st.rules.source;
    const std::string eight = patch_of(now, set_at(now, "/receiving/per round", "8"), true), nine = patch_of(now, set_at(now, "/receiving/per round", "9"), true);
    for (const auto& [id, patch] : {std::pair<std::string, std::string>{"g-8", eight}, {"g-9", nine}}) {
      ch::step(st, act("sam", "propose", turn, {{"id", id}, {"level", "operational"}, {"change.patch", patch}}));
      for (const char* voter : {"sam", "rae"}) ch::step(st, act(voter, "vote", turn, {{"id", id}, {"value", "yes"}}));
    }
    turn += 1;
    const auto first = ch::step(st, act("sam", "amend", turn, {{"id", "g-8"}}));
    const std::string between_them = ch::relational_digest(st);
    const auto second = ch::step(st, act("sam", "amend", turn, {{"id", "g-9"}}));
    s.require("of two guarded bills drafted against one charter, the first is adopted and the second refused as no longer applying, the value it expected named, and the refusal changes nothing",
              first.admitted && st.rules.receiving_per_round == 8 && !second.admitted && has(second.reason, "does not apply") && has(second.reason, "8") &&
                  ch::relational_digest(st) == between_them && st.proposals.at("g-9").status == "open",
              first.reason + " | " + second.reason);
  }

  // ---- 6. Holdings and norms of access by patch ----
  {
    const Json doc = workshop();
    State st = founded(doc);
    const auto before = ch::step(st, act("cy", "consult", 1, {{"holding", "gazette"}}));
    Json next = set_at(doc, "/holdings/gazette", R"({"kind": "document", "custodian": "steward", "visibility": "public"})");
    next = set_at(next, "/access/norms/-", R"({"id": "gazette read by all", "who": "anyone", "may": "consult", "object": "gazette"})");
    long long turn = 1;
    const std::string why = adopt(st, "b-gazette", turn, {{"title", "A gazette"}, {"change.patch", patch_of(doc, next)}}, "operational");
    const auto after = ch::step(st, act("cy", "consult", turn, {{"holding", "gazette"}}));
    const Json kept = set_at(next, "/holdings/gazette/custodian", R"("someone unknown")");
    Json by_party = kept;
    by_party.get("holdings")->get("gazette")->set("custodian", js::parse(R"({"party": "nobody"})"));
    s.require("a bill at the operational level adds a holding and a norm of access to it: before it the holding is unknown, and from its adoption the fold holds it and admits the "
              "access the norm permits",
              !before.admitted && why.empty() && st.holdings.count("gazette") && st.holdings.at("gazette").since == turn && after.admitted && !st.accesses.empty() &&
                  st.accesses.back().norm == "gazette read by all" && st.enactments.size() == 1 && st.enactments[0].level == "operational" &&
                  st.enactments[0].parts == std::vector<std::string>{"access", "holdings"},
              before.reason + " | " + why + " | " + after.reason);
  }

  // ---- 7. A proposal lapsed by its declared tempo ----
  {
    Json doc = workshop();
    doc.set("tempi", js::parse(R"({"operative": 0, "deliberative": 1, "constitutional": 3, "proposals lapse after": 2})"));
    State st = founded(doc);
    ch::step(st, act("sam", "propose", 1, {{"id", "slow"}, {"change.receiving", "9"}}));
    const auto in_time = ch::step(st, act("sam", "vote", 3, {{"id", "slow"}, {"value", "yes"}}));
    const auto late_vote = ch::step(st, act("rae", "vote", 4, {{"id", "slow"}, {"value", "yes"}}));
    const auto late_amend = ch::step(st, act("sam", "amend", 4, {{"id", "slow"}}));
    State plain = founded(workshop());
    ch::step(plain, act("sam", "propose", 1, {{"id", "slow"}, {"change.receiving", "9"}}));
    ch::step(plain, act("sam", "vote", 1, {{"id", "slow"}, {"value", "yes"}}));
    const auto never = ch::step(plain, act("sam", "amend", 900, {{"id", "slow"}}));
    s.require("where the charter declares that proposals lapse after two turns, a proposal takes a vote at its second turn and neither a vote nor its adoption after; where it declares "
              "none, a proposal never lapses, as before",
              in_time.admitted && !late_vote.admitted && has(late_vote.reason, "lapsed") && !late_amend.admitted && has(late_amend.reason, "lapsed") && ch::lapses_after(st.rules, st.proposals.at("slow")) == 3 &&
                  never.admitted && ch::lapses_after(plain.rules, plain.proposals.at("slow")) == -1,
              late_vote.reason + " | " + late_amend.reason + " | " + never.reason);
  }

  // ---- 8. The levels a charter declares for its parts ----
  {
    Json doc = workshop();
    doc.get("amendment")->set("parts", js::parse(R"({"receiving": "constitutional", "tempi": "operational", "/tempi/deliberative": "constitutional", "purpose": "operational",
                                                     "/aggregation/admit/tempo": "operational"})"));
    const auto c = constitutions::read(doc);
    const auto receiving = constitutions::amended(c, patch_of(doc, set_at(doc, "/receiving/per round", "9")));
    const auto tempo = constitutions::amended(c, patch_of(doc, set_at(doc, "/tempi", R"({"deliberative": 2})")));
    const auto other_tempo = constitutions::amended(c, patch_of(doc, set_at(doc, "/tempi", R"({"operative": 0})")));
    const auto purpose = constitutions::amended(c, patch_of(doc, set_at(doc, "/purpose", R"("To check a catalogue.")")));
    const auto admit_tempo = constitutions::amended(c, patch_of(doc, set_at(doc, "/aggregation/admit/tempo", R"("deliberative")")));
    const auto admit_rule = constitutions::amended(c, patch_of(doc, set_at(doc, "/aggregation/admit/rule", R"("majority")")));
    s.require("a charter declares the level of a part, or of a place within one by a JSON Pointer, and the most specific declaration that contains a change decides its level: a place "
              "raised above its part, a place lowered beneath it, and a part replaced whole taking the level of the declared place it changes",
              receiving.ok && receiving.level == "constitutional" && tempo.ok && tempo.level == "constitutional" && other_tempo.ok && other_tempo.level == "operational" && purpose.ok &&
                  purpose.level == "operational" && admit_tempo.ok && admit_tempo.level == "operational" && admit_tempo.places == std::vector<std::string>{"/aggregation/admit/tempo"} &&
                  admit_rule.ok && admit_rule.level == "constitutional" && constitutions::admission(c).empty(),
              receiving.level + " | " + tempo.level + " | " + other_tempo.level + " | " + purpose.level + " | " + admit_tempo.level + " | " + admit_rule.level);

    // The rule of change is changed at its own level, whatever a charter declares of the part it is written in.
    Json loose = workshop();
    loose.get("amendment")->set("parts", js::parse(R"({"aggregation": "operational", "bodies": "operational"})"));
    const auto l = constitutions::read(loose);
    const auto own_rule = constitutions::amended(l, patch_of(loose, set_at(loose, "/aggregation/amend constitutional/rule", R"("majority")")));
    const auto lower_rule = constitutions::amended(l, patch_of(loose, set_at(loose, "/aggregation/amend operational/rule", R"("two thirds")")));
    const auto other_rule = constitutions::amended(l, patch_of(loose, set_at(loose, "/aggregation/admit/rule", R"("majority")")));
    const auto own_body = constitutions::amended(l, patch_of(loose, set_at(loose, "/bodies/assembly/seats", "9")));
    const auto other_body = constitutions::amended(l, patch_of(loose, set_at(loose, "/bodies/stewards/seats", "9")));
    s.require("a decision that amends, and the body that takes it, are amended at no lower level than the highest that decision amends, though the charter declares their parts "
              "operational; the other decisions and bodies follow the declaration",
              own_rule.ok && own_rule.level == "constitutional" && lower_rule.ok && lower_rule.level == "operational" && other_rule.ok && other_rule.level == "operational" && own_body.ok &&
                  own_body.level == "constitutional" && other_body.ok && other_body.level == "operational" && constitutions::admission(l).empty(),
              own_rule.level + " | " + lower_rule.level + " | " + other_rule.level + " | " + own_body.level + " | " + other_body.level);

    Json bad = workshop();
    bad.get("amendment")->set("parts", js::parse(R"({"receiving": "royal", "/a~": "operational", "amendment": "operational", "/amendment/entrenched": "collective choice"})"));
    std::size_t faults = 0, of_amendment = 0;
    for (const auto& f : constitutions::admission(constitutions::read(bad))) {
      faults += f.condition == 3 && (has(f.reason, "royal") || has(f.reason, "JSON Pointer"));
      of_amendment += f.condition == 3 && has(f.reason, "the rule of amendment is amended at the constitutional level");
    }
    s.require("a level that is none and a pointer that is none are faults of admission, and so is a declaration that would put the rule of amendment, or a place within it, below the "
              "constitutional level",
              faults == 2 && of_amendment == 2, std::to_string(faults) + " and " + std::to_string(of_amendment));
    const auto plain = constitutions::read(workshop());
    s.require("by default the purpose, a decision's rule and the tempi are amended at the constitutional level, positions, routes and compacts at the level of collective choice, and "
              "kinds of work and norms of access at the operational",
              constitutions::level_of_part(plain, "purpose") == "constitutional" && constitutions::level_of_part(plain, "aggregation") == "constitutional" &&
                  constitutions::level_of_part(plain, "tempi") == "constitutional" && constitutions::level_of_part(plain, "positions") == "collective choice" &&
                  constitutions::level_of_part(plain, "routes") == "collective choice" && constitutions::level_of_part(plain, "compacts") == "collective choice" &&
                  constitutions::level_of_part(plain, "work") == "operational" && constitutions::level_of_part(plain, "access") == "operational" &&
                  constitutions::decides_at(plain, "amend constitutional") == 2 && constitutions::decides_at(plain, "admit") == -1 && !plain.amendment.parts_declared);
  }

  // ---- 9. Random bills (Proposition 44) ----
  {
    calx::random::Stream r(20261202, 44, 0, 0);
    std::size_t bills = 0, adopted = 0, as_drafted = 0, refused = 0, unchanged = 0, runs = 60;
    std::string first;
    for (std::size_t run = 0; run < runs; run++) {
      State st = founded(workshop());
      long long turn = 1;
      int made = 0;
      for (int k = 0; k < 6; k++) {
        const Json now = st.rules.source;
        Json next = now;
        bool expect = true;
        switch (between(r, 0, 9)) {
          case 0:
            made++;
            next = set_at(set_at(next, "/positions/seat " + std::to_string(made), R"({"held by": ["person", "group"]})"), "/boundary/seat " + std::to_string(made), R"({"entry": "open", "exit": "free"})");
            break;
          case 1: next = set_at(next, "/receiving/per round", std::to_string(between(r, 1, 40))); break;
          case 2: next = set_at(next, "/access/norms/-", R"({"id": "norm )" + std::to_string(run) + "-" + std::to_string(k) + R"(", "who": "anyone", "may": "consult", "object": "catalogue"})"); break;
          case 3: next = set_at(next, "/aggregation/admit/tempo", between(r, 0, 1) ? R"("operative")" : R"("deliberative")"); break;
          case 4: next = set_at(next, "/bodies/panel " + std::to_string(k), R"({"of": ["steward", "reviewer"]})"); break;
          case 5: next = set_at(next, "/purpose", R"("An invented commons, as amended )" + std::to_string(k) + R"(.")"); break;
          case 6: next = set_at(next, "/routes", R"({"applications": {"term": 2}, "questions": {"body": "stewards", "term": 2, "review": "assembly"}, "petitions": {}})"); break;
          case 7: next.erase("custody"), expect = false; break;                                // inadmissible
          case 8: next = set_at(next, "/claims/review", R"("stewards")"), expect = false; break;  // entrenched
          default: next = set_at(next, "/bodies/ghosts", R"({"of": ["ghost"]})"), expect = false;   // not closed
        }
        if (js::same(next, now)) continue;
        bills++;
        const std::string before = ch::relational_digest(st);
        const std::string why = adopt(st, "bill-" + std::to_string(run) + "-" + std::to_string(k), turn, {{"change.patch", patch_of(now, next, between(r, 0, 1) == 1)}});
        if (why.empty()) {
          adopted++;
          const bool right = expect && js::same(st.rules.source, next) && fingerprint(st.rules) == fingerprint(constitutions::read(next)) && constitutions::admission(st.rules).empty();
          as_drafted += right;
          if (!right && first.empty()) first = "run " + std::to_string(run) + ", bill " + std::to_string(k) + " adopted otherwise than drafted";
        } else {
          refused++;
          const bool right = !expect && ch::relational_digest(st) == before && js::same(st.rules.source, now);
          unchanged += right;
          if (!right && first.empty()) first = "run " + std::to_string(run) + ", bill " + std::to_string(k) + ": " + why;
        }
      }
    }
    s.require("on 60 random sequences of bills (positions, norms of access, bodies, routes, tempi, the purpose; some inadmissible, entrenched or not closed), each bill expected to stand "
              "is adopted and leaves the document it was drafted to give, read as the charter in force, and each other is refused and changes nothing (Proposition 44)",
              bills > 250 && adopted > 150 && refused > 40 && as_drafted == adopted && unchanged == refused,
              std::to_string(as_drafted) + " of " + std::to_string(adopted) + " adopted as drafted, " + std::to_string(unchanged) + " of " + std::to_string(refused) + " refused with nothing changed" +
                  (first.empty() ? "" : "; first at " + first));
  }

  // ---- 10. "group" ----
  {
    Json doc = workshop();
    doc = set_at(set_at(doc, "/positions/seat", R"({"held by": ["group"]})"), "/boundary/seat", R"({"entry": "open", "exit": "free"})");
    doc = set_at(doc, "/aggregation/admit/count by", R"("group")");
    const auto c = constitutions::read(doc);
    State st = founded(doc);
    const auto joined = ch::step(st, act("guild", "join", 1, {{"position", "seat"}}));
    const auto person = ch::step(st, act("cy", "join", 1, {{"position", "seat"}}));
    s.require("\"group\" is read as the kind of party and the unit of count that \"community\" names: a position held by groups is entered by a party of that kind and by no person, "
              "and a count by group is the count by community",
              kernel::kind_named("group") == Kind::community && constitutions::admission(c).empty() && c.aggregation.at("admit").count_by == "community" && joined.admitted &&
                  st.holds("guild", "seat") && !person.admitted && constitutions::may_hold(c, "seat", Kind::community) && !constitutions::may_hold(c, "seat", Kind::person),
              joined.reason + " | " + person.reason);
  }
  // ---- 11. What a charter entrenches stays entrenched ----
  {
    const Json doc = workshop();
    State st = founded(doc);
    Json fewer = doc;
    fewer.get("amendment")->set("entrenched", js::parse(R"(["exit with the record"])"));
    const auto unentrench = ch::step(st, act("sam", "propose", 1, {{"id", "e-less"}, {"level", "constitutional"}, {"change.patch", patch_of(doc, fewer, true)}}));
    long long turn = 1;
    const Json more = set_at(doc, "/amendment/entrenched/-", R"("/purpose")");
    const std::string added = adopt(st, "e-more", turn, {{"title", "The purpose entrenched"}, {"change.patch", patch_of(doc, more)}});
    const auto purpose = ch::step(st, act("sam", "propose", turn, {{"id", "e-purpose"}, {"level", "constitutional"}, {"change.patch", patch_of(more, set_at(more, "/purpose", R"("Another purpose.")"))}}));
    const auto back = ch::step(st, act("sam", "propose", turn, {{"id", "e-back"}, {"level", "constitutional"}, {"change.patch", patch_of(more, doc, true)}}));
    s.require("no amendment removes an entrenchment; one adds a place to what is entrenched, at the constitutional level, and from then on that place is changed by no amendment and "
              "its entrenchment is not undone",
              !unentrench.admitted && has(unentrench.reason, "unentrench") && has(unentrench.reason, "claims") && added.empty() && !purpose.admitted && has(purpose.reason, "entrenches") &&
                  !back.admitted && has(back.reason, "unentrench"),
              unentrench.reason + " | " + added + " | " + purpose.reason + " | " + back.reason);
  }

  // ---- 12. Named changes held to the levels a charter declares ----
  {
    Json doc = workshop();
    doc.get("amendment")->set("parts", js::parse("{}"));
    doc.get("amendment")->set("entrenched", js::parse(R"(["claims", "exit with the record", "receiving"])"));
    State st = founded(doc);
    const std::string before = ch::relational_digest(st);
    const auto low = ch::step(st, act("sam", "propose", 1, {{"id", "n-low"}, {"level", "operational"}, {"change.decision", "admit"}, {"change.rule", "majority"}}));
    const auto fixed = ch::step(st, act("sam", "propose", 1, {{"id", "n-fixed"}, {"level", "constitutional"}, {"change.receiving", "9"}}));
    const auto pact_low = ch::step(st, act("sam", "propose", 1, {{"id", "n-pact-low"}, {"level", "operational"}, {"change.compact", "a pact"}}));
    const bool untouched = ch::relational_digest(st) == before && st.proposals.empty();
    long long turn = 1;
    const std::string rule = adopt(st, "n-rule", turn, {{"change.decision", "admit"}, {"change.rule", "majority"}});
    const std::string work = adopt(st, "n-work", turn,
                                   {{"change.work", R"({"note": {"posted by": ["steward"], "taken by": "commit", "eligible": {"who": "contributor"}, "review": {"by": "none"}, "accepted by": "steward"}})"}},
                                   "operational");
    const std::string pact = adopt(st, "n-pact", turn, {{"change.compact", "a pact"}}, "collective choice");
    s.require("in a charter that declares the levels of its parts, a named change is judged when it is proposed: a decision's rule is not changed at the operational level, what is "
              "entrenched is not changed at all, a compact is not ratified below the level of collective choice, and each refusal changes nothing",
              !low.admitted && has(low.reason, "aggregation") && has(low.reason, "constitutional") && !fixed.admitted && has(fixed.reason, "entrenches") && !pact_low.admitted &&
                  has(pact_low.reason, "compacts") && untouched,
              low.reason + " | " + fixed.reason + " | " + pact_low.reason);
    s.require("each is adopted at its own level, and the statute book keeps the parts it changed: the decision's rule at the constitutional level, a kind of work at the operational, "
              "the compact at the level of collective choice",
              rule.empty() && work.empty() && pact.empty() && st.enactments.size() == 3 && st.enactments[0].parts == std::vector<std::string>{"aggregation"} &&
                  st.enactments[1].parts == std::vector<std::string>{"work"} && st.enactments[2].parts == std::vector<std::string>{"compacts"} && !st.enactments[0].by_patch &&
                  st.rules.aggregation.at("admit").rule == "majority" && st.rules.work.kinds.count("note") && constitutions::ratification(st.rules, "a pact", turn) != nullptr,
              rule + " | " + work + " | " + pact);
    State plain = founded(workshop());
    long long t2 = 1;
    const std::string as_before = adopt(plain, "n-rule", t2, {{"change.decision", "admit"}, {"change.rule", "majority"}}, "operational");
    s.require("a charter that declares no levels of its parts is amended by its named changes as before, at the level its proposal names", as_before.empty() &&
                                                                                                                                           plain.rules.aggregation.at("admit").rule == "majority" &&
                                                                                                                                           plain.enactments.size() == 1 &&
                                                                                                                                           plain.enactments[0].parts == std::vector<std::string>{"aggregation"},
              as_before);
  }

  // ---- 13. Legislation in the profile and the briefing ----
  {
    const Json doc = workshop();
    State st = founded(doc);
    Json next = set_at(doc, "/positions/archivist", R"({"held by": ["person"]})");
    next = set_at(next, "/boundary/archivist", R"({"entry": "open", "exit": "free"})");
    ch::step(st, act("sam", "propose", 1, {{"id", "b-1"}, {"level", "collective choice"}, {"title", "An archivist"}, {"change.patch", patch_of(doc, next)}}));
    const Json sealed = set_at(doc, "/custody/powers/report", R"(["steward"])");
    const auto custody = ch::step(st, act("sam", "propose", 1, {{"id", "b-2"}, {"level", "constitutional"}, {"title", "A power to report"}, {"change.patch", patch_of(doc, sealed)}}));
    ch::step(st, act("sam", "vote", 1, {{"id", "b-1"}, {"value", "yes"}}));
    auto bill = [](const ch::Profile& p, const std::string& id) {
      for (const auto& b : p.bills)
        if (b.id == id) return b;
      return ch::Profile::Bill{};
    };
    auto work = [](const ch::Briefing& b, const std::string& kind, const std::string& id) {
      for (const auto& w : b.work)
        if (w.kind == kind && w.id == id) return w.what;
      return std::string();
    };
    const auto open = ch::profile(st), own = ch::profile(st, "sam");
    const auto b1 = bill(open, "b-1"), b2 = bill(open, "b-2"), b2own = bill(own, "b-2");
    s.require("the profile shows every reader the bills open, each with its title, level, the parts it changes, the count so far and the turn from which it may be adopted, and the "
              "text of a change only where every part it changes is shown to that reader",
              custody.admitted && open.bills.size() == 2 && b1.title == "An archivist" && b1.level == "collective choice" && b1.parts == std::vector<std::string>{"boundary", "positions"} &&
                  b1.by_patch && b1.favour == "1" && b1.total == "1" && b1.passing && b1.ripe == 4 && b1.lapses == -1 && b1.fault.empty() && !b1.change.empty() &&
                  b2.parts == std::vector<std::string>{"custody"} && b2.level == "constitutional" && !b2.passing && b2.change.empty() && !b2own.change.empty(),
              custody.reason + " | " + b1.level + " " + b1.favour + "/" + b1.total + " ripe " + std::to_string(b1.ripe) + " | " + b2.level + " " + (b2.change.empty() ? "withheld" : "shown"));
    const std::string asked = work(ch::brief(st, "rae"), "vote", "b-1");
    const bool early = work(ch::brief(st, "sam"), "adopt", "b-1").empty();
    const std::string due = work(ch::brief(st, "sam", {}, {}, 4), "adopt", "b-1");
    const bool not_hers = work(ch::brief(st, "rae", {}, {}, 4), "adopt", "b-1").empty();
    s.require("the briefing asks a member of the body for its vote on the bill by its title, and, once the bill has passed and its tempo has run, shows its adoption as work to a "
              "party whose position permits the act that adopts it, and to no other",
              has(asked, "the bill An archivist") && has(asked, "awaits its vote") && early && has(due, "awaits its adoption") && not_hers, asked + " | " + due);
    ch::step(st, act("sam", "amend", 4, {{"id", "b-1"}}));
    for (const char* voter : {"sam", "rae"}) ch::step(st, act(voter, "vote", 4, {{"id", "b-2"}, {"value", "yes"}}));
    const auto second = ch::step(st, act("sam", "amend", 4, {{"id", "b-2"}}));
    const auto after = ch::profile(st), after_own = ch::profile(st, "sam");
    s.require("the profile shows the statute book to every reader, each enactment with its number, title, level and parts, and the text of its change under the same rule",
              second.admitted && after.bills.empty() && after.enactments.size() == 2 && after.enactments[0].title == "An archivist" && !after.enactments[0].change.empty() &&
                  after.enactments[1].number == 2 && after.enactments[1].parts == std::vector<std::string>{"custody"} && after.enactments[1].change.empty() &&
                  !after_own.enactments[1].change.empty(),
              second.reason);
  }
  return s.done();
}
